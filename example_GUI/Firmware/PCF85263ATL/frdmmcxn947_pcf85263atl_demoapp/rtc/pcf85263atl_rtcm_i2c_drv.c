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
#include "pcf85263atl_rtcm_i2c_drv.h"

/*APIs*/
extern bool repeatedStart;


int32_t PCF85263ATL_RTCmodeEn(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle){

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
			(uint8_t)(RTC_mode << PCF85263ATL_RTCM_CTRL_SHIFT ),PCF85263ATL_RTCM_CTRL_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;

}

int32_t PCF85263ATL_12h_24h_Mode_Set(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Mode12h_24h is_mode12h)
{
	int32_t status;
	PCF85263ATL_OSCILLATOR Osc_Reg;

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

	/*! Set 12/24 mode */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_OSCILLATOR, (uint8_t)(is_mode12h << PCF85263ATL_HR_12_24_CTRL_SHIFT ), PCF85263ATL_HR_12_24_CTRL_MASK,repeatedStart);


	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_12h_24h_Mode_Get(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Mode12h_24h *pmode_12_24)
{
	int32_t status;
	PCF85263ATL_OSCILLATOR Osc_Reg;

	/*! Validate for the correct handle */
	if ((pSensorHandle == NULL) || (pmode_12_24 == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get 12/24 mode */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_OSCILLATOR, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&Osc_Reg);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	*pmode_12_24 = Osc_Reg.b.HR_12_24;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_GetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_timedata_t *time )
{
	int32_t status;
	Mode12h_24h mode12_24;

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
	const registerreadlist_t pcf85263atltimedata[] = {{.readFrom = RTCM_100THS, .numBytes = PCF85263ATL_TIME_SIZE_BYTE}, __END_READ_DATA__};

	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t *) &pcf85263atltimedata, ( uint8_t *)time);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	time->second_100th = BcdToDecimal(time->second_100th);
	time->second = BcdToDecimal(time->second & PCF85263ATL_SECONDS_MASK) ;
	time->minutes = BcdToDecimal(time->minutes & PCF85263ATL_MINUTES_MASK);


	PCF85263ATL_12h_24h_Mode_Get(pSensorHandle, &mode12_24);


	if (mode12_24 == mode24H)
	{
	    time->hours = BcdToDecimal(time->hours & PCF85263ATL_HOURS_MASK_24H);
	    time->ampm = h24;
	}
	else /*12-hour mode*/
	{
	     /*Extract AM/PM flag*/
	    time->ampm = (time->hours & (1 << 5)) ? PM : AM;

	    /* Extract hour value (BCD)*/
	    uint32_t rawHour = time->hours & 0x1F;
	    time->hours = BcdToDecimal(rawHour);

//	     /*Handle edge case: 12 AM/PM*/
//	    if (time->hours == 0)
//	        time->hours = 12;
	}

	time->days = BcdToDecimal(time->days & PCF85263ATL_DAYS_MASK);
	time->weekdays = BcdToDecimal(time->weekdays & PCF85263ATL_WEEKDAYS_MASK);
	time->months = BcdToDecimal(time->months & PCF85263ATL_MONTHS_MASK);
	time->years = BcdToDecimal(time->years) ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SetTime(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_timedata_t *time)
{
    int32_t status;
    Mode12h_24h mode12_24;

    if ((pSensorHandle == NULL) || (time == NULL))
        return SENSOR_ERROR_INVALID_PARAM;

    if (pSensorHandle->isInitialized != true)
        return SENSOR_ERROR_INIT;

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_RESETS, (uint8_t)(PRESCALAR_RESET), MASKING ,repeatedStart);

    /* Prepare buffer for block write: 100th sec, sec, min, hour, day, weekday, month, year*/
    uint8_t timeBuffer[8];

	if(time->second_100th == en){

		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (uint8_t)(en << PCF85263ATL_SEC_100TH_CTRL_SHIFT ), PCF85263ATL_SEC_100TH_CTRL_MASK,repeatedStart);

	}else if(time->second_100th == dis){

		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (uint8_t)(dis << PCF85263ATL_SEC_100TH_CTRL_SHIFT ), PCF85263ATL_SEC_100TH_CTRL_MASK,repeatedStart);
	}

	timeBuffer[0] = DecimaltoBcd(time->second_100th & PCF85263ATL_SECONDS_100TH_MASK);
    timeBuffer[1] = DecimaltoBcd(time->second & PCF85263ATL_SECONDS_MASK);
    timeBuffer[2] = DecimaltoBcd(time->minutes & PCF85263ATL_MINUTES_MASK);

    /*! Determine mode based on ampm field */
	mode12_24 = (time->ampm == h24) ? mode24H : mode12H;

    /*! ✅ Set 12/24-hour mode before writing time */
	status = PCF85263ATL_12h_24h_Mode_Set(pSensorHandle, mode12_24);

     /*Handle hours with AM/PM or 24H mode*/

	if (mode12_24 == mode12H) {
	    // 1) Convert only numeric hour to BCD
	    uint8_t hour_bcd = DecimaltoBcd(time->hours & PCF85263ATL_HOURS_MASK_12H);

	    // 2) Clear AM/PM bit first
	    hour_bcd &= ~PCF85263ATL_AM_PM_MASK;

	    // 3) Set PM if requested
	    if (time->ampm == PM) {
	        hour_bcd |= PCF85263ATL_AM_PM_MASK;
	    }

	    // 4) Write AFTER finalizing
	    timeBuffer[3] = hour_bcd;
	}
	else {
		timeBuffer[3] = DecimaltoBcd(time->hours & PCF85263ATL_HOURS_MASK_24H);
	}

    timeBuffer[4] = DecimaltoBcd(time->days & PCF85263ATL_DAYS_MASK);
    timeBuffer[5] = DecimaltoBcd(time->weekdays & PCF85263ATL_WEEKDAYS_MASK);
    timeBuffer[6] = DecimaltoBcd(time->months & PCF85263ATL_MONTHS_MASK);
    timeBuffer[7] = DecimaltoBcd(time->years & PCF85263ATL_YEARS_MASK);


    Register_I2C_BlockWrite(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, RTCM_100THS, timeBuffer, 8);


    if (status != SENSOR_ERROR_NONE)
        return status;


    return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_TimeStamp1_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts1OnOff ts)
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
				RTCM_TS_MODE, (Ts1_FE << PCF85263ATL_TSR1_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR1_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts1_LE: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts1_LE << PCF85263ATL_TSR1_RTCM_CTRL_SHIFT), PCF85263ATL_TSR1_RTCM_CTRL_MASK, repeatedStart);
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

