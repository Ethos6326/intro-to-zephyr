# SGP40 + BLE using nRF54L15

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

### 1. Add all necessary includes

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

### 2. Create devicetree overlay for the nRF54L15DK

Firstly, Zephyr will want the code to be associated with a "board" that has a devicetree. To enable the peripherals in that devicetree, a devicetree overlay file must be created. For any nRF54DK application, a file called nrf54l15dk_nrf54l15_cpuapp.overlay is created. 

```
nrf54l15dk_nrf54l15_cpuapp.overlay
```

This example has done it for you, specifically it has enable a I2C peripheral for the sensor. The pins were chosen were SCL as P1.11 and SDA as P1.12, however, any pins in that port could have been chosen for the specific I2C peripheral enabled as long as SCL is on a clock pin. Some pins on the nRF54L15DK are used by other components, which can be disabled, however, confirm that they are not required for usage. Use the nRF54L block diagram to see available peripherals on each port.

![nRF54 Block Diagram](/images/nrf54_block_diagram.png)


### 3. Edit necessary headers and .c files according to manufacturer

Sensirion provides their gas-sensing algorithm and expects you to provide the HAL for your application. In our case, the sensirion_hal_i2c.c & sgp40_i2c_example_usage.c had to be written. The sensirion_hal_i2c.c had empty functions requesting APIs for reading and writing on the I2C bus. 
