# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

# Universal RTC GUI running on FRDM-MCXN947 and FRDM-MCXA153

This demo application provides a Graphical User Interface for RTC families which allows the user to easily explore the different functions of the driver to use the RTC controller features for interrupts, offset modes, correction interrupts, alarm control, Timer control etc., of three RTC devices namely PCF85263ATL, PCF85063TP and PCF85263AT.  

### PCF85063AT Block Diagram

  [<img src="./images/PCF85063AT_block_diagram.PNG" width="300"/>](PCF85063AT_block_diagram.PNG)

### Key Features of PCF85063AT RTC driver

- Provides year, month, day, weekday, hours, minutes, and seconds information.
- On board Power LED (D1) and Interrupt LED (D2) to detect the power supply and interrupt generation respectively.
- Minute, Half minute and alarm interrupt functionalities.
- PCF85063AT supports countdown timer feature to get an interrupt in the range from 244 μs to 4 hours 15 min.
- Programmable clock output for peripheral devices (32.768 kHz, 16.384 kHz, 8.192 kHz, 4.096 kHz, 2.048kHz, 1.024 kHz, and 1 Hz) 
- Clock operating voltage: 0.9 V to 5.5 V
- Provides two offset modes under which correction of clock pulse can be done and tested using correction interrupts. 

### PCF85063TP Block Diagram

  [<img src="./images/PCF85063TP_block_diag.png" width="300"/>](PCF85063AT_block_diagram.PNG)

### Key Features of PCF85063TP RTC driver

- Provides year, month, day, weekday, hours, minutes, and seconds information.
- On board Power LED (D1) and Interrupt LED (D2) to detect the power supply and interrupt generation respectively.
- Minute and Half minute interrupt functionalities.
- Programmable clock output for peripheral devices (32.768 kHz, 16.384 kHz, 8.192 kHz, 4.096 kHz, 2.048kHz, 1.024 kHz, and 1 Hz) 
- Clock operating voltage: 0.9 V to 5.5 V
- Provides two offset modes under which correction of clock pulse can be done and tested using correction interrupts. 

### PCF85263ATL Block Diagram

  [<img src="./images/block_diag.png" width="300"/>](PCF85063AT_block_diagram.PNG)

