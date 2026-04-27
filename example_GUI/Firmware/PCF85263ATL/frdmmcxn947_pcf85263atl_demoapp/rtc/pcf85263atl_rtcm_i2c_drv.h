/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file PCF85263ATL_drv.h
 * @brief The PCF85263ATL_drv.h file describes the PCF85263ATL (Chiron S&C) driver interface and structures.
 */

#ifndef PCF85263ATL_UK_H_

#define PCF85263ATL_UK_H_

/* Standard C Includes */
#include "pcf85263atl.h"
#include "stdint.h"
#include "pcf85263atl_common_drv.h"

/* ISSDK Includes */
#include "register_io_i2c.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define PRESCALAR_RESET 0xA4
#define PCF85263ATL_AM_PM_MASK  (1 << PCF85263ATL_AM_PM_SHIFT)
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
 ** Enum: AmPm
 ** @brief Store AM PM mode
 ** ------------------------------*/
typedef enum AMPM
{
	AM = 0x00,             /* AM in 12H Mode */
	PM = 0x01,             /* PM in 12H Mode */
	h24 = 0x02,            /* 24H Mode*/
}AmPm;

/*! @brief This structure defines the Time Data in 100th Seconds to Years.*/
typedef struct
{

	uint8_t  second_100th;
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hours;
	uint8_t  days;
	uint8_t  weekdays;
	uint8_t  months;
	uint8_t  years;
	AmPm     ampm;
} pcf85263atl_timedata_t;

/*! @brief This structure defines the Timestamp related data.*/
typedef struct
{
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hours;
	uint8_t  days;
	uint8_t  months;
	uint8_t  years;
	AmPm     ampm;
} pcf85263atl_timestamp_t;

/*! @brief This structure defines the Alarm Data in Seconds, Minutes, Hours, Days, months.*/
typedef struct
{
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hours;
	uint8_t  days;
	uint8_t  months;
	AmPm     ampm;
} pcf85263atl_alarm1data_t;

/*! @brief This structure defines the Alarm Data in Minutes, Hours, Weekdays.*/
typedef struct
{
	uint8_t  minutes;
	uint8_t  hours;
	uint8_t  weekdays;
	AmPm     ampm;
} pcf85263atl_alarm2data_t;

/*! @def    PCF85263ATL_TIME_SIZE_BYTE
 *  @brief  The size of time. */
#define PCF85263ATL_TIME_SIZE_BYTE    (8)

/*! @def    PCF85263ATL_TS_SIZE_BYTE
 *  @brief  The size of timestam time. */
#define PCF85263ATL_TS_SIZE_BYTE    (6)

/*******************************************************************************
 * APIs
 ******************************************************************************/
/*! @brief       start the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable rtc mode of the real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_RTCmodeEn(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       12-24hr mode of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Set 12-24hr mode of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_12h_24h_Mode_Set(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Mode12h_24h is_mode12h);

/*! @brief       12-24hr mode of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Get 12-24hr mode of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_12h_24h_Mode_Get(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Mode12h_24h *pmode_12_24);

/*! @brief       Time of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     get time of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_GetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_timedata_t *time );

/*! @brief       Time of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set time mode of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_timedata_t *time);

/*! @brief       Timestamp1 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable timestamp1 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TimeStamp1_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts1OnOff ts);

/*! @brief       Timestamp2 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable timestamp2 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TimeStamp2_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts2OnOff ts);

/*! @brief       Timestamp3 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     enable timestamp3 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TimeStamp3_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts3OnOff ts);

/*! @brief       Timestamp of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     disable timestamp of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_TimeStamp_Off(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum);

/*! @brief       Timestamp of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Get/read timestamp of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_GetTs(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum, pcf85263atl_timestamp_t *timestamp);

/*! @brief       Alarm1 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Get/read alarm1 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_GetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm1data_t *alarmtime);

/*! @brief       Alarm1 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set alarm1 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm1data_t *alarmtime);

/*! @brief       Alarm2 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     Get/read alarm2 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_GetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm2data_t *alarmtime);

/*! @brief       Alarm2 of the real time clock (RTC)  for the PCF85263AT RTC.
 *  @details     set alarm2 of  real time clock (RTC) of the RTC.
*/
int32_t PCF85263ATL_SetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm2data_t *alarmtime);

#endif // PCF85263ATL_UK_H_
