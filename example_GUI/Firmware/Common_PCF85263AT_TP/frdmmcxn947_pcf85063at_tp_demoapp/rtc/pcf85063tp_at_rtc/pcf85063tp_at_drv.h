/*
 * Copyright 2024, 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * PCF85063TP_AT_drv.h
 */

#ifndef PCF85063TP_AT_DRV_H_
#define PCF85063TP_AT_DRV_H_

//#define unit8_t tcf

#include "pcf85063tp_at.h"
#include "pcf85063at.h"
#include "sensor_io_i2c.h"
#include "register_io_i2c.h"


/*--------------------------------
 ** Enum: IntMask
 ** @brief: To mask interrupts
 ** ------------------------------*/
typedef enum INTMASK
{
	INT_UNMASK = 0x00,
	INT_MASK = 0x01,
}IntMask;

/*--------------------------------
 ** Enum: CAPSEL
 ** @brief: Capacitor selection frequency
 ** ------------------------------*/
typedef enum CAPSEL
{
	capSel7pf = 0x00, /*7 pF frequency of capacitor is selected*/
	capSel12pf = 0x01, /*12.5 pF frequency of capacitor is selected*/
}CAPSEL;

/*--------------------------------
 ** Enum: EXTTEST
 ** @brief: External text clock frequency
 ** ------------------------------*/
typedef enum EXTTEST
{
	normalMode = 0x00, /*normal mode is selected*/
	extTestMode = 0x01, /*external clock test mode is selected*/
}EXTTEST;

/*--------------------------------
 ** Enum: OFFSET_MODE
 ** @brief: to choose when will correction of clock is done
 ** ------------------------------*/
typedef enum OFFSET_MODE
{
	normal_mode = 0x00, /*offset is made once in 2 hours*/
	course_mode = 0x01, /*offset is made once in 4 minutes*/
}OFFSET_MODE;

/*--------------------------------
 ** Enum: IntStatus
 ** @brief: store Interrupt status
 ** ------------------------------*/
typedef enum INTSTATUS
{
	intEnable = 0x01,      /* Interrupt Enable */
	intDisable = 0x00,     /* Interrupt Disable */
	intClear = 0x00,       /* Clear the Interrupt */
}IntStatus;

/*--------------------------------
 ** Enum: IntState
 ** @brief: store Interrupt state
 ** ------------------------------*/
typedef enum INTSTATE
{
	nointOccurred = 0x00,    /* No Interrupt Occurred */
	intOccurred = 0x01,      /* Interrupt Occurred */
}IntState;


/*--------------------------------
 ** Enum: Mode12h_24h
 ** @brief: store 12h/24h mode
 ** ------------------------------*/
typedef enum MODE12H_24H
{
	mode24H = 0x00,         /* 24 Hour Mode Set*/
	mode12H = 0x01,         /* 12 Hour Mode Set */
}Mode12h_24h;


/*--------------------------------
 ** Enum: RtcOnOff
 ** @brief RTC on/off
 ** ------------------------------*/
typedef enum RTCONOFF
{
	rtcStart = 0x00,        /* Start Real Time Clock */
	rtcStop = 0x01,         /* Stop Real Time Clock */
}RtcOnOff;

/*--------------------------------
 ** Enum: LowBatInt
 ** @brief Low Battery Interrupt
 ** 		  Enable/Disable
 ** ------------------------------*/
typedef enum LOWBATINT
{
	lbIntEnable = 0x01,      /* Low Battery Interrupt Enable */
	lbIntDisable = 0x00,     /* Low Battery Interrupt Disable */
}LowBatInt;


/*--------------------------------
 ** Enum: SwRst
 ** @brief Software Reset
 ** ------------------------------*/
typedef enum SWRST
{
	SR = 0x00,             /* Software Reset */
}SwRst;

/*--------------------------------
 ** Enum: AmPm
 ** @brief Store AM PM mode
 ** ------------------------------*/
typedef enum AMPM
{
	AM = 0x00,             /* AM in 12H Mode */
	PM = 0x01,             /* PM in 12H Mode */
	h24 = 0x02,            /* 24H Mode*/
}AmPm;


