# Using SPI Displays(e-paper) in Zephyr with LVGL

## Table of content

[Wiring Diagram](#wiring-diagram)

[Getting Started with Displays in Zephyr](#getting-started-with-displays-in-zephyr)

[Run through LVGL](#run-through-lvgl)

[Future work: Using EEZ Studio](#future-work-using-eez-studio)

## Wiring Diagram 

| E-Paper | Pin |
| --- | --- |
| VCC | VDDIO |
| GND | GND |
| DIN/MOSI | P1.13 |
| CLK | P1.11 |
| CS | P1.8 |
| DC | P1.9 |
| RST | P1.10 |
| BUSY | P1.7 |

## Getting Started with Displays in Zephyr

This example requires a display that is connected through SPI. Typically, for using SPI, the application's overlay would enable a SPI peripheral and define the pins for the communication protocol. In this project, this step was completed, however, on top of SPI, an MIPI-DBI SPI node to hold the e-paper controller. MIPI-DBI is an interface capable of controlling compliant displays. Zephyr lists that [MIPI-DBI has 3 interface types](https://docs.zephyrproject.org/latest/hardware/peripherals/mipi_dbi.html) including SPI. To allow this, the SPI device must be linked for the controller to MIPI-DBI commands in the overlay.  

**nrf54l15dk_nrf54l15_cpuapp_ns.overlay**
```dts
#include <zephyr/dt-bindings/mipi_dbi/mipi_dbi.h>

/* uart20 is being used for serial communication, so use spi21*/ 
&spi21 {
    compatible = "nordic,nrf-spim";
    status = "okay";
    pinctrl-0 = <&spi21_default>;
    pinctrl-1 = <&spi21_sleep>;
    pinctrl-names = "default", "sleep";
    cs-gpios = <&gpio1 8 GPIO_ACTIVE_LOW>;
};


/ {
    chosen {
        zephyr,display = &epaper;
    };

    mipi_dbi_waveshare_epaper {
    compatible = "zephyr,mipi-dbi-spi";
    spi-dev = <&spi21>;
    dc-gpios = <&gpio1 9 GPIO_ACTIVE_HIGH>;
    reset-gpios = <&gpio1 10 GPIO_ACTIVE_LOW>;

    #address-cells = <1>;
    #size-cells = <0>;
    // write-only;

        epaper: ssd16xxfb@0 {
            compatible = "solomon,ssd1681";
            mipi-max-frequency = <24000000>;
            reg = <0>;
            rotation = <270>;
            width = <200>;
            height = <200>;
            busy-gpios = <&gpio1 7 GPIO_ACTIVE_HIGH>;
        };
    };
};

&pinctrl {
    spi21_default: spi21_default {
        group1 {
            psels = <NRF_PSEL(SPIM_SCK, 1, 11)>,
            <NRF_PSEL(SPIM_MOSI, 1, 13)>,
            <NRF_PSEL(SPIM_MISO, 1, 14)>;
        };
    };  
    spi21_sleep: spi21_sleep {
        group1 {
            psels = <NRF_PSEL(SPIM_SCK, 1, 11)>,
            <NRF_PSEL(SPIM_MOSI, 1, 13)>,
            <NRF_PSEL(SPIM_MISO, 1, 14)>;
            low-power-enable;
        };
    };
};
```

## Run through LVGL

LVGL is a versatile graphics library capable of making various different visual designs. It is commonly used in Zephyr projects. LVGL has plenty of documentation and a helpful start-up guide.

[IMAGE of LVGL sample]

Using the general framework provided by LVGL, we understand that LVGL needs a display and a method to flush this display. The flush callback is dependent on the system, therefore, LVGL allows users to customize to their application. For this project, the option to use Zephyr's Display APIs is available to binding to the necessary controller. Zephyr forwards the request to the SSD1681 Driver which is then connected to MIPI-DBI helpers that send commands and data over SPI. 

Once the flush callback is filled, the only other custom lines of code are the defining the device to the SSD1681 driver and checking the connection.

## Future work: Using EEZ Studio



