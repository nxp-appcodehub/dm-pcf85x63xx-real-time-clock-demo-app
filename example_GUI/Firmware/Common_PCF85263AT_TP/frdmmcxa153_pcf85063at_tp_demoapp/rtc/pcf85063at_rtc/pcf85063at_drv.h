/*
 * Copyright 2024, 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * pcf85063at_drv.h
 */

#ifndef PCF85063AT_DRV_H_
#define PCF85063AT_DRV_H_

//#define unit8_t tcf

#include "pcf85063at.h"
#include "pcf85063tp_at_drv.h"
#include "sensor_io_i2c.h"
#include "register_io_i2c.h"


/*--------------------------------
 ** Enum: ALARMTYPE
 ** @brief: store different alarm type
 ** ------------------------------*/
typedef enum ALARMTYPE
{
	A_Seconds = 0x01,
	A_Minute = 0x02,
	A_Hour = 0x03,
	A_Day = 0x04,
	A_Weekday = 0x05,
}AlarmType;


/*--------------------------------
 ** Enum: TIMER_INT_MODE
 ** @brief: To decide Interrupt dependency
 ** ------------------------------*/
typedef enum TIMER_INT_MODE
{
	timer_flag = 0x00, /*interrupt follows timer flag*/
	pulse = 0x01, /*interrupt will generate pulse*/
}TIMER_INT_MODE;


/*--------------------------------
 ** Enum: TCF
 ** @brief: To choose timer clock frequency
 ** ------------------------------*/
typedef enum TCF
{
	timer1 = 0x00, /*4.096 kHz timer source clock*/
	timer2 = 0x01, /*64 Hz timer source clock*/
	timer3 = 0x02, /*1 Hz timer source clock*/
	timer4 = 0x03, /*1⁄60 Hz timer source clock*/
}TCF;

/*--------------------------------
 ** Enum: TI_TP_State
 ** @brief: store Timer interrupt mode state
 ** ------------------------------*/
typedef enum TI_TP_State
{
	followTimerFlag = 0x00,    /* Interrupt follows timer flag */
	generatePulse = 0x01,      /* Interrupt generates pulse */
}TI_TP_State;


/*! @brief This structure defines the Alarm Data in Seconds, Minutes, Hours, Days, Weekdays.*/
typedef struct
{
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hours;
	uint8_t  days;
	uint8_t  weekdays;
	AmPm     ampm;
} PCF85063AT_alarmdata_t;


/*! @def    PCF85063AT_ALARM_TIME_SIZE_BYTE
 *  @brief  The size of Alarm time. */
#define PCF85063AT_ALARM_TIME_SIZE_BYTE    (5)

/*! @def    PCF85063AT_12h_Mode
 *  @brief  By default 12h mode Enable. */
#define PCF85063AT_12h_Mode    (0x04)

/*! @def    PCF85063AT_WD_TS_TP
 *  @brief  Generate a pulsed signal on INTB when TF flag is set. */
#define PCF85063AT_WD_TS_TP        (0x20)



/*******************************************************************************
 * APIs
 ******************************************************************************/

/*! -----------------------------------------------------------------------
 *  @brief       Initialize PCF85063TP_AT Interrupt INTB Source and Enable IRQ
 *  @details     This function initializes PCF85063TP_AT interrupt pin
 *  @return      void  There is no return value.
 *  -----------------------------------------------------------------------*/
void PCF85063AT_Init_INTB(void);

/*! @brief       Initializes the PCF85063AT RTC.
 *  @details     Initializes the PCF85063AT sensor and its handle.
 *  @param[in]   pSensorHandle  Pointer to sensor handle structure.
 *  @param[in]   pBus  			Pointer to CMSIS API compatible SPI bus object.
 *  @param[in]   index     		Index of the sensor.
 *  @param[in] 	 pSlaveSelect 	Pointer to the slave select pin.
 *  @constraints This should be the first API to be called.
 *				 Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reentrant   No
 *  @return      ::PCF85063AT_Initialize() returns the status
 */
int32_t PCF85063AT_Initialize(PCF85063TP_AT_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress);

/*! @brief       Clears Alarm flag for the PCF85063AT RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[out]  is_s100h   		100th Second Mode: Enable or Disable.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_Clear_AlarmIntFlag() returns the status.
 */