/*--------------------------------
 ** Enum: WeekDays
 ** @brief store Weekday
 ** ------------------------------*/
typedef enum WEEKDAYS
{
	Sunday = 0x00,         /* 0 Corresponds to Sunday */
	Monday  = 0x01,        /* 1 Corresponds to Monday */
	Tuesday = 0x02,        /* 2 Corresponds to Tuesday */
	Wednesday = 0x03,      /* 3 Corresponds to Wednesday */
	Thursday  = 0x04,      /* 4 Corresponds to Thursday */
	Friday   = 0x05,       /* 5 Corresponds to Friday */
	Saturday = 0x06,       /* 6 Corresponds to Saturday */
}WeekDays;

/*--------------------------------
 ** Enum: Months
 ** @brief Months
 ** ------------------------------*/
typedef enum MONTHS
{
	January = 0x00,         /* 0 Corresponds to January */
	February = 0x01,        /* 1 Corresponds to February */
	March  = 0x02,          /* 2 Corresponds to March */
	April = 0x03,           /* 3 Corresponds to April */
	May = 0x05,             /* 4 Corresponds to May */
	June = 0x06,            /* 5 Corresponds to June */
	July = 0x07,            /* 6 Corresponds to July */
	August = 0x08,          /* 7 Corresponds to August */
	September = 0x09,       /* 8 Corresponds to September */
	October = 0x0A,         /* 9 Corresponds to October */
	November = 0x0B,        /* 10 Corresponds to November */
	December = 0x0C,        /* 11 Corresponds to December */
}Months;

/*! @brief This structure defines the Time Data in Seconds to Years.*/
typedef struct
{
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hours;
	uint8_t  days;
	uint8_t  weekdays;
	uint8_t  months;
	uint8_t  years;
	AmPm     ampm;
} PCF85063TP_AT_timedata_t;

/*! @def    PCF85063TP_AT_TIME_SIZE_BYTE
 *  @brief  The size of time. */
#define PCF85063TP_AT_TIME_SIZE_BYTE    (7)

/*! @def    PCF85063TP_AT_ALARM_TIME_SIZE_BYTE
 *  @brief  The size of Alarm time. */
#define PCF85063TP_AT_SOFTWARE_RESET    (0x58)

/*! @def    PCF85063TP_AT_12h_Mode
 *  @brief  By default 12h mode Enable. */
#define PCF85063TP_AT_12h_Mode    (0x04)

/*! @def    PCF85063TP_AT_WD_TS_TP
 *  @brief  Generate a pulsed signal on INTB when TF flag is set. */
#define PCF85063TP_AT_WD_TS_TP        (0x20)


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*!
 * @brief This defines the sensor specific information for SPI.
 */
typedef struct
{
	registerDeviceInfo_t deviceInfo;      /*!< SPI device context. */
	ARM_DRIVER_I2C *pCommDrv;        /*!< Pointer to the i2c driver. */
	bool isInitialized;                   /*!< Whether sensor is intialized or not.*/
	uint16_t slaveAddress;           /*!< slave address.*/
}  PCF85063TP_AT_sensorhandle_t;

typedef enum
{
	STATE_IDLE,
	STATE_HEADER,
	STATE_DATA,
	STATE_FOOTER,
}IOStates_t;

/*! @brief This structure defines the input and output message via UART*/

typedef struct parse_vcom_t
{
	uint32_t isize;
	uint32_t osize;
	uint8_t *imsg;
	uint8_t *omsg;
	uint8_t itype;
	uint8_t otype;
}parse_vcom_t;


typedef struct
{
	uint8_t sensor_mode;
	uint8_t latch_mode;
	uint8_t conversion_rate;
	float tLOW;
	float tHIGH;
}config_params_sensor_t;

/*******************************************************************************
 * APIs
 ******************************************************************************/
/*! @brief       Conversion of values.
 *  @details     Convert decimal to bcd for PCF85063AT and PCF85063TP RTC*/
uint8_t DecimaltoBcd(uint8_t val);

