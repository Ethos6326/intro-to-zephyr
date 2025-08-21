#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>

#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <bluetooth/services/lbs.h>
#include <bluetooth/services/nus.h> // works without

#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/types.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/settings/settings.h>

#include "sensirion_gas_index_algorithm.h"
#include <math.h>

#include "sensirion_common.h"
#include "sensirion_i2c_hal.h"
#include "sgp40_i2c.h"

#define UART_BUF_SIZE CONFIG_BT_NUS_UART_BUFFER_SIZE
#define NEW_BT_GAP_ADV_SLOW_INT_MIN 0x06E0

#define BT_BLE_CUSTOM   BT_LE_ADV_PARAM(BT_LE_ADV_OPT_CONNECTABLE, NEW_BT_GAP_ADV_SLOW_INT_MIN, BT_GAP_ADV_SLOW_INT_MAX, NULL)
#define DEVICE_NAME             CONFIG_BT_DEVICE_NAME // configurable in prj.conf
#define DEVICE_NAME_LEN         (sizeof(DEVICE_NAME) - 1) //-1 to get rid of null terminator

static struct k_work adv_work; //workqueue
static atomic_t ready_to_send = ATOMIC_INIT(1); // Start "ready
static atomic_t ready_to_notify = ATOMIC_INIT(1);
static atomic_t ble_connected = ATOMIC_INIT(0);



static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
	BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static const struct bt_data sd[] = {
	BT_DATA_BYTES(BT_DATA_UUID128_ALL, BT_UUID_LBS_VAL),
};

static void advertising_start(void);

void read_compensation_values(uint16_t* compensation_rh,
                              uint16_t* compensation_t);

static void connected(struct bt_conn *conn, uint8_t err)
{
	if (err) {
		printk("Connection failed, err 0x%02x %s\n", err, bt_hci_err_to_str(err));
		return;
	}
    atomic_set(&ble_connected, 1);
	printk("Connected\n");
}

static void disconnected(struct bt_conn *conn, uint8_t reason)
{
	printk("Disconnected, reason 0x%02x %s\n", reason, bt_hci_err_to_str(reason));
    atomic_set(&ble_connected, 0);
}

static void recycled_cb(void)
{
	printk("Connection object available from previous conn. Disconnect is complete!\n");
	advertising_start();
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
	.connected        = connected,
	.disconnected     = disconnected,
	.recycled         = recycled_cb,
};

static void nus_received_cb(struct bt_conn *conn, const uint8_t *const data, uint16_t len) {
    printk("Received data: %.*s\n", len, data);
}

static void nus_sent_cb(struct bt_conn *conn) {
    printk("Data was sent successfully\n");
    atomic_set(&ready_to_send, 1); // set Sent flag
}

static void nus_send_enabled_cb(enum bt_nus_send_status status) {
    printk("Send enabled status: %d\n", status);
    atomic_set(&ready_to_notify, status); // set Notification flag
    int value = atomic_get(&ready_to_notify);
    printk("Atomic value: %d\n", value);
}

static struct bt_nus_cb nus_callbacks = {
    .received = nus_received_cb,
    .sent = nus_sent_cb,
    .send_enabled = nus_send_enabled_cb,
};

static void adv_work_handler(struct k_work *work) //workqueue for offloading
{
	int err = bt_le_adv_start(BT_BLE_CUSTOM, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));// reset this line to normal advertising
	if (err) {
		printk("Advertising failed to start (err %d)\n", err);
		return;
	}
	printk("Advertising successfully started\n");
}
static void advertising_start(void){
  k_work_submit(&adv_work);
}

int main(void) {
    int16_t error = 0;
    uint16_t sraw_voc = 0;
    int32_t voc_index_value = 0;
    unsigned int counter = 0;
    // Sampling interval in seconds
    // This code uses a fixed heating pulse of ca. 200 ms for the measurement
    // and thus, the sampling interval defines the duty cycle
    float sampling_interval = 5.f;

    // initialize gas index parameters
    GasIndexAlgorithmParams voc_params;
    GasIndexAlgorithm_init_with_sampling_interval(
        &voc_params, GasIndexAlgorithm_ALGORITHM_TYPE_VOC, sampling_interval);

    // initialize i2c communication used for SHT4x and SGP40
    sensirion_i2c_hal_init();
    
    int err = bt_enable(NULL); //enable bluetooth 

    if(err){ // check if the device is ready
        printk("failed to enable bluetooth\n");
        return 0;
    }

    err = bt_nus_init(&nus_callbacks);
    if (err) {
        printk("Failed to init NUS (err %d)\n", err);
        return 0;
    }

    k_work_init(&adv_work, adv_work_handler);
    advertising_start();

    for (;;) {
        if (!atomic_get(&ble_connected)) {
        /* Do NOT run sensor/heater/I2C work here */
            k_sleep(K_MSEC(500));   
            continue;
        }
        counter++;
        printk("Sample Number: %u\n", counter);
        // 1. Sleep: Total loop time should match the chosen sampling interval
        // Therefore we take into account the heater delay and the measurement
        // delays.
        sensirion_i2c_hal_sleep_usec(
            ((uint32_t)(sampling_interval * 1000) - 240) * 1000);

        // 2. Measure SHT4x  RH and T signals and convert to SGP40 ticks

        uint16_t compensation_rh = 28180; // 43% Humidity
        uint16_t compensation_t = 24672;  // 21°C

        // 3. Measure SGP40 signal with low power mode
        // 3.1 Request a first measurement to turn the heater on
        error = sgp40_measure_raw_signal(compensation_rh, compensation_t,
                                        &sraw_voc);
        if (error) {
            printk("Error executing sgp40_measure_raw_signals(): %i\n", error);
            continue;
        }

        // 3.2 Wait for the heater to reach temperature
        sensirion_i2c_hal_sleep_usec(170000);

        // 3.3 Request the actual measurement
        error = sgp40_measure_raw_signal(compensation_rh, compensation_t,
                                        &sraw_voc);

        if (error) {
            printk("Error executing sgp40_measure_raw_signals(): %i\n", error);
            continue;
        }

        // 3.4 Turn the heater off
        error = sgp40_turn_heater_off();

        if (error) {
            printk("Error executing sgp40_turn_heater_off(): %i\n", error);
            continue;
        }

        // 4. Process raw signals by Gas Index Algorithm to get the VOC and NOx
        // index values
        GasIndexAlgorithm_process(&voc_params, sraw_voc, &voc_index_value);
        printk("VOC Raw: %i\tVOC Index: %i\n", sraw_voc, voc_index_value);
        if (atomic_cas(&ready_to_send, 1, 0)) { // Sent flag
            if (atomic_get(&ready_to_notify) == 0) { //Notification Flag
                char ble_msg[254];
                snprintf(ble_msg, sizeof(ble_msg), "Count %i\tIndex %i\n", counter, voc_index_value);
                bt_nus_send(NULL, ble_msg, strlen(ble_msg));
                k_msleep(1000); //remove
            } else {
                // rollback ready_to_send since it wasn't actually used
                atomic_set(&ready_to_send, 1);
            }
        }
        k_msleep(50);//extra
        
    }

    return 0;
}