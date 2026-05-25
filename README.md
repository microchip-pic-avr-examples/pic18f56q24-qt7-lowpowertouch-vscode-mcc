<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Low-Power Touch Using the PIC18F56Q24 Microcontroller with QT7 Xpro

 ## Overview

This example showcases a low-power touch application using the PIC18F56Q24 Curiosity Nano board in combination with the QT7 Xplained Pro extension board. The project uses the three sensors available as a slider in the QT7. These sensors are grouped together as a lump sensor and configured as a low-power sensor, allowing the entire surface to function as a wake‑up sensor.

 ## Related Documentation

 - [PIC18F56Q24 Data Sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/PIC18F26-45-46-55-56Q24-Microcoontroller-Data-Sheet-XLP-DS40002503.pdf)
 - [QT7 Explained Pro Hardware User Guide](https://ww1.microchip.com/downloads/aemDocuments/documents/OTH/ProductDocuments/UserGuides/QT7XplainedProUserGuide50002725A.pdf)
 - [Touch Sensing Online Documentation](https://onlinedocs.microchip.com/oxy/GUID-1B9D4635-2151-4E5D-9BFB-EE9E513397AC-en-US-16/index.html)
 - [Capacitive Touch Sensor Design Guide AN2934](https://onlinedocs.microchip.com/oxy/GUID-A8A0085D-58D1-4E41-A07D-B93BFDE11AFE-en-US-4/index.html)

## Hardware Used

 - [PIC18F56Q24 Curiosity Nano Evaluation Kit (EV01E86A)](https://www.microchip.com/en-us/development-tool/ev01e86a)
 - [Curiosity Nano Touch Adapter (AC80T88A)](https://www.microchip.com/en-us/development-tool/ac80t88a)
 - [QT7 Xplained Pro Extension Kit (ATQT7-XPRO)](https://www.microchip.com/en-us/development-tool/atqt7-xpro)
 - USB Type-C® to USB-A 2.0 cable

## Software Used

 - [MPLAB® Tools for VS Code® 1.2.5 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code)
 - [MPLAB® XC8 v3.10.0 or newer compiler](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc8)
 - [Microchip PIC18F-Q Series Device Support v1.30.487 or newer](https://packs.download.microchip.com/)

## Hardware Setup

 The PIC18F56Q24 Curiosity Nano is mounted on the Curiosity Nano Touch Adapter which has two extension headers. The QT7 Xplained Pro is connected to the extension header 1, as shown below.

 ![pic18f56q24_qt7](./images/pic18f56q24_qt7.png)

## Software Setup

MPLAB Tools for VS Code was used for generating software libraries, writing code and debugging the application. MPLAB Tools for VS Code includes the Microchip Code Configurator (MCC) for generating drivers and libraries for the MCU, making it easy to prototype an application quickly.

## Project Configuration

#### Touch Sensor Setup

To setup the low-power touch sensor, the Touch Configurator Plugin in the MCC is used. When the plugin is opened, follow the steps to create your desired touch sensors. In this case, configure three buttons for the slider in the QT7 Xplained pro. Select all three buttons and create a lump sensor. Then select the lump sensor and configure it as low power.

 ![pic18f56q24_lowpowersensor](./images/pic18f56q24_lowpowersensor.png)

Configure the required parameters and complete the steps required in the important notes.

 ![pic18f56q24_importantnotes](./images/pic18f56q24_importantnotes.png)

It is recommended to configure a button and tune it with the help of data visualizer before configuring it as low power. Once the button is tuned, the data visualizer has to be disabled and the button can be configured as low power.

#### Touch Parameters

The touch parameters that affect low-power operation are:

- Oversample
- Low power measurement period
- Baseline update period
- Pre-charge time and Acquisition time

Higher oversample increases current consumption. Similarly, less frequent low‑power measurement period and baseline update period reduce current usage. These parameters must be adjusted according to the application requirements.

Pre‑charge and acquisition times also influence current consumption. Shorter pre‑charge and acquisition times help reduce current. However, the appropriate values depend on the sensor size. Larger sensors typically require longer pre‑charge and acquisition times, while smaller sensors can use shorter times, provided the sensor is fully charged and proper charge transfer is maintained.

#### Operating Clock Frequency & Supply Voltage

A higher system clock frequency increases current consumption because tasks are completed more quickly. To minimize current usage, configure the system clock to the lowest frequency that still meets the application’s performance requirements.

A higher supply voltage results in increased current consumption.

#### Pin Configuration

Unused pins must not be left floating, as this can cause leakage currents and increase overall device current. To prevent this, such pins must be configured either as OUTPUT and driven LOW, or as INPUT and set to ANALOG mode. This helps minimize leakage and reduces power consumption.

If a pin is not used but remains electrically connected in the system, configuring it as OUTPUT and LOW may still draw some current. In these cases, it is preferable to configure the pin as INPUT and ANALOG.

If a pin cannot be configured in ANALOG mode, it has to be configured as an OUTPUT and driven LOW.

 ![pic18f56q24_pins1](./images/pic18f56q24_pins1.png)
 ![pic18f56q24_pins2](./images/pic18f56q24_pins2.png)

#### Peripheral Module Disable (PMD)

The Peripheral Module Disable feature allows unused peripherals to be deactivated, preventing unnecessary power consumption and reducing overall current usage. Disable all peripherals except SYSCLK, ADC, and TMR2. Additional peripherals have to be enabled only as required by the application.

 ![pic18f56q24_pmd](./images/pic18f56q24_pmd.png)


#### Configuration Bits

Disable the Watch Dog Timer (WDT) and Brown Out Reset (BOR).

#### Optimization

A project optimized for size results in fewer CPU instructions being executed, allowing the device to enter Sleep mode sooner and remain there longer, which reduces overall device current consumption.


### Configuration of the example project

| Parameter                    | Value              |
|------------------------------|--------------------|
| No of buttons                | 3 + 1 (lumped)     |
| System Clock                 | 32 MHz             |
| Pre charge time              | 48                 |
| Acquisition time             | 16                 |
| Oversample                   | 32                 |
| Touch measurement period     | 20 ms              |
| Low power measurement period | 12 8ms             |
| Baseline update period       | 2s                 |
| Touch inactivity time-out    | 5s                 |
| Optimization                 | S                  |


| Supply Voltage               | Measured current   |
|------------------------------|--------------------|
| 1.8V                         | 18 uA              |
| 3.3V                         | 20.6 uA            |
| 5V                           | 21.6 uA            |


## Operation

Once the desired project is generated, build and program the device. In this example I have use the onboard LED to visualize the touch. After the device is programmed, it will stay active and go into Sleep after the touch inactivity period. When the slider of the QT7 Xplained Pro is touched, the device will wake up and the LED will glow.

Refer to the Low-Power Measurement section in the Curiosity Nano's user guide to measure the current.

## Conclusion

This code example explains the steps to be followed when creating a low power touch application. The MCC and the touch configurator plugin makes it easy to set up and configure the application.