/*! @brief       Conversion of values.
 *  @details 	 Convert BCD ti Decimal for PCF85063AT and PCF85063TP RTC.*/
uint8_t BcdToDecimal(uint8_t val);

/*! @brief       Initializes the PCF85063TP_AT RTC.
 *  @details     Initializes the PCF85063TP_AT sensor and its handle.
 *  @param[in]   pSensorHandle  Pointer to sensor handle structure.
 *  @param[in]   pBus  			Pointer to CMSIS API compatible SPI bus object.
 *  @param[in]   index     		Index of the sensor.
 *  @param[in] 	 pSlaveSelect 	Pointer to the slave select pin.
 *  @constraints This should be the first API to be called.
 *				 Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_Initialize() returns the status
 */
int32_t PCF85063TP_Initialize(PCF85063TP_AT_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress);

/*! @brief       Enables the half minute interrupt source for the PCF85063TP_AT RTC.
 *  @details     Enables the specified interrupt source for half minute interrupt generation.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   intsrc  			Source of the interrupt to be enabled.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_HalfMinInt_Enable() returns the status.
 */
int32_t PCF85063TP_AT_HalfMinInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Disables the half minute interrupt source for the PCF85063TP_AT RTC.
 *  @details     Disables the specified interrupt source for half minute interrupt generation.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_HalfMinInt_Disable() returns the status.
 */
int32_t PCF85063TP_AT_HalfMinInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Check the status of minute/half minute interrupt.
 *  @details     Checks whether minute/half minute interrupt is active or not.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[out]  pIntStatus       	Pointer to store the interrupt status.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_Check_TimerFlag() returns the status.
 */
int32_t PCF85063TP_AT_Check_TimerFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle, IntState *pIntStatus);

/*! @brief       Clears the minute/half minute interrupt.
 *  @details     Clears the minute/half minute interrupt status.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_Clear_TimerFlag() returns the status.
 */
int32_t PCF85063TP_AT_Clear_TimerFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Enables the minute interrupt for the PCF85063TP_AT RTC.
 *  @details     Enables the specified interrupt source for minute interrupt generation.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   intsrc  			Source of the interrupt to be enabled.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return     ::PCF85063TP_AT_MinInt_Enable() returns the status.
 */
int32_t PCF85063TP_AT_MinInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Disables the minute  interrupt for the PCF85063TP_AT RTC.
 *  @details     Disables the specified interrupt source for minute interrupt generation.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_MinInt_Disable() returns the status.
 */
int32_t PCF85063TP_AT_MinInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Start the real time clock (RTC)  for the PCF85063TP_AT RTC.
 *  @details     Start the real time clock (RTC) of the RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_Rtc_Start() returns the status.
 */
