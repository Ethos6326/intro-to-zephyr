# Introduction to Zephyr with nRF boards from Nordic
Nordic’s nRF54L15 has shown significantly low current consumption when compared to other microcontrollers. To achieve this low consumption, nRF boards have relied on the Zephyr Project to implement simple power-saving features to complement their low-power MCUs. In this format, every custom nRF PCB must be integrated into the Zephyr ecosystem. Each board must have its own devicetree to define its pin functionality and configure necessary parameters for its peripherals such as UART, I2C, and SPI. 
## Table of Content
[Getting Started](#getting-started-with-nordic)
[Understanding the Firmware](https://github.com/Ethos6326/intro-to-zephyr?tab=readme-ov-file#2-understanding-the-firmware)
[Possible steps for a Custom PCB](https://github.com/Ethos6326/intro-to-zephyr?tab=readme-ov-file#3-potential-steps-for-custom-pcb)

## General Steps for custom nRF PCB
### 1. Getting Started with Nordic 
**Complete Nordic Fundamental & Intermediate Course**

Nordic has created [courses](https://academy.nordicsemi.com/) for people interested in learning Zephyr RTOS and the nRF Connect SDK. The courses will run through important topics needed for nRF boards such as communication protocols such as I2C and SPI. More importantly, it will guide you on how to download the nRF Connect SDK and other dependencies. The rest of these instructions will rely on the fundamental concepts learned in these courses. If needed, supplemental resources are available online such as [Shawn Hymel's Digikey series](https://www.youtube.com/watch?v=mTJ_vKlMS_4&list=LL&index=8&t=858s) on Zephyr. I also have created multiple Google Slides running through concepts for topics such as I2C and Bluetooth. In those presentations, I also suggest and recommend other resources to optimize the applications in terms of power consumption and more professional presentation.

**Read Nordic Devzone tickets about the nRF54**

I would recommend that you read this [article](https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/essential-pin-planning-guidelines-for-the-nrf54l-series) about the nRF54L15 and pin assignments. They go over the ports on the 54L series and mention a useful non-official [pin assignment tool](https://hlord2000.github.io/).

**Download extra Nordic Applications**
   
This project relies on Nordic tools to enable certain features.
- **nRF Connect for Desktop**: Tools for Power Profiler Kit, flashing, setting the VDD voltage on nRF54L15DK, and more.
- **nRF Connect for Mobile** (Android & iOS): Features for BLE such as pairing to nRF boards with Bluetooth, sending sending sensor values through NUS (Nordic UART Service), and more.

### 2. Understanding the Firmware
Over my work term, I completed several tasks for the completion of the Custom PCB. These applications will need to be combined for the final product. Each application has its own READ.md to explain its relevant concepts. Go through these examples to understand how they were implemented on the Dev kit.

**Look Through Completed Tasks**:

- [SGP40 & BLE](https://github.com/Ethos6326/intro-to-zephyr/tree/main/examples/SGP40/SGP40_BLE_nRF54_DONE) - VOC Sensor & Bluetooth Low Energy
- [NFC - Near-Field Communication](https://github.com/Ethos6326/intro-to-zephyr/tree/main/examples/NFC_URL_DONE) - NFC sample working that opens a website on phones when tapped.
- [E-Paper Display](https://github.com/Ethos6326/intro-to-zephyr/tree/main/examples/E_Paper_SPI_nRF54) - 200x200 E-Paper display(uses SSD1681) using [LVGL](https://docs.lvgl.io/master/intro/getting_started/learn_the_basics.html#overview) and [MIPI-DBI Device Driver API](https://docs.nordicsemi.com/bundle/ncs-2.1.2/page/zephyr/hardware/peripherals/display/index.html).

### 3. Potential Steps for Custom PCB

As any future purchase of a nRF54 PCB will be past my workterm, I will suggest potential steps I would take if I would have received the PCB. 

A custom PCB needs to be safely integrated into the Zephyr Ecosystem. To do so, we need to understand how boards conforms to Zephyr's standards. Typical applications rely on previously built board targets made for development kits to define their base pins. A devicetree overlay is then added to the application to enable peripherals needed from that board target and define pins to said peripherals. This overlay contains bindings(.yaml) that are assigned to devices for Zephyr to understand their purpose and demand required properties for this device (ex. I2C Address for an I2C device). The example applications have overlays included, however, to see what the .yaml looks like you need to build the project or look directly at the Zephyr Project Github repository. 

I have created an example board that has all needed peripherals and disables some that will not be used in the PCB (ex. uart20 & uart30). Read how I completed this in the README.md over there.

**Understand how to make custom board definition based on example**

- [Custom Board](https://github.com/Ethos6326/intro-to-zephyr/tree/main/examples/boards/nrf54_voc_v3) - Created custom board definition that was tested on the nRF54L15DK.
