# Creating a custom board definition on the nRF54L15DK

As mentionned previously, Zephyr requires a board target to be defined for it build firmware. There are several pre-built manufacturer boards in the Zephyr github under [boards](https://github.com/zephyrproject-rtos/zephyr/tree/main/boards/nordic/nrf54l15dk). We will be using these files as a framework for which files we need for the nRF54L15. This guide will be following [Nordic's lesson on custom boards](https://academy.nordicsemi.com/courses/nrf-connect-sdk-intermediate/lessons/lesson-3-adding-custom-board-support/topic/exercise-1/), however, for the nRF54, there are additional steps that must be done.

## 1. Creating board folder on your local PC

To create a board target, you must have a folder to place all the necessary files that Zephyr can refer to. This is typically done by creating a folder to the root (C: for Windows, ex. C:/my_boards).

## 2. Follow the nRF Connect "Create a board " instructions

I have had trouble in the past copying files directly into the boards folder from a previous so I would recommend starting from scratch. These issues could have been a naming issue from Zephyr's side, but to avoid it completely, we will focus the nRF Connect instructions.

Open VS Code and go to the nRF Connect VS Code extension. Under the Welcome tab, it should say "Create a new board". Once clicked, it will open a window that can be easily filled. Refer to the nRF course naming coventions for how to fill the fields. Here is a snapshot of what course says.

![Create a new board fields defined in NRF Course](https://github.com/Ethos6326/intro-to-zephyr/blob/main/images/nrf_course_new_board.png)

It is important to fill in and remember the names you input. Ensure you changed the Board root to where your board folder is located. Once generated, you can open your board files in the generated folder located at your board root.

Here is mine for reference.

![Example custom board fields filled](https://github.com/Ethos6326/intro-to-zephyr/blob/main/images/create_a_new_board_example.png)

## 3. Point the build system to the custom board root directory

By default, the nRF Connect SDK looks for boards in the Zephyr defined folder mentionned before. To point to our new board root directory, follow the next steps.

Navigate to the Settings of the nRF Connect Extension (File -> Preferences -> Settings -> Extensions -> nRF Connect -> Board Roots -> Add Item), then add your board directory.

![Navigating](https://github.com/Ethos6326/intro-to-zephyr/blob/main/images/add_board_root_vscode.gif)

## 4. Edit generated board files

Look at the board folder you created. Inside you will various files such a Kconfig, DTSI, DTS and yaml. These files are the exact same that are made for the devkits, however, now it is named differently. Sadly, for the nRF54L15, the files require some tweaking and some files must created, according to the dev kit.

The board name in these steps is called "nrf54_voc_v3", replace it with your board name.

### **nrf54_voc_v3_nrf54l15_cpuapp_defconfig**

This file is a Kconfig fragment that is directly merged into the final build for any application targeting the specified board. Besides the default Kconfig symbols included in this file, you can also add any additional Kconfig symbols that should be enabled for all applications built for this board. For this example, I will assume that any needed KConfig symbols will be set in prj.conf. Review the Nordic course to understand any needed KConfig symbols. You can copy the contents of the file here into your board (make sure the name is changed to yours). 

### **nrf54_voc_v3-pinctrl.dtsi**

When generated, the pin control file will be empty and contain no peripherals. The pin control configuration for the dev kits will contain peripherals such as uart20 and uart30 (for debugging), spi00 (for external flash), and more that are not entirely necessary for a custom PCB. Additionally, there are two ways to handle the pin mux: one is having the pins defined in nrf54_voc_v3-pinctrl.dtsi directly which means any application that uses this board will have these pins mapped out and the other is having the pin control file empty for the board and handling it in an .overlay file for every application. Currently, the nrf54_voc_v3-pinctrl.dtsi published in this repository relies on an external overlay provided by an application.

To not use an .overlay, copy your typical pin selection code to nrf54_voc_v3-pinctrl.dtsi. It is that simple, however, know these pins will be configured for every application that uses this board.

![Diagram](https://github.com/Ethos6326/intro-to-zephyr/blob/main/images/adding_pin_selection_in_overlay_or_pinctrl.png)

For the future applications created for the prototype, it would be recommended to add the pin selection in nrf54_voc_v3-pinctrl.dtsi for it to be reused.

### **nrf54_voc_v3_common.dtsi**

This file was created to define the peripherals from the DK. The different hardware can be enabled or disabled accordingly. For example, in this example, I disabled the buttons and LEDs since our custom PCB might not use the same pins as the dev kit. These can be uncommented and added to their proper GPIO pins. How you fill out these peripherals on your needs. Often, you create nodes under the peripherals for your devices and link them to their compatible (.yaml) file (ex. solomon,ss1681). The compatible files will disclose which parameters are required and which can be customized. For example, it is necessary to define an I2C address for an I2C sensor.

### **nrf54l_05_10_15_cpuapp_common.dtsi**

This devicetree include file is the peripherals that are shared in Secure and Non-Secure applications. I copied this file from the devkit and did not try to change much other than unlinking any uart mention. The combination of all .dtsi might be possible, however, I have never done it. In here, it is important to ensure you have hfxo and lfxo which configure the internal capacitance of the crystal oscillators (if needed, change the value according to your crystal's load capacitance). 

### **nordic/nrf54l15_cpuapp.dtsi**

In your .dts file, you might have noticed that there is an pre-processor directive pointing to \nordic\nrf54l15_cpuapp.dtsi. If you navigate to this at [zephyr\dts\arm\nordic\nrf54l15_cpuapp.dtsi](https://github.com/zephyrproject-rtos/zephyr/blob/main/dts/arm/nordic/nrf54l15_cpuapp.dtsi) in the Zephyr Github, you can see it links to more directives that disclose the SoC registers and hardware. All you need to do is link it in your .dts that I will go over next.

### **nrf54_voc_v3_nrf54l15_cpuapp.dts**

Here is your device tree source file. I did not touch this file. This source files uses the directive we discussed linking the hardware and is depend on your SoC. 

Once you have copied the contents of the files listed, ensure you have your other generated files about CMake and KConfig. Although we did not modify them, they are necessary for the build process. Once again, confirm that all files mention your specific board name. 


## 5. Add or Remove .overlay file

As we had discussed the overlay file is necessary to enable the needed peripherals, however, if these configurations are already added to the custom board, they do not need to be added once again in an overlay.

**If using .overlay file, make sure to call it based on your board name (ex. [board_name]_nrf54l15_cpuapp.overlay)**

The content in the overlays should match the overlays in the example firmware for the dev kit.

## 6. Add the Build configuration, Pristine Build, then Flash

Now when specifying the board target, choose your board by clicking "Custom" and searching your board by name. 

![VS Code Build Config](https://github.com/Ethos6326/intro-to-zephyr/blob/main/images/edit_build_config_nrf_connect.gif)