int32_t PCF85063TP_AT_Rtc_Start(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Stops the real time clock (RTC) for the PCF85063TP_AT RTC.
 *  @details     Stops the real time clock (RTC) of the RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_Rtc_Stop() returns the status.
 */
int32_t PCF85063TP_AT_Rtc_Stop(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Performs a Software Reset for the PCF85063TP_AT RTC.
 *  @details     Resets the RTC using software reset.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   swrst  			Type of software reset to perform.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_SwRst() returns the status.
 */
int32_t PCF85063TP_AT_SwRst(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       get time of PCF85063TP_AT RTC.
 *  @details     Enables the get time  feature for the specified rtc.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   tsnum  			Number of the timestamp to be enabled.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_GetTime() returns the status.
 */
int32_t PCF85063TP_AT_GetTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063TP_AT_timedata_t *time );

/*! @brief       Sets the time from the PCF85063TP_AT RTC.
 *  @details     Sets the current time in the RTC registers.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   time    			Pointer to the time data to be set.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_SetTime() returns the status.
 */
int32_t PCF85063TP_AT_SetTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063TP_AT_timedata_t *time);

/*! @brief       Set 12/24 mode of hours in PCF85063TP_AT RTC.
 *  @details     Set the 12/24 hr mode for the specific RTC in hours mode.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   PCF85063TP_ATtsdata    	Pointer to the list of register read operations for timestamp data.
 *  @param[in]   tsnum    			Number of the timestamp to be read.
 *  @param[out]  timestamp    	    Pointer to store the read timestamp data.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_12h_24h_Mode_Set() returns the status.
 */
int32_t PCF85063TP_AT_12h_24h_Mode_Set(PCF85063TP_AT_sensorhandle_t *pSensorHandle, Mode12h_24h is_mode12h);

/*! @brief       Gets the current time mode from the PCF85063TP_AT RTC.
 *  @details     Retrieves the current time mode (12-hour or 24-hour) from the PCF85063TP_AT RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[out]  pmode_12_24   		Pointer to store the current time mode.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_12h_24h_Mode_Get() returns the status.
 */
int32_t PCF85063TP_AT_12h_24h_Mode_Get(PCF85063TP_AT_sensorhandle_t *pSensorHandle, Mode12h_24h *pmode_12_24);

/*! @brief       Set Ext test mode for PCF85063TP_AT RTC.
 *  @details     Setn external test mode for PCF85063TP_AT RTC to let RTC work on external clock instead of internal oscillator.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_ExtTestMode() returns the status.
 */
int32_t PCF85063TP_AT_ExtTestMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Set Normal test mode for PCF85063TP_AT RTC.
 *  @details     Setn Normal test mode for PCF85063TP_AT RTC to let RTC work on internal oscillator.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_NormalMode() returns the status.
 */
int32_t PCF85063TP_AT_NormalMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Set load capacitor for PCF85063TP_AT RTC.
 *  @details     Set capacitor to 12.5 pf for PCF85063TP_AT RTC to let RTC work on internal oscillator.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_CapSel_12() returns the status.
 */
int32_t PCF85063TP_AT_CapSel_12(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Set load capacitor for PCF85063TP_AT RTC.
 *  @details     Set capacitor to 7 pf for PCF85063TP_AT RTC to let RTC work on internal oscillator.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_CapSel_7() returns the status.
 */
int32_t PCF85063TP_AT_CapSel_7(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Free RAM for PCF85063TP_AT RTC.
 *  @details     Free Ram BTYES for PCF85063TP_AT RTC.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_TestFreeRAMByte() returns the status.
 */
int32_t PCF85063TP_AT_TestFreeRAMByte(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Normal offset mode for PCF85063TP_AT RTC.
 *  @details     Normal offset mode for correction of PCF85063TP_AT RTC in 2 hours.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_NormalOffsetMode() returns the status.
 */
int32_t PCF85063TP_AT_NormalOffsetMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Course offset mode for PCF85063TP_AT RTC.
 *  @details     Course offset mode for correction of PCF85063TP_AT RTC in 4 minutes.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_CourseOffsetMode() returns the status.
 */
int32_t PCF85063TP_AT_CourseOffsetMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Enable correction int for PCF85063TP_AT RTC.
 *  @details     Enable CI of PCF85063TP_AT RTC for correction of time value without changing internal oscillator.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_CI_Enable() returns the status.
 */
int32_t PCF85063TP_AT_CI_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Disable correction int for PCF85063TP_AT RTC.
 *  @details     Disable CI of PCF85063TP_AT RTC for correction of time value without changing internal oscillator.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_CI_Disable() returns the status.
 */
int32_t PCF85063TP_AT_CI_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle);

/*! @brief       Set offset value for PCF85063TP_AT RTC.
 *  @details     Set offset value for correction(stretch/shrink) of RTC clock pulse.
 *  @param[in]   pSensorHandle  	Pointer to sensor handle structure.
 *  @param[in]   offset  			Set offset value
 *  @constraints This can be called any number of times only after PCF85063TP_AT_Initialize().
 *				 Application has to ensure that previous instances of these APIs have exited before invocation
 *  @reentrant   No
 *  @return      ::PCF85063TP_AT_SetOffset() returns the status.
 */
int32_t PCF85063TP_AT_SetOffset(PCF85063TP_AT_sensorhandle_t *pSensorHandle, int8_t offset);

#endif /* PCF85063TP_AT_DRV_H_ */
