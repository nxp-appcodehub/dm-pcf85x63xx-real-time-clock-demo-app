/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file PCF85263ATL_drv.c
 * @brief The PCF85263ATL_drv.c file implements the PCF85263ATL sensor driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "issdk_hal.h"
#include "systick_utils.h"
#include "fsl_debug_console_cmsis.h"
#include "stdio.h"
#include "pcf85263atl_common_drv.h"
#include "pcf85263atl_swm_i2c_drv.h"

bool repeatedStart = 0;

int32_t PCF85263ATL_SWmodeEn(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle){

	int32_t status;

	/*! Validate for the correct handle */
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Start RTC source clock */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,CTRL_FUNCTION,
			(uint8_t)(STOPWATCH_mode << PCF85263ATL_RTCM_CTRL_SHIFT ),PCF85263ATL_RTCM_CTRL_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwGetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_CounterTimedata_t *time )
{
	int32_t status;

	/*! Validate for the correct handle and time read variable.*/
	if ((pSensorHandle == NULL) || (time == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get time.*/
	const registerreadlist_t pcf85263atlCounterTimedata[] = {{.readFrom = SW_100THS, .numBytes = PCF85263ATL_SWTIME_SIZE_BYTE}, __END_READ_DATA__};

	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t *) &pcf85263atlCounterTimedata, ( uint8_t *)time);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	time->second_100th = BcdToDecimal(time->second_100th);
	time->second = BcdToDecimal(time->second & PCF85263ATL_SWM_SECONDS_MASK) ;
	time->minutes = BcdToDecimal(time->minutes & PCF85263ATL_SWM_MINUTES_MASK);
	time->hoursxxxx00 = BcdToDecimal(time->hoursxxxx00 & PCF85263ATL_HOURS_XX_XX_00_MASK);
	time->hoursxx00xx = BcdToDecimal(time->hoursxx00xx & PCF85263ATL_HOURS_XX_00_XX_MASK);
	time->hours00xxxx = BcdToDecimal(time->hours00xxxx & PCF85263ATL_HOURS_00_XX_XX_MASK);

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwSetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_CounterTimedata_t *time)
{
	int32_t status;

	/*! Validate for the correct handle and time read variable.*/
	if ((pSensorHandle == NULL) || (time == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*Reset*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_RESETS, (uint8_t)(PRESCALAR_RESET), MASKING ,repeatedStart);

	/*! Set 100th Second.*/

	if(time->second_100th == en){

		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (uint8_t)(en << PCF85263ATL_SEC_100TH_CTRL_SHIFT ), PCF85263ATL_SEC_100TH_CTRL_MASK,repeatedStart);

	}else if(time->second_100th == dis){

		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (uint8_t)(dis << PCF85263ATL_SEC_100TH_CTRL_SHIFT ), PCF85263ATL_SEC_100TH_CTRL_MASK,repeatedStart);
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_100THS, DecimaltoBcd(time->second_100th & PCF85263ATL_SECONDS_100TH_SWM_MASK), PCF85263ATL_SECONDS_100TH_SWM_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Second.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_SECS, DecimaltoBcd(time->second & PCF85263ATL_SWM_SECONDS_MASK), PCF85263ATL_SWM_SECONDS_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Minutes.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_MINUTES, DecimaltoBcd(time->minutes & PCF85263ATL_SWM_MINUTES_MASK ), PCF85263ATL_SWM_MINUTES_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Hour.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_XX_XX_00, DecimaltoBcd(time->hoursxxxx00 & PCF85263ATL_HOURS_XX_XX_00_MASK),PCF85263ATL_HOURS_XX_XX_00_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Hour.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_XX_00_XX, DecimaltoBcd(time->hoursxx00xx & PCF85263ATL_HOURS_XX_00_XX_MASK),PCF85263ATL_HOURS_XX_00_XX_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Hour.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_00_XX_XX, DecimaltoBcd(time->hours00xxxx & PCF85263ATL_HOURS_00_XX_XX_MASK),PCF85263ATL_HOURS_00_XX_XX_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwTimeStamp1_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts1OnOff ts)
{
	int32_t status;

	/*! Validate for the correct.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	switch(ts)
	{
	case Ts1_FE:  /*! Enable Timestamp1.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts1_FE << PCF85263ATL_TSR1_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR1_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts1_LE: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts1_LE << PCF85263ATL_TSR1_RTCM_CTRL_SHIFT), PCF85263ATL_TSR1_RTCM_CTRL_MASK, repeatedStart);
		break;
	default:
		break;
	}

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwTimeStamp2_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts2OnOff ts)
{
	int32_t status;

	/*! Validate for the correct.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	switch(ts)
	{
	case Ts2_FB:  /*! Enable Timestamp1.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts2_FB << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts2_LB: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts2_LB << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;

	case Ts2_LV: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts2_LV << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;

	case Ts2_FE: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts2_FE << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;

	case Ts2_LE: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts2_LE << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
			break;

	default:
		break;
	}

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwTimeStamp3_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts3OnOff ts)
{
	int32_t status;

	/*! Validate for the correct.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	switch(ts)
	{
	case Ts3_FB:  /*! Enable Timestamp1.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts3_FB << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts3_LB: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts3_LB << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts3_LV: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts3_LV << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
		break;
	default:
		break;
	}

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwTimeStamp_Off(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum)
{
	int32_t status;

	/*! Validate for the correct handle.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	switch(tsnum)
	{
	case Ts1:  /*! Disable SW1 Timestamp.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts1_Off << PCF85263ATL_TSR1_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR1_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts2:  /*! Disable SW2 Timestamp.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts2_Off << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts3:  /*! Disable SW3 Timestamp.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				SW_TS_MODE, (Ts3_Off << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
		break;

	default:
		break;
	}
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwGetTs(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum, pcf85263atl_SWtimestamp_t *timestamp)
{
	int32_t status;

	/*! Validate for the correct handle and time Stamp status read variable.*/
	if ((pSensorHandle == NULL) || (timestamp == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	registerreadlist_t pcf85263atlTsdata[] = {{.readFrom = SW_TIMESTAMP1, .numBytes = PCF85263ATL_TS_SIZE_BYTE}, __END_READ_DATA__};

	switch(tsnum)
	{
	case Ts1:  /*! Get Timestamp SW1 .*/
		status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
				(const registerreadlist_t *) &pcf85263atlTsdata, (uint8_t *)timestamp);
		break;
	case Ts2: /*! Get Timestamp SW2 .*/
		pcf85263atlTsdata->readFrom = SW_TIMESTAMP2;
		status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
				(const registerreadlist_t *) &pcf85263atlTsdata, (uint8_t *)timestamp);
		break;
	case Ts3:   /*! Get Timestamp SW3 .*/
		pcf85263atlTsdata->readFrom = SW_TIMESTAMP3;
		status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
				(const registerreadlist_t *) &pcf85263atlTsdata, (uint8_t *)timestamp);
		break;
	default:
		break;
	}
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	timestamp->second = BcdToDecimal(timestamp->second & PCF85263ATL_TSR_SECONDS_MASK) ;
	timestamp->minutes = BcdToDecimal(timestamp->minutes & PCF85263ATL_TSR_MINUTES_MASK) ;

	timestamp->hoursxxxx00 = BcdToDecimal(timestamp->hoursxxxx00);
	timestamp->hoursxx00xx = BcdToDecimal(timestamp->hoursxx00xx);
	timestamp->hours00xxxx = BcdToDecimal(timestamp->hours00xxxx) ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwGetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle , pcf85263atl_SWalarm1data_t *alarmtime)
{
	int32_t status;

	/*! Validate for the correct handle and Alarm read variable.*/
	if ((pSensorHandle == NULL) || (alarmtime == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	const registerreadlist_t SwAlarm1[] = {{.readFrom = SW_SECS_ALM1, .numBytes = 5}, __END_READ_DATA__};

	/*! Get Alarm time.*/
	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t*) &SwAlarm1,  ( uint8_t *)alarmtime);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	alarmtime->second = BcdToDecimal(alarmtime->second & PCF85263ATL_SECOND_ALARM1_MASK) ;
	alarmtime->minutes = BcdToDecimal(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM1_MASK) ;

	alarmtime->hoursxxxx00 = BcdToDecimal(alarmtime->hoursxxxx00);
	alarmtime->hoursxx00xx = BcdToDecimal(alarmtime->hoursxx00xx);
	alarmtime->hours00xxxx = BcdToDecimal(alarmtime->hours00xxxx);

	return SENSOR_ERROR_NONE;
}


