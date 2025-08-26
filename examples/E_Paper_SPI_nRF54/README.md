# Using SPI Displays(e-paper) in Zephyr with LVGL

## Table of content

[Wiring Diagram](#wiring-diagram)

[Getting Started with Displays in Zephyr](#getting-started-with-displays-in-zephyr)

[Run through LVGL](#run-through-lvgl)

[Future work: Using EEZ Studio](#future-work:-using-eez-studio)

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

## Run through LVGL

## Future work: Using EEZ Studio
