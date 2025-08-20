# Introduction to Zephyr with nRF boards from Nordic
Nordic’s nRF54L15 has shown significantly low current consumption when compared to other microcontrollers. To achieve this low consumption, nRF boards have relied on the Zephyr Project to implement simple power-saving features to complement their low-power MCUs. In this format, every custom nRF PCB must be integrated into the Zephyr ecosystem. Each board must have its own devicetree to define its pin functionality and configure necessary parameters for its peripherals such as UART, I2C, and SPI. 
## Table of Content
[Getting Started](#getting-started-with-nordic)

## General Steps for custom nRF PCB
### 1. Getting Started with Nordic 
**Complete Nordic Fundamental & Intermediate Course**

Nordic has created [courses](https://academy.nordicsemi.com/) for people interested in learning Zephyr RTOS and the nRF Connect SDK. The courses will run through important topics needed for nRF boards such as communication protocols such as I2C and SPI. More importantly, it will guide you on how to download the nRF Connect SDK and other dependencies. The rest of these instructions will rely on the fundamental concepts learned in these courses. If needed, supplemental resources are available online such as [Shawn Hymel's Digikey series](https://www.youtube.com/watch?v=mTJ_vKlMS_4&list=LL&index=8&t=858s) on Zephyr. I also created multiple Google Slides running simple instructions for topics such as I2C and Bluetooth. In those presentations, I also suggest and recommend other resources to optimize the applications in terms of power consumption and more professional presentation.

**Download extra Nordic Applications**
   
This project relies on Nordic tools to enable certain features.
- **nRF Connect for Desktop**: Tools for Power Profiler Kit, flashing, setting the VDD voltage on nRF54L15DK, and more.
- **nRF Connect for Mobile** (Android & iOS): Features for BLE such as pairing to nRF boards with Bluetooth, sending sending sensor values through NUS (Nordic UART Service), and more.
### 2. Understanding the Firmware
Over my work term, I completed several tasks for the completion of the Custom PCB. These applications will need to be combined for the final product. Each application has its own READ.md to explain its relevant concepts. Go through these examples to understand how they were implemented on the Dev kit.

**Completed Tasks**:

3. [SGP40 & BLE](https://github.com/Ethos6326/intro-to-zephyr/tree/main/examples/SGP40/SGP40_BLE_nRF54_DONE) - VOC Sensor & Bluetooth Low Energy
4. NFC - Near-Field Communication

### 3. Potential Steps for Custom PCB

As any future purchase of a nRF PCB will be past my work term, I will need to suggest potential steps I would take if I received.
