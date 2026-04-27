/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file PCF85263ATL_drv.c
 * @brief The PCF85263ATL_drv.c file implements the PCF85263ATL sensor driver interfaces.
 */


#ifndef PCF85263ATL_COMMON_DRV_H_

#define PCF85263ATL_COMMON_DRV_H_

/* Standard C Includes */
#include "pcf85263atl.h"
#include "stdint.h"

/* ISSDK Includes */
#include "register_io_i2c.h"

/*macros*/

#define SOFTWARE_RESET 0x2C
#define INTA_OP 2
#define MASKING 0xFF
#define ENABLE_ALARM1 0x1F
#define ENABLE_ALARM2 0xE0
typedef struct{
	/*
		 * Date/Time registers
		 */
		uint8_t RTCM_100THS;//dec- 0
		uint8_t RTCM_SECS;
		uint8_t RTCM_MINUTES;
		uint8_t RTCM_HOURS;
		uint8_t RTCM_DAYS;
		uint8_t RTCM_WEEKDAYS;
		uint8_t RTCM_MONTHS;
		uint8_t RTCM_YEARS;

		/*
		* Alarm registers
		*/
		uint8_t RTCM_SECOND_ALM1;
		uint8_t RTCM_MINUTE_ALM1;
		uint8_t RTCM_HOUR_ALM1;
		uint8_t RTCM_DAY_ALM1;
		uint8_t RTCM_MONTH_ALM1;
		uint8_t RTCM_MINUTE_ALM2;
		uint8_t RTCM_HOUR_ALM2;
		uint8_t RTCM_WEEKDAY_ALM2;
		uint8_t RTCM_ALARM_EN;

		 /*
		 * Time stamp registers
		 */
		uint8_t RTCM_TIMESTAMP1; //dec - 17
		uint8_t RTCM_TIMESTAMP2;
		uint8_t RTCM_TIMESTAMP3;

}RtcRegBuff;

typedef struct{

	uint8_t TS_MODE; //dec =35
	uint8_t CTRL_OFFSET;
	uint8_t CTRL_OSCILLATOR;
	uint8_t CTRL_BATTERY;
	uint8_t CTRL_PIN_IO;
	uint8_t CTRL_FUNCTION;
	uint8_t CTRL_INTA_EN;
	uint8_t CTRL_INTB_EN;
	uint8_t CTRL_FLAGS;
	uint8_t CTRL_RAMBYTE;
	uint8_t CTRL_WDOG;
	uint8_t CTRL_STOP_EN;
	uint8_t CTRL_RESETS;  //dec = 47

}CommonRegSet;

/*--------------------------------
 ** Enum: EN/DIS
 ** @brief general enable/disable
 ** ------------------------------*/
typedef enum EN_DIS
{
	dis = 0x00,
	en = 0x01,

}enDis;

/*--------------------------------
 ** Enum: TSM
 ** @brief TSM set
 ** ------------------------------*/
typedef enum SET_TSM
{
	Disabled= 0x00,
	INTBop = 0x01,
	clkOp = 0x02,
	Ip = 0x03,

}SetTSM;

/*--------------------------------
 ** Enum: PI
 ** @brief PI set
 ** ------------------------------*/
typedef enum SET_PI
{
	NoPI= 0x00,
	SecPI = 0x01,
	MinPI = 0x02,
	HrPI = 0x03,

}SetPI;

/*--------------------------------
 ** Enum: LC
 ** @brief Load capacitance
 ** ------------------------------*/
typedef enum SET_CL
{
	pf_7= 0x00,
	pf_6 = 0x01,
	pf_12_5 = 0x02,

}SetCL;

/*--------------------------------
 ** Enum: WDM
 ** @brief Watchdog Mode
 ** ------------------------------*/
typedef enum SET_WDM
{
	Single_shot= 0x00,
	Repeat_mode = 0x01,

}SetWDM;

/*--------------------------------
 ** Enum: WDS
 ** @brief Watchdog Stepsize
 ** ------------------------------*/
typedef enum SET_WDS
{
	hz_0_25= 0x00,
	hz_1 = 0x01,
	hz_4 = 0x02,
	hz_16 = 0x03,

}SetWDS;

/*--------------------------------
 ** Enum: PI
 ** @brief PI enable/disable
 ** ------------------------------*/
typedef enum PI_EN_DIS
{
	PIDis = 0x00,
	PIEn = 0x01,

}PiEnDis;

/*--------------------------------
 ** Enum: BSO
 ** @brief BSO enable/disable
 ** ------------------------------*/
typedef enum BSO_EN_DIS
{
	BsoDis = 0x00,
	BsoEn = 0x01,

}BsoEnDis;

/*--------------------------------
 ** Enum: alarm
 ** @brief alarm enable/disable
 ** ------------------------------*/
typedef enum ALARM_EN_DIS
{
	AlarmDis = 0x00,
	AlarmEn = 0x01,

}AlarmEnDis;

/*--------------------------------
 ** Enum: Ts number
 ** @brief TimeStamp number
 ** ------------------------------*/
typedef enum TS_NUM
{
	Ts1 = 0x01,
	Ts2 = 0x02,
	Ts3 = 0x03,
}TsNum;

/*--------------------------------
 ** Enum: Ts1OnOff
 ** @brief TimeStamp1 on/off
 ** ------------------------------*/
typedef enum TS1_ONOFF
{
	Ts1_Off = 0x00,         /* TimeStamp Off */
	Ts1_FE = 0x01,
	Ts1_LE = 0x02,
}Ts1OnOff;

