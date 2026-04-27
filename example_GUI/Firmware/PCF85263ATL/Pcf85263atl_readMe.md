# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## PCF85263ATL-ARD: Real-Time Clock GUI application on FRDM -MCXN947 and FRDM-MCXA153


The PCF85263A is a Real-Time Clock (RTC) and calendar optimized for low power consumption, alarm and timestamp features and with automatic switching to battery on main power loss. It contains two separate modes: RTC mode and Counter Mode.

## Features and Benefits
1. Provides year, month, day, weekday, hours, minutes, seconds and 100th seconds based on a 32.768 kHz quartz crystal
2. Stop-watch mode for elapsed time counting. From 100th seconds to 999 999 hours
3. Two independent alarms
4. Battery back-up circuit
5. WatchDog timer
6. Three timestamp registers
7. Two independent interrupt generators plus predefined interrupts at every second, minute, or hour
8. Frequency adjustment via programmable offset register
9. Clock operating voltage: 0.9 V to 5.5 V
10. Configurable oscillator circuit for a wide variety of quartzes: CL = 6 pF, CL = 7 pF, and CL = 12.5 pF

- Here is the block diagram of PCF85263ATL: 

  [<img src="./images/block_diag.png" width="300"/>](mcxa153_con.png) 

- Here is the hardware image of PCF85263ATL: 

  [<img src="./images/board.png" width="300"/>](mcxa153_con.png) 