int32_t PCF85263ATL_SwSetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_SWalarm1data_t *alarmtime)
{
	int32_t status;

	/*! Validate for the correct handle and Alarm time read variable.*/
	if ((pSensorHandle == NULL) || (alarmtime == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Set Alarm Second.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_SECS_ALM1, DecimaltoBcd(alarmtime->second & PCF85263ATL_SECOND_ALARM1_MASK), PCF85263ATL_SECOND_ALARM1_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Minute.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_MINUTE_ALM1, DecimaltoBcd(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM1_MASK), PCF85263ATL_MINUTES_ALARM1_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_XX_XX_00_ALM1, DecimaltoBcd(alarmtime->hoursxxxx00) , PCF85263ATL_HOURS_ALM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_XX_00_XX_ALM1, DecimaltoBcd(alarmtime->hoursxx00xx) , PCF85263ATL_HOURS_ALM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_00_XX_XX_ALM1, DecimaltoBcd(alarmtime->hours00xxxx) , PCF85263ATL_HOURS_ALM_MASK ,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SwGetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle , pcf85263atl_SWalarm2data_t *alarmtime)
{
	int32_t status;

	/*! Validate for the correct handle and Alarm read variable.*/
	if ((pSensorHandle == NULL) || (alarmtime == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	const registerreadlist_t SwAlarm2[] = {{.readFrom = SW_MINUTE_ALM2, .numBytes = 3}, __END_READ_DATA__};

	/*! Get Alarm time.*/
	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t*) &SwAlarm2,  ( uint8_t *)alarmtime);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	alarmtime->minutes = BcdToDecimal(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM2_MASK) ;
	alarmtime->hoursxxxx00 = BcdToDecimal(alarmtime->hoursxxxx00);
	alarmtime->hoursxx00xx = BcdToDecimal(alarmtime->hoursxx00xx);

	return SENSOR_ERROR_NONE;
}


int32_t PCF85263ATL_SwSetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_SWalarm2data_t *alarmtime)
{
	int32_t status;

	/*! Validate for the correct handle and Alarm time read variable.*/
	if ((pSensorHandle == NULL) || (alarmtime == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Set Alarm Minute.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_MINUTE_ALM2, DecimaltoBcd(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM2_MASK), PCF85263ATL_MINUTES_ALARM2_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_XX_00_ALM2, DecimaltoBcd(alarmtime->hoursxxxx00) , PCF85263ATL_HOURS_ALM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			SW_HOURS_00_XX_ALM2, DecimaltoBcd(alarmtime->hoursxx00xx) , PCF85263ATL_HOURS_ALM_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}