int32_t PCF85263ATL_TimeStamp2_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts2OnOff ts)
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
				RTCM_TS_MODE, (Ts2_FB << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts2_LB: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts2_LB << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;

	case Ts2_LV: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts2_LV << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;

	case Ts2_FE: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts2_FE << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;

	case Ts2_LE: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
					RTCM_TS_MODE, (Ts2_LE << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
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

int32_t PCF85263ATL_TimeStamp3_On(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, Ts3OnOff ts)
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
				RTCM_TS_MODE, (Ts3_FB << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts3_LB: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts3_LB << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts3_LV: /*! Enable Timestamp1*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts3_LV << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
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

int32_t PCF85263ATL_TimeStamp_Off(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum)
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
				RTCM_TS_MODE, (Ts1_Off << PCF85263ATL_TSR1_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR1_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts2:  /*! Disable SW2 Timestamp.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts2_Off << PCF85263ATL_TSR2_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR2_RTCM_CTRL_MASK, repeatedStart);
		break;
	case Ts3:  /*! Disable SW3 Timestamp.*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				RTCM_TS_MODE, (Ts3_Off << PCF85263ATL_TSR3_RTCM_CTRL_SHIFT ), PCF85263ATL_TSR3_RTCM_CTRL_MASK, repeatedStart);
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

int32_t PCF85263ATL_GetTs(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, TsNum tsnum, pcf85263atl_timestamp_t *timestamp)
{
	int32_t status;
	Mode12h_24h mode12_24;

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

	/*read offset and buffer*/
	registerreadlist_t pcf85263atlTsdata[] = {{.readFrom = RTCM_TIMESTAMP1, .numBytes = PCF85263ATL_TS_SIZE_BYTE}, __END_READ_DATA__};

	switch(tsnum)
	{
	case Ts1:  /*! Get Timestamp SW1 .*/
		status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
				(const registerreadlist_t *) &pcf85263atlTsdata, (uint8_t *)timestamp);
		break;
	case Ts2: /*! Get Timestamp SW2 .*/
		pcf85263atlTsdata->readFrom = RTCM_TIMESTAMP2;
		status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
				(const registerreadlist_t *) &pcf85263atlTsdata, (uint8_t *)timestamp);
		break;
	case Ts3:   /*! Get Timestamp SW3 .*/
		pcf85263atlTsdata->readFrom = RTCM_TIMESTAMP3;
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
	PCF85263ATL_12h_24h_Mode_Get(pSensorHandle, &mode12_24); /*! Update AM/PM */
	if(mode12_24 ==  mode24H)
	{
		timestamp->hours = BcdToDecimal(timestamp->hours & PCF85263ATL_TSR_HOURS_MASK_24H) ;
		timestamp->ampm = h24;
	}
	else
	{
		if( (timestamp->hours >> PCF85263ATL_AM_PM_SHIFT) & en )
			timestamp->ampm = PM;
		else
			timestamp->ampm = AM;
		timestamp->hours =  BcdToDecimal(timestamp->hours &  PCF85263ATL_TSR_HOURS_MASK_12H);
	}
	timestamp->days = BcdToDecimal(timestamp->days & PCF85263ATL_TSR_DAYS_MASK);
	timestamp->months = BcdToDecimal(timestamp->months & PCF85263ATL_TSR_MONTHS_MASK);
	timestamp->years = BcdToDecimal(timestamp->years) ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_GetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm1data_t *alarmtime)
{
	int32_t status;
	Mode12h_24h mode12_24;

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

	const registerreadlist_t RtcAlarm1[] = {{.readFrom = RTCM_SECOND_ALM1, .numBytes = 5}, __END_READ_DATA__};

	/*! Get Alarm time.*/
	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t*) &RtcAlarm1,  ( uint8_t *)alarmtime);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	alarmtime->second = BcdToDecimal(alarmtime->second & PCF85263ATL_SECOND_ALARM1_MASK) ;
	alarmtime->minutes = BcdToDecimal(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM1_MASK) ;
	PCF85263ATL_12h_24h_Mode_Get(pSensorHandle, &mode12_24);
	if(mode12_24 ==  mode24H)
	{
		alarmtime->hours = BcdToDecimal(alarmtime->hours & PCF85263ATL_HOUR_ALARM1_MASK_24H) ;
		alarmtime->ampm = h24;
	}
	else   /* Set AM/PM */
	{
		if( (alarmtime->hours >> 5) & 0x01 )
			alarmtime->ampm = PM;
		else
			alarmtime->ampm = AM;
		alarmtime->hours =  BcdToDecimal(alarmtime->hours & PCF85263ATL_HOUR_ALARM1_MASK_12H);
	}
	alarmtime->days = BcdToDecimal(alarmtime->days & PCF85263ATL_DAY_ALARM1_MASK);
	alarmtime->months = BcdToDecimal(alarmtime->months & PCF85263ATL_MONTHS_ALARM1_MASK);

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SetAlarm1Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm1data_t *alarmtime)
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
			RTCM_SECOND_ALM1, DecimaltoBcd(alarmtime->second & PCF85263ATL_SECOND_ALARM1_MASK), PCF85263ATL_SECOND_ALARM1_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Minute.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_MINUTE_ALM1, DecimaltoBcd(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM1_MASK), PCF85263ATL_MINUTES_ALARM1_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Update AM/PM Bit.*/
	if(alarmtime->ampm == AM)
	{
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85263ATL_HOUR_ALARM1_MASK_12H);
		alarmtime->hours = ((alarmtime->hours) & (~(PM << PCF85263ATL_AM_PM_HOUR_ALARM1_SHIFT)));
	}
	else if(alarmtime->ampm == PM)
	{
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85263ATL_HOUR_ALARM1_MASK_12H);
		alarmtime->hours = (alarmtime->hours | (PM << PCF85263ATL_AM_PM_HOUR_ALARM1_SHIFT));
	}
	else
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85263ATL_HOUR_ALARM1_MASK_24H);

	/*! Set Alarm Hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_HOUR_ALM1, alarmtime->hours , PCF85263ATL_HOUR_ALARM1_MASK_24H,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Day.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_DAY_ALM1, DecimaltoBcd(alarmtime->days & PCF85263ATL_DAY_ALARM1_MASK) , PCF85263ATL_DAY_ALARM1_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Months.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_MONTH_ALM1, DecimaltoBcd(alarmtime->months & PCF85263ATL_MONTHS_ALARM1_MASK) , PCF85263ATL_MONTHS_ALARM1_MASK ,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_GetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm2data_t *alarmtime)
{
	int32_t status;
	Mode12h_24h mode12_24;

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

	const registerreadlist_t RtcAlarm2[] = {{.readFrom = RTCM_MINUTE_ALM2, .numBytes = 3}, __END_READ_DATA__};

	/*! Get Alarm time.*/
	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t*) &RtcAlarm2,  ( uint8_t *)alarmtime);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	alarmtime->minutes = BcdToDecimal(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM2_MASK) ;
	PCF85263ATL_12h_24h_Mode_Get(pSensorHandle, &mode12_24);
	if(mode12_24 ==  mode24H)
	{
		alarmtime->hours = BcdToDecimal(alarmtime->hours & PCF85263ATL_HOUR_ALARM2_MASK_24H) ;
		alarmtime->ampm = h24;
	}
	else   /* Set AM/PM */
	{
		if( (alarmtime->hours >> PCF85263ATL_AM_PM_SHIFT) & en )
			alarmtime->ampm = PM;
		else
			alarmtime->ampm = AM;
		alarmtime->hours =  BcdToDecimal(alarmtime->hours & PCF85263ATL_HOUR_ALARM2_MASK_12H);
	}
	alarmtime->weekdays = BcdToDecimal(alarmtime->weekdays & PCF85263ATL_WEEKDAY_ALARM2_MASK);

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SetAlarm2Time(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, pcf85263atl_alarm2data_t *alarmtime)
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
			RTCM_MINUTE_ALM2, DecimaltoBcd(alarmtime->minutes & PCF85263ATL_MINUTES_ALARM2_MASK), PCF85263ATL_MINUTES_ALARM2_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Update AM/PM Bit.*/
	if(alarmtime->ampm == AM)
	{
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85263ATL_HOUR_ALARM2_MASK_12H);
		alarmtime->hours = ((alarmtime->hours) & (~(PM << PCF85263ATL_AM_PM_HOUR_ALARM2_SHIFT)));
	}
	else if(alarmtime->ampm == PM)
	{
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85263ATL_HOUR_ALARM2_MASK_12H);
		alarmtime->hours = (alarmtime->hours | (PM << PCF85263ATL_AM_PM_HOUR_ALARM2_SHIFT));
	}
	else
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85263ATL_HOUR_ALARM2_MASK_24H);

	/*! Set Alarm Hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_HOUR_ALM2, alarmtime->hours , PCF85263ATL_HOUR_ALARM2_MASK_24H,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm WeekDay.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_WEEKDAY_ALM2, DecimaltoBcd(alarmtime->weekdays & PCF85263ATL_WEEKDAY_ALARM2_MASK) , PCF85263ATL_WEEKDAY_ALARM2_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}
