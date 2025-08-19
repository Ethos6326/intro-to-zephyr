# SGP40 + BLE using nRF54L15DK (not Custom PCB)

## Table of content

[Wiring Guide](#wiring-guide)

[Firmware Overview](#firmware-overview)

## Wiring Guide for the nRF54 Development Kit using the SGP40 Breakout board

| Function  | Pins |
| ------------- | ------------- |
| 3V3 | VDDIO |
| I2C_SDA  | P1.12 |
| I2C_SCL  | P1.11 |
| GND | GND |

Note: VDDIO should go to VIN for the breakout board, however, it is missing a regulator therefore plug into 3V3 directly.

## Firmware Overview

### 1. Create devicetree overlay for the nRF54L15DK

Firstly, Zephyr will want the code to be associated with a "board" that has a devicetree. To enable the peripherals in that devicetree, a devicetree overlay file must be created. For any nRF54DK application, a file called nrf54l15dk_nrf54l15_cpuapp.overlay is created. Note: Do not use the */ns variant as it adds extre security, increasing power consumption.

```
nrf54l15dk_nrf54l15_cpuapp.overlay
```

This example has done it for you, specifically it has enable a I2C peripheral for the sensor. The pins were chosen were SCL as P1.11 and SDA as P1.12, however, any pins in that port could have been chosen for the specific I2C peripheral enabled as long as SCL is on a clock pin. Some pins on the nRF54L15DK are used by other components, which can be disabled, however, confirm that they are not required for usage. Use the nRF54L block diagram to see available peripherals on each port.

![nRF54 Block Diagram](/images/nrf54_block_diagram.png)
 
Here we can see that TWIM22 is available on Port 1, therefore, P1.11 and P1.12 are appropriate. 

**Overlay for this project**

```
// To get started, press Ctrl+Space to bring up the completion menu and view the available nodes.

// You can also use the buttons in the sidebar to perform actions on nodes.
// Actions currently available include:

// * Enabling / disabling the node
// * Adding the bus to a bus
// * Removing the node
// * Connecting ADC channels

// For more help, browse the DeviceTree documentation at https://docs.zephyrproject.org/latest/guides/dts/index.html
// You can also visit the nRF DeviceTree extension documentation at https://docs.nordicsemi.com/bundle/nrf-connect-vscode/page/guides/ncs_configure_app.html#devicetree-support-in-the-extension


&i2c22 {
  status = "okay";
  pinctrl-0 = <&i2c22_default>;
  pinctrl-1 = <&i2c22_sleep>;
  pinctrl-names = "default", "sleep";
  mysensor: mysensor@59{
  compatible = "i2c-device";
  status = "okay";
  reg = < 0x59 >;
 };
};  
&pinctrl {
  /omit-if-no-ref/ i2c22_default: i2c22_default {
    group1  {
      psels = <NRF_PSEL(TWIM_SCL, 1, 11)>,
              <NRF_PSEL(TWIM_SDA, 1, 12)>;
    };
  };  
  /omit-if-no-ref/ i2c22_sleep: i2c22_sleep {
    group1  {
      psels = <NRF_PSEL(TWIM_SCL, 1, 11)>,
              <NRF_PSEL(TWIM_SDA, 1, 12)>;
      low-power-enable;
    };
  };
};

&adc {
	status = "disabled";
};
```

Note: With more research, more peripherals, such as ADC, could be turned off to save power. 

### 2. Adding prj.conf

Every project should have a prj.conf to enable and disable Kconfig options, according to the application. In this example, some Kconfigs had to be switched on. Disabling Kconfig options such as CONFIG_SERIAL can save power by eliminating functions that require constant attention such as logging.

```
# I2C support
CONFIG_I2C=y

# Enable logging to see output via UART or RTT
CONFIG_LOG=n
#CONFIG_LOG_DEFAULT_LEVEL=3

# Enable console output (via printk or logging)
CONFIG_CONSOLE=n
CONFIG_PRINTK=n
# Power-saving
#CONFIG_TFM_LOG_LEVEL_SILENCE=y
CONFIG_SERIAL=n

# Below are from peripheral_lbs
CONFIG_NCS_SAMPLES_DEFAULTS=n

CONFIG_BT=y
CONFIG_BT_PERIPHERAL=y
CONFIG_BT_DEVICE_NAME="EPSOLAIRES"

# Enable NUS 
CONFIG_BT_NUS=y

CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048

#Enable UART
CONFIG_UART_CONSOLE=n
CONFIG_STDOUT_CONSOLE=n

# Enable stack (in case malloc/free is used)
CONFIG_MAIN_STACK_SIZE=2048
```

### 3. Edit necessary headers and .c files according to manufacturer

Sensirion provides their gas-sensing algorithm and expects you to provide the HAL for your application. In our case, the sensirion_hal_i2c.c & sgp40_i2c_example_usage.c had to be written. The sensirion_hal_i2c.c had empty functions requesting APIs for reading and writing on the I2C bus. Any function listed as IMPLEMENT was modified.

**For sensirion_hal_i2c.c**
This file requested the implementation of I2C APIs for the given system, in our case Zephyr.

First, we call upon the devicetree to provide an I2C device with a node label mysensor. Then, we fill the I2C struct with the device information retrieved from the node, which is linked to an I2C binding file (i2c-device.yaml).
```
#define I2C_NODE DT_NODELABEL(mysensor)
/* I2C device. */
static const struct i2c_dt_spec i2c_dev = I2C_DT_SPEC_GET(I2C_NODE);
```

Once this is complete, we are able to use our I2C APIs; i2c_write_dt and i2c_read_dt. 

**For sgp40_i2c_example_usage.c**

The implementation of BLE is portable across projects. This example relies on barebones NUS to send data across Bluetooth. 

Firstly, we need to advertise as a peripheral (nRF54) for a central device (a phone) to find the device and pair. Previously, advertising was seen as a non-essential task that could be completed in the workqueue.

```

```


### . Add all necessary includes

Many of the headers included in this example are unnecessary. Remove them accordingly. 

**Key Headers in sgp40_i2c_example_usage.c**

```C
#include "sensirion_gas_index_algorithm.h" // All headers provided by manufacturer
#include "sensirion_common.h"
#include "sensirion_i2c_hal.h"
#include "sgp40_i2c.h"

#include <zephyr/bluetooth/bluetooth.h> // All headers for BLE
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>
#include <bluetooth/services/lbs.h> // UUID
#include <bluetooth/services/nus.h> // Nordic UART Service

#include <zephyr/kernel.h> // Zephyr
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
```

**Key Headers in sensirion_i2c_hal.c**

```C
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/i2c.h> // I2C

#include "sensirion_common.h" // Other headers from manufacturer
#include "sensirion_config.h"
#include "sensirion_i2c_hal.h"
```
