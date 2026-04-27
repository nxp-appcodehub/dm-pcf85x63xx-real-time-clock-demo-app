/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file PCF85263ATL_drv.h
 * @brief The PCF85263ATL_drv.h file describes the PCF85263ATL (Chiron S&C) driver interface and structures.
 */

#ifndef PCF85263ATL_H

#define PCF85263ATL_H

/* Standard C Includes */
#include "pcf85263atl.h"
#include "stdint.h"
#include "pcf85263atl_rtcm_i2c_drv.h"

/* ISSDK Includes */
#include "register_io_i2c.h"


/*! @brief This structure defines the Time Data in 100th Seconds to hours*/
typedef struct
{
	uint8_t  second_100th;
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hoursxxxx00;
	uint8_t  hoursxx00xx;
	uint8_t  hours00xxxx;
} pcf85263atl_CounterTimedata_t;

/*! @brief This structure defines the Timestamp related data.*/
typedef struct
{
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hoursxxxx00;
	uint8_t  hoursxx00xx;
	uint8_t  hours00xxxx;
} pcf85263atl_SWtimestamp_t;

/*! @brief This structure defines the Alarm Data in Seconds, Minutes, Hours, houra, hours.*/
typedef struct
{
	uint8_t  second;
	uint8_t  minutes;
	uint8_t  hoursxxxx00;
	uint8_t  hoursxx00xx;
	uint8_t  hours00xxxx;
} pcf85263atl_SWalarm1data_t;

/*! @brief This structure defines the Alarm Data in Minutes, Hours, hours.*/
typedef struct
{
	uint8_t  minutes;
	uint8_t  hoursxxxx00;
	uint8_t  hoursxx00xx;
} pcf85263atl_SWalarm2data_t;

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*! @def    PCF85263ATL_TIME_SIZE_BYTE
 *  @brief  The size of time. */
#define PCF85263ATL_SWTIME_SIZE_BYTE    (6)

/*! @def    PCF85263ATL_TS_SIZE_BYTE
 *  @brief  The size of timestam time. */
#define PCF85263ATL_SWTS_SIZE_BYTE    (5)
/*******************************************************************************
 * APIs
 ******************************************************************************/
/*! @brief       Time of the SW for the PCF85263AT RTC.
 *  @details     get time of SW of the RTC.
*/
int32_t PCF85263ATL_SwGetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_CounterTimedata_t *time );

/*! @brief       start the stopwatch for the PCF85263AT RTC.
 *  @details     enable SW mode of the SW of the RTC.
*/
int32_t PCF85263ATL_SWmodeEn(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle);

/*! @brief       Time of the SW for the PCF85263AT RTC.
 *  @details     set time of SW of the RTC.
*/
int32_t PCF85263ATL_SwSetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_CounterTimedata_t *time);

/*! @brief       Timestamp1 of stopwatch for the PCF85263AT RTC.
 *  @details     enable timestamp1 of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwTimeStamp1_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts1OnOff ts);

/*! @brief       Timestamp2 of stopwatch for the PCF85263AT RTC.
 *  @details     enable timestamp2 of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwTimeStamp2_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts2OnOff ts);

/*! @brief       Timestamp3 of stopwatch for the PCF85263AT RTC.
 *  @details     enable timestamp3 of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwTimeStamp3_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts3OnOff ts);

/*! @brief       Timestamp of stopwatch for the PCF85263AT RTC.
 *  @details     Disable timestamp of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwTimeStamp_Off(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum);

/*! @brief       Timestamp of stopwatch for the PCF85263AT RTC.
 *  @details     Get timestamp of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwGetTs(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum, pcf85263atl_SWtimestamp_t *timestamp);

/*! @brief       ALarm1 time of stopwatch for the PCF85263AT RTC.
 *  @details     Get alarm1 time of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwGetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_SWalarm1data_t *alarmtime);

/*! @brief       ALarm1 time of stopwatch for the PCF85263AT RTC.
 *  @details     Set alarm1 time of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwSetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_SWalarm1data_t *alarmtime);

/*! @brief       ALarm2 time of stopwatch for the PCF85263AT RTC.
 *  @details     Get alarm2 time of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwGetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_SWalarm2data_t *alarmtime);

/*! @brief       ALarm2 time of stopwatch for the PCF85263AT RTC.
 *  @details     set alarm2 time of SW mode of the RTC.
*/
int32_t PCF85263ATL_SwSetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_SWalarm2data_t *alarmtime);

#endif // PCF85263ATL_H