## Key Features of PCF85263ATL RTC driver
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
#### Boards: FRDM-MCXA153, FRDM-MCXN947
#### Sheild Boards: PCF85063AT, PCF85063TP, PCF85263ATL
#### Categories: Real Time Clock
#### Peripherals: I2C
#### Toolchains: MCUXpresso IDE

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [Support](#step5) 
6. [Release Notes](#step6)

## 1. Software<a name="step1"></a>
<!-- - [IoT Sensing SDK (ISSDK) v1.8](https://nxp.com/iot-sensing-sdk) offered as middleware in MCUXpresso SDK for supported platforms -->
- [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso SDK v25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso IDE v24.12.0](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)

## 2. Hardware<a name="step2"></a>
- FRDM-MCXN947 MCU board
- FRDM-MCXA153 MCU board
- PCF85263ATL-ARD
- PCF85063AT-ARD
- PCF85063TP-ARD
- Personal Computer
- Mini/micro C USB cable
- Jumper Wires

### 2.1 Hardware Connections

### 1. PCF85263ATL
- Refer the below table to make connections of pcf85263atl shield board with mcxa153 and mcxn947 baseboards.

    [<img src="./images/conntns.png" width="400"/>](conntns.png) 

- MCXA153 with PCF85263ATL

    [<img src="./images/mcxa153_con.png" width="300"/>](mcxa153_con.png)

- MCXN947 with PCF85263ATL 

    [<img src="./images/mcxn947_con.jpg" width="300"/>](mcxn947_con.jpg)

### 2. PCF85063TP

- Refer the below table to make connections of Pcf85063tp shield board with mcxa153 and mcxn947 baseboards just like above. 

    [<img src="./images/PG_TP.png" width="300"/>](mcxn947_con.jpg)

### 3. PCF85063AT

- Refer the below table to make connections of pcf85063at shield board with mcxa153 and mcxn947 baseboards just like pcf85263atl. 

    [<img src="./images/PG_AT.png" width="300"/>](mcxn947_con.jpg)

## 3. Setup<a name="step3"></a>
### 3.1 Step 1: Download and Install required Software(s)
- Install MCUXpresso IDE 24.12.0
- Download and Install [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947).
- Download and Install [MCUXpresso SDKv25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXA153).

### 3.2 Step 2: Clone the APP-CODE-HUB/dm-pcf85063at-tp-real-time-clock-demo-app
 
- Clone this repository to get the example projects.
- Change directory to cloned project folder:<br>
    cd *dm-pcf85x63xx-real-time-clock-demo-app*

**Note:** If using Windows to clone the project, then please configure filename length limit using below command

## 4. Execution Steps<a name="step4"></a>

### 4.0 Step 1: Firmware Flashing for PCF85063AT and PCF85063TP:

- Open "example_GUI" folder of the project, then "Firmware > Common_PCF85063AT_TP" folder and download the code to flash it using MCUxpresso.  

### 4.0 Step 2: Firmware Flashing for PCF85263ATL:

- Open "example_GUI" folder of the project, then "Firmware > PCF85263ATL" folder and download the code to flash it using MCUxpresso. 

### 4.1 GUI Flashing (Common for all): 

- After flashing the code, open the 
"example_GUI" folder of the project,
then "Host_Setup > RTC_GUI" folder and download "RTC_GUI" in your PC. 

- Open GUI application installed on Windows PC and assign COM port and select the sensor from the dropdown as mentioned. Here firstly, we are testing PCF85063AT. 

    [<img src="./images/LOG1.png" width="500"/>](LOG1.png)

- Select the baseboard, then press set and connect button at the top. 

    [<img src="./images/LOG2.png" width="500"/>](LOG2.png)

### 4.2  Execution Steps: PCF85063AT

### After connecting, move to "Mode configuration" Tab. 

[<img src="./images/LOG3.png" width="600"/>](LOG3.png)

- On clicking "START RTC", RTC will start running.  

    [<img src="./images/LOG4.png" width="600"/>](rtc_start.png)

- In same way, we can stop and reset the RTC with respective button clicks. 

### Then, move to "Device Configuration" Tab for testing all the device features. 

- On landing to that tab, you can see the first flashcard of "SET RTC". You can set rtc accordingly by choosing different values and then click "GO". 

    [<img src="./images/LOG5.png" width="600"/>](log2.PNG)

- User can cnfigure Alarm by clicking "SET ALARM" button and then Red LED will glow up on hitting that. 

    [<img src="./images/LOG14.png" width="600"/>](log3.PNG)

- User can see HMI LED glowup on clicking "GO" right after 30 sec of click. 

    [<img src="./images/LOG6.jpg" width="600"/>](LOG6.jpg)

- User can clear the LED by clicking "CLEAR" 

- In same way, MI LED glowup can also be seen by clicking "GO" right after 1 minute of click. 

    [<img src="./images/LOG7.png" width="600"/>](log3.PNG)

NOTE: On enabling both HMI and MI together, then user will see HMI LED Glowups only as IC will priortise 30 sec over 1 minute. 

- On clicking "SET CI",  User can select either Normal mode or Course mode(enter #2) as per reqd.
- Here, we have choosen Course mode in which we have to wait maximum upto 4 minutes to get interrupts. And for Normal mode, we have to wait maximum upto 2 hours to get interrupts. 

- User needs to mention the offset value as per the range mentioned. Then same amount of INT value will show up in front of "CI" tag. 

    [<img src="./images/LOG8.png" width="600"/>](LOG8.PNG)

- On clicking "SET TI", User can set Timer configurations and In this Timer INT mode, INT line follows timer flag condition to generate Interrupts.

NOTE: The timer has four selectable source clocks allowing for countdown periods in the range from 244 μs to 4 hours 15 min.

- Select Clock frequency and Enter offset value in range, then Click "GO". You will see INT will start occurring individually. 

    [<img src="./images/LOG9.jpg" width="600"/>](LOG9.jpg)

- INT will increment on every "CLEAR FLAG" Click. 

    [<img src="./images/LOG10.png" width="600"/>](LOG10.PNG)

- INT will be disabled and become 0 on clicking "DISABLE". 

    [<img src="./images/LOG11.png" width="600"/>](LOG11.PNG)
 
- On clicking, "SET TP", Timer pulse will occur and INT line will generate indefinite amount of interrupts till it is not disabled.

    [<img src="./images/LOG12.png" width="600"/>](LOG12.PNG)

- It can be disabled on clicking "DISABLE". 

    [<img src="./images/LOG13.png" width="600"/>](LOG13.PNG)

NOTE: It is recommended to test alarm, HMI, MI, TP, TI and CI features individually without overlapping each other as they all shared same INT line, so it can show discrepency in some cases. 

### 4.3  Execution Steps: PCF85063TP 

- Execution steps are same as above PCF85063AT, Please refer to 4.2 step onwards for testing features and To make hardware connection, refer to Step 2.1, point 2.  

- On opening the GUI, User need to select "PCF85063TP" from sensor dropdown menu, then set and connect it. 

    [<img src="./images/LOG15.png" width="600"/>](LOG15.PNG)

- User can test features by moving to "MODE CONFIGURATION" Tab and "DEVICE CONFIGURATION" Tab like above. 

### 4.4  Execution Steps: PCF85263ATL 

- To make hardware connection, refer to Step 2.1, point 1.  

- On opening the GUI, User need to select either "PCF85263atl (RTC mode)" or "PCF85263ATL (SW mode)" as per requirments from sensor dropdown menu, then set and connect it. 

    [<img src="./images/LOG16.png" width="600"/>](LOG16.PNG)

- Here, we are providing an already released GUI ReadMe link for PCF85263ATL for both modes, which can be used to test the features. 

    [PCF85263ATL_Readme](./example_GUI\Firmware\PCF85263ATL\Pcf85263atl_readMe.md)


## 5. Support<a name="step6"></a>

#### Project Metadata
<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXA153-blue)](https://github.com/search?q=org%3Anxp-appcodehub+FRDM-MCXA153+in%3Areadme&type=Repositories) [![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)](https://github.com/search?q=org%3Anxp-appcodehub+FRDM-MCXN947+in%3Areadme&type=Repositories)

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-REAL%20TIME%20CLOCK-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=rtc)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I2C-yellow)](https://github.com/search?q=org%3Anxp-appcodehub+spi+in%3Areadme&type=Repositories)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://github.com/search?q=org%3Anxp-appcodehub+mcux+in%3Areadme&type=Repositories)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected funcionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/@NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/Twitter-Follow%20us%20on%20Twitter-white.svg)](https://twitter.com/NXP)

## 6. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | February 4<sup>rd</sup> 2026 |

