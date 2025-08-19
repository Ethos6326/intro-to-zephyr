# SGP40 + BLE using nRF54L15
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

Many of the headers included in this example are unnnecessary. Remove them accordingly. 

**Key Headers**

```C
#include "sensirion_gas_index_algorithm.h"

#include "sensirion_common.h"
#include "sensirion_i2c_hal.h"
#include "sgp40_i2c.h"
```

###