#### Boards: FRDM-MCXA153, FRDM-MCXN947
#### Categories: Real Time Clock
#### Peripherals: I2C
#### Toolchains: MCUXpresso IDE

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [FAQs](#step5) 
6. [Release Notes](#step6)

## 1. Software<a name="step1"></a>
<!-- - [IoT Sensing SDK (ISSDK) v1.8](https://nxp.com/iot-sensing-sdk) offered as middleware in MCUXpresso SDK for supported platforms -->
- [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso SDK v25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso IDE v24.12.0](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)

## 2. Hardware<a name="step2"></a>
- FRDM-MCXN947 MCU board
- FRDM-MCXA153 MCU board
- [PCF85263ATL-ARD] 
- Personal Computer
- Mini/micro C USB cable
- Jumper Wires

### 2.1 Hardware Connections

- Refer this table to make connections of pcf85263atl shield board with mcxa153 and mcxn947 baseboards.

  [<img src="./images/conntns.png" width="400"/>](conntns.png) 

- MCXA153 with PCF85263ATL

  [<img src="./images/mcxa153_con.png" width="300"/>](mcxa153_con.png)

- MCXN947 with PCF85263ATL
- NOTE: Do check MCXN947's schematics for GPIO line connections as different version of boards have different configurations, then make the respective changes in
"pinmux.c" file of "boards" folder in MCUXpresso. In our case, we have used Pin 29 of port 0 for INT A line and Pin 6 of port 2 for INT B line. 

  [<img src="./images/mcxn947_con.jpg" width="300"/>](mcxn947_con.jpg)

## 3. Setup<a name="step3"></a>
### 3.1 Step 1: Download and Install required Software(s)
- Install MCUXpresso IDE 24.12.0
- Download and Install [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947).
- Download and Install [MCUXpresso SDKv25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXA153).

### 3.2 Step 2: Clone the APP-CODE-HUB/dm-pcf85263atl-tiny-real-time-clock-demo-application
- Clone this repository to get the example projects.
- Change directory to cloned project folder:<br>
    cd *dm-pcf85263atl-tiny-real-time-clock-demo-application*

**Note:** If using Windows to clone the project, then please configure filename length limit using below command
 
**git config --system core.longpaths true**

## 4. Execution Steps<a name="step4"></a>

- After flashing the code using MCUxpresso, open the "example_GUI" folder of the project, inside that go for "host_setup" folder and download "PCF85263ATL_RTC" in your PC. 

- Open GUI application installed on Windows PC and assign COM port and select the sensor from the dropdown as mentioned.

  [<img src="./images/log1.png" width="500"/>](log1.png)

- Select the mode and baseboard, then press set and connect button. There are two modes in this RTC: RTC Mode and SW Mode.

### 4.1  Execution Steps: RTC Mode

- Here we have choosen RTC mode first. 

  [<img src="./images/log2.png" width="500"/>](log2.png)

- Respective Mode configuration tab will open up as per selected mode, now 'START RTC' to see the real time clock in black strip above. 

  [<img src="./images/log3.png" width="500"/>](log3.png)

- On pressing 'SET CONFIGS', respective Device configurations will open up where user can see all other features. 
- Here we have selected 'SET RTC' feature, on entering the respective data, press 'GO' to see the updated RTC in black strip. 

- NOTE: While configuring RTC/Alarms, it is recommended to first stop RTC, then configure, then restart.

  [<img src="./images/log4.png" width="500"/>](log4.png)

- For testing Alarms, Select 'ALARM1' feature, enter the respective data and on matching it with real time clock, ALARM LED will glow up to red color as shown below. 

- To clear LED, Press 'CLEAR ALARM' button. 

  [<img src="./images/log5.png" width="500"/>](log5.png)

- For testing timestamps, Select 'TIMESTAMP1' feature:
- Select event and press 'SET TS1'
- press 'SW1' on PCF85263ATL board.
- press 'READ' in GUI to see the respective time on which the event   happened, Also, respective TS LED will glow up on getting any TS interrupt.  
- To clear timestamp, press 'CLEAR TS'.
- NOTE: TS LED is used to indicate any event occur. For eg., If you enable both TS1 and TS2, then LED of both TS1 and TS2 will glow up irrespective of any event. In order to see only one TS LED glow at a time, Disable other timestamps by selecting "NO timestamp". 

  [<img src="./images/log6.png" width="500"/>](log6.png)

- For testing Periodic Interrupts, Select 'SET PI' feature, then Select respective PI. 
- Here we have selected seconds interrupt, which means interrupt will occur every second and PI counter in black strip will increase every second until you select 'No PI'. 

  [<img src="./images/log9.png" width="500"/>](log9.png)

- For Testing Watchdog Timer, Select 'WATCHDOG TIMER' feature:
- Enter counter value from 1-31. 
- select clock frequency.
- select Mode (In single mode, counter will decrement to 0 and stops whereas in repeat mode, counter will decrement to 1 and again start from intial value and so on)
- Set watchdog and see the 'WD' counter in black strip decreasing decremently. 

  [<img src="./images/log8.png" width="500"/>](log8.png)

- For testing Battery Switch Over, Select 'Battery SW over' feature: 
- Enable the BSO, and press 'SET BSO'.
- Remove GND and VCC jumper wire connection between baseboard and shield board and then reconnect. 
- User will see 'Battery SW over LED' in black strip glows up to red, indicating RTC was on battery mode. 

  [<img src="./images/log7.png" width="500"/>](log7.png)

- To see All register values, Select 'READ ALL REGISTER' feature.

  [<img src="./images/log10.png" width="500"/>](log10.png)

- NOTE: To change RTC mode to Stopwatch mode, Firstly 'STOP RTC' in 'mode configuration tab', then move to 'device setting tab' to disconnect the current connection first. Then select mode as 'Stopwatch'. 

### 4.2 Execution steps: StopWatch Mode

  [<img src="./images/log11.png" width="500"/>](log11.png)

- Respective 'Mode configuration tab' will open up as per selected mode. 
- Here User can start, stop, reset Stopwatch. 
- 'SET CONFIGS' will open up respective counter mode features.

  [<img src="./images/log12.png" width="500"/>](log12.png)

- Device Configuration Tab in case of Stopwatch mode, User can play with it just like RTC mode explained above. 

  [<img src="./images/log13.png" width="500"/>](log13.png)

- NOTE: On getting any error prompts, it is recommended to hard reset the board and restart the GUI. 
## 5. FAQs<a name="step5"></a>

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXA153-blue)]()
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-REAL%20TIME%20CLOCK-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=rtc)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I2C-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=i2c)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=mcux)

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 6. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | GUI release on Application Code Hub        | December 23<sup>th</sup> 2025 |