/*--------------------------------
 ** Enum: Ts2OnOff
 ** @brief TimeStamp2 on/off
 ** ------------------------------*/
typedef enum TS2_ONOFF
{
	Ts2_Off = 0x00,         /* TimeStamp Off */
	Ts2_FB = 0x01,
	Ts2_LB = 0x02,
	Ts2_LV = 0x03,
	Ts2_FE = 0x04,
	Ts2_LE = 0x05,
}Ts2OnOff;

/*--------------------------------
 ** Enum: Ts3OnOff
 ** @brief TimeStamp3 on/off
 ** ------------------------------*/
typedef enum TS3_ONOFF
{
	Ts3_Off = 0x00,         /* TimeStamp Off */
	Ts3_FB = 0x01,
	Ts3_LB = 0x02,
	Ts3_LV = 0x03,
}Ts3OnOff;

/*******************************************************************************
 * API
 ******************************************************************************/
/*! @brief       conversion  for the PCF85263AT RTC.
 *  @details     conversion of BCD values to decimal.
*/
uint8_t BcdToDecimal(uint8_t val);

/*! @brief       conversion  for the PCF85263AT RTC.
 *  @details     conversion of decimal values to BCD
*/
uint8_t DecimaltoBcd(uint8_t val);

/*! @brief       Initialisation of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     initialsation of INT A line.
*/
void PCF85263ATL_Init_INTA(void);

/*! @brief       Initialisation of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     initialsation of INT B line.
 */
void PCF85263ATL_Init_INTB(void);

/*! @brief       Block read of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     bulk read of rtc
*/
int32_t Sensor_I2C_Read(ARM_DRIVER_I2C *pCommDrv,registerDeviceInfo_t *devInfo,uint16_t slaveAddress,const registerreadlist_t *pReadList,uint8_t *pOutBuffer);

/*! @brief       Initialise the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Initialise the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_Initialize(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress);

/*! @brief       Start the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Start the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TimerStart(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Stop the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Stop the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TimerStop(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Block Read the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Bulk read the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ReadData(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, const registerreadlist_t *pReadList, uint8_t *pBuffer);

/*! @brief       Timestamp1 INT flag of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     check TS1 INT FLAG the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckTS1IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pTsState);

/*! @brief       Timestamp2 INT flag of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     check TS2 INT FLAG the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckTS2IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pTsState);

/*! @brief       Timestamp3 INT flag of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     check TS3 INT FLAG the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckTS3IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pTsState);

/*! @brief       Timestamp1 INT of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Clear TS1 INT the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ClearTS1Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Timestamp2 INT of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Clear TS2 INT the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ClearTS2Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Timestamp3 INT of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Clear TS3 INT the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ClearTS3Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Timestamp1 INT of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Enable TS1 INT the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TSInt_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Timestamp1 INT of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Disable TS1 INT the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TSInt_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       TS Pin Input mode of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Enable TSIM of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TSIM(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       TS Pin IO mode of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Set TSPM of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_InputTSPM(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm1 INT Flag the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Check alarm1 int flag the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckAlarm1IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pAlarmState);

/*! @brief       Alarm2 INT Flag the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Check alarm2 int flag the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckAlarm2IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pAlarmState);

/*! @brief       Alarm1 INT Flag the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     clear alarm1 int flag the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ClearAlarm1Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm2 INT Flag the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     clear alarm2 int flag the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ClearAlarm2Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm1 INT of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Enable alarm1 int of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_A1Int_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm2 INT of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Enable alarm2 int of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_A2Int_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm1 int the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable alarm1 int of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_EnableAlarm1(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm2 int the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable alarm2 int of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_EnableAlarm2(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm1 int the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     disable alarm1 int of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_DisableAlarm1(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Alarm2 int the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     disable alarm2 int of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_DisableAlarm2(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Periodic INT of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Enable PI of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_PIint_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Periodic INT of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Disable PI of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_PIint_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       PI real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Set PI of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetPI(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetPI PI);

/*! @brief       PI flag of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     check peridic int flag of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckPIIntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *piState);

/*! @brief       battery switch over of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Start the BSO real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_BSO_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       battery switch over of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     stop the BSO real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_BSO_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       battery switch over int flag of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     check the BSO flag real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_CheckBSOIntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *bsoState );

/*! @brief       battery switch over int flag of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     clear the BSO flag real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_ClearBsoInt(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       battery switch over int of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable the BSO int of real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_BSOint_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       battery switch over int of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     disable the BSO int real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_BSOint_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       load capacitance of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set capaciance of real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetCap(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetCL cl);

/*! @brief       watchdog step size of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set watchdog step size of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetWDstepSize(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetWDS wds);

/*! @brief       watchdog load counter of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set watchdog counter of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetWDcounter(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, int wdr);

/*! @brief       watchdog load counter of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     get watchdog counter of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_GetWDcounter(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, int32_t *counterV);

/*! @brief       watchdog mode of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set watchdog mode of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetWDmode(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetWDM wdm);

/*! @brief       Reset the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Reset the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_Reset(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       all register read of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     read all register of real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_AllRegRead(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, const registerreadlist_t *RegList, RtcRegBuff *buffer);

/*! @brief       Read register of real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Read common register for real time clock.
*/
int32_t PCF85263ATL_AllCommonRegRead(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, CommonRegSet *buffer);

#endif /* PCF85263ATL_COMMON_DRV_H_ */