int32_t PCF85063AT_Clear_AlarmIntFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Checks Alarm Interrupts for PCF85063AT RTC.
 *  @details     Checks Alarm Interrupts for PCF85063AT RTC on INTA/INTB pin .
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   pAlarmState			Interrupt state checks whether interrupt occurred or not.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_Check_AlarmIntFlag() returns the status.
 */
int32_t PCF85063AT_Check_AlarmIntFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle, IntState *pAlarmState);

/*! @brief       Enables Alarm Interrupts for PCF85063AT RTC.
 *  @details     Enables Alarm Interrupts functionality for PCF85063AT RTC .
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   alarmtype          Alarm Type (Second,Minute,Hour,Day,Weekday).
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_AlarmInt_Enable() returns the status.
 */
int32_t PCF85063AT_AlarmInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Disables Alarm Interrupts for PCF85063AT RTC.
 *  @details     Disables Alarm Interrupts functionality for PCF85063AT RTC .
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_AlarmInt_Disable() returns the status.
 */
int32_t PCF85063AT_AlarmInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Get Alarm Time for PCF85063AT RTC.
 *  @details     Get Alarm functionality for PCF85063AT RTC .
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   alarmtime          Time to be set for alarm functionality
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_GetAlarmTime() returns the status.
 */
int32_t PCF85063AT_GetAlarmTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063AT_alarmdata_t *alarmtime);

/*! @brief       Set Alarm Time for PCF85063AT RTC.
 *  @details     Set Alarm functionality for PCF85063AT RTC .
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   PCF85063ATalarmdata   Alarm Data
 *  @param[in]   alarmtime          Time to be set for alarm functionality
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_SetAlarmTime() returns the status.
 */
int32_t PCF85063AT_SetAlarmTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063AT_alarmdata_t *alarmtime);

/*! @brief       Enable Timer INT for PCF85063AT RTC.
 *  @details     Enable Timer int for PCF85063AT RTC on INT B line.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_TimerInt_Enable() returns the status.
 */
int32_t PCF85063AT_TimerInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Disable Timer INT for PCF85063AT RTC.
 *  @details     Disable Timer int for PCF85063AT RTC on INT B line.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_TimerInt_Disable() returns the status.
 */
int32_t PCF85063AT_TimerInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Enable Timer pulse mode for PCF85063AT RTC.
 *  @details     Enbale Timer int for PCF85063AT RTC on INT B line for pulse mode
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_TimerInt_Disable() returns the status.
 */
int32_t PCF85063AT_TPmode_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Enable Timer INT for PCF85063AT RTC.
 *  @details     Enable Timer int for PCF85063AT RTC on INT B line for int mode
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_TImode_Enable() returns the status.
 */
int32_t PCF85063AT_TImode_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Free RAM for PCF85063AT RTC.
 *  @details     Free Ram BTYES for PCF85063AT RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_TestFreeRAMByte() returns the status.
 */
int32_t PCF85063AT_TestFreeRAMByte(PCF85063TP_AT_sensorhandle_t *pSensorHandle);


/*! @brief       Enable timer for PCF85063AT RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_Timer_Enable() returns the status.
 */
int32_t PCF85063AT_Timer_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Disable timer for PCF85063AT RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_Timer_Disable() returns the status.
 */
int32_t PCF85063AT_Timer_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Set timer clock frequency for PCF85063AT RTC.
 *  @details     Select one out of 4 frequencies.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   tcf  				Select frequency
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_SetTimerClockFreq() returns the status.
 */
int32_t PCF85063AT_SetTimerClockFreq(PCF85063TP_AT_sensorhandle_t *pSensorHandle, int32_t tcf);

/*! @brief       Set counter value for PCF85063AT RTC.
 *  @details     Set timer counter value for calculating timer duration between 1-255.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   CT_value  			Set offset value
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_CountdownTimerValue() returns the status.
 */
int32_t PCF85063AT_CountdownTimerValue(PCF85063TP_AT_sensorhandle_t *pSensorHandle, int32_t CT_value);

/*! @brief       Check tp and ti mode for PCF85063AT RTC.
 *  @details     Check which timer mode is selected INT/pulse mode
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   offset  			Set offset value
 *  @constraints This can be called any number of times only after PCF85063AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063AT_SetOffset() returns the status.
 */
int32_t PCF85063AT_Check_TI_TP_Mode(PCF85063TP_AT_sensorhandle_t *pSensorHandle, TI_TP_State *pTI_TPState);

#endif /* PCF85063AT_DRV_H_ */
