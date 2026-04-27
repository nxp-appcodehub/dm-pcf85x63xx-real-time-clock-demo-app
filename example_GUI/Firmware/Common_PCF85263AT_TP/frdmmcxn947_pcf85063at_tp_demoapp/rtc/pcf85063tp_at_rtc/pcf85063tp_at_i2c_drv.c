/*
 * Copyright 2024, 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * PCF85063TP_AT_i2c_drv.c
 *
 * @file PCF85063TP_AT_i2c_drv.c
 * @brief The PCF85063TP_AT_i2c_drv.c file implements the PCF85063TP_AT RTC driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "app.h"
#include "pcf85063tp_at_drv.h"
#include "pcf85063at_drv.h"
#include "issdk_hal.h"
#include "systick_utils.h"
#include "fsl_debug_console_cmsis.h"

//-----------------------------------------------------------------------
// Global Variables
//-----------------------------------------------------------------------
extern bool repeatedStart;
extern ARM_DRIVER_I2C *pdriver;
//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------

uint8_t DecimaltoBcd(uint8_t val)
{
	return (((val/10) << 4) | (((val) % 10) & 0x0f));
}

uint8_t BcdToDecimal(uint8_t val)
{
	return (((val) >> 4) * 10 + ((val) & 0x0f)) ;
}

int32_t PCF85063TP_Initialize(PCF85063TP_AT_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress)
{
	int32_t status;
	uint8_t reg = 0;

	/*! Register ISR for  INTB */
	PCF85063AT_Init_INTB();

	/*! Initialize the driver. */
	status = pdriver->Initialize(I2C_S_SIGNAL_EVENT);

	if (ARM_DRIVER_OK != status)
	{
		PRINTF("\r\n I2C Initialization Failed\r\n");
		return -1;
	}

	/*! Set the Power mode. */
	status = pdriver->PowerControl(ARM_POWER_FULL);
	if (ARM_DRIVER_OK != status)
	{
		PRINTF("\r\n Driver Power Mode setting Failed\r\n");
		return -1;
	}

	/*! Set the Slave speed. */
	status = pdriver->Control(ARM_I2C_BUS_SPEED, ARM_I2C_BUS_SPEED_FAST);

	if (ARM_DRIVER_OK != status)
	{
		PRINTF("\r\n Driver Control Mode setting Failed\r\n");
		return -1;
	}

	/*! Check the input parameters. */
	if ((pSensorHandle == NULL) || (pBus == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	pSensorHandle->deviceInfo.deviceInstance = index;
	pSensorHandle->deviceInfo.functionParam = NULL;
	pSensorHandle->deviceInfo.idleFunction = NULL;

	/*! Initialize the sensor handle. */
	pSensorHandle->pCommDrv = pBus;
	pSensorHandle->slaveAddress = sAddress;
	pSensorHandle->isInitialized = true;

	PCF85063TP_AT_SwRst(pSensorHandle);

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_Rtc_Start(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,PCF85063TP_AT_CTRL1,
			(uint8_t)(rtcStart << PCF85063TP_AT_CTRL1_START_STOP_SHIFT ),PCF85063TP_AT_CTRL1_START_STOP_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}


int32_t PCF85063TP_AT_Rtc_Stop(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Stop RTC source clock */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL1,(uint8_t)(rtcStop << PCF85063TP_AT_CTRL1_START_STOP_SHIFT ),PCF85063TP_AT_CTRL1_START_STOP_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_SwRst(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL1,(PCF85063TP_AT_SOFTWARE_RESET),0x00,repeatedStart);


//	/*! Stop RTC source clock */
//		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
//				PCF85063TP_AT_CTRL1,(uint8_t)(rtcStop << PCF85063TP_AT_CTRL1_START_STOP_SHIFT ),PCF85063TP_AT_CTRL1_START_STOP_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

/*! Set Time*/

int32_t PCF85063TP_AT_SetTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063TP_AT_timedata_t *time)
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

	/*! Set Second.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063TP_AT_SECOND , DecimaltoBcd(time->second & PCF85063TP_AT_SECONDS_MASK) , PCF85063TP_AT_SECONDS_MASK , repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Minutes.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_MINUTE, DecimaltoBcd(time->minutes & PCF85063TP_AT_MINUTES_MASK ), PCF85063TP_AT_MINUTES_MASK , repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

//	/*! Update AM/PM Bit.*/
//	if(time->ampm == AM)
//	{
//		time->hours = DecimaltoBcd(time->hours & PCF85063TP_AT_HOURS_MASK_12H);
//		time->hours = ((time->hours) & (~(PM << PCF85063TP_AT_AM_PM_SHIFT)));
//	}
//	else if(time->ampm == PM)
//	{
//		time->hours = DecimaltoBcd(time->hours & PCF85063TP_AT_HOURS_MASK_12H);
//		time->hours = (time->hours | (PM << PCF85063TP_AT_AM_PM_SHIFT));
//	}
//	else
//		time->hours = DecimaltoBcd(time->hours & PCF85063TP_AT_HOURS_MASk_24H);

    /*! Determine mode based on ampm field */
	mode12_24 = (time->ampm == h24) ? mode24H : mode12H;

    /*! ✅ Set 12/24-hour mode before writing time */
	status = PCF85063TP_AT_12h_24h_Mode_Set(pSensorHandle, mode12_24);

     /*Handle hours with AM/PM or 24H mode*/

	if (mode12_24 == mode12H) {
	    // 1) Convert only numeric hour to BCD
	    time->hours = DecimaltoBcd(time->hours & PCF85063TP_AT_HOURS_MASK_12H);

	    // 2) Clear AM/PM bit first
	    time->hours &= ~PCF85063TP_AT_AM_PM_MASK;

	    // 3) Set PM if requested
	    if (time->ampm == PM) {
	    	time->hours |= PCF85063TP_AT_AM_PM_MASK;
	    }

	}
	else {
		time->hours = DecimaltoBcd(time->hours & PCF85063TP_AT_HOURS_MASk_24H);
	}

	/*! Set Hour.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_HOUR, time->hours , PCF85063TP_AT_HOURS_MASk_24H, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Day.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_DAY, DecimaltoBcd(time->days & PCF85063TP_AT_DAYS_MASK),PCF85063TP_AT_DAYS_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set WeekDay.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_WEEKDAY, DecimaltoBcd(time->weekdays &  PCF85063TP_AT_WEEKDAYS_MASK ), PCF85063TP_AT_WEEKDAYS_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Months.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_MONTH, DecimaltoBcd(time->months & PCF85063TP_AT_MONTHS_MASK),PCF85063TP_AT_MONTHS_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Year.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_YEAR, DecimaltoBcd(time->years & PCF85063TP_AT_YEARS_MASK) , PCF85063TP_AT_YEARS_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}


/*! Get Time*/
int32_t PCF85063TP_AT_GetTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063TP_AT_timedata_t *time )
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
	const registerreadlist_t PCF85063TP_ATtimedata[] = {{.readFrom = PCF85063TP_AT_SECOND, .numBytes = PCF85063TP_AT_TIME_SIZE_BYTE}, __END_READ_DATA__};

	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t *) &PCF85063TP_ATtimedata, ( uint8_t *)time);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! after read convert BCD to Decimal */
	time->second = BcdToDecimal(time->second & PCF85063TP_AT_SECONDS_MASK) ;
	time->minutes = BcdToDecimal(time->minutes & PCF85063TP_AT_MINUTES_MASK);

	PCF85063TP_AT_12h_24h_Mode_Get(pSensorHandle, &mode12_24);

	if (mode12_24 == mode24H)
	{
	    time->hours = BcdToDecimal(time->hours & PCF85063TP_AT_HOURS_MASk_24H);
	    time->ampm = h24;
	}
	else /*12-hour mode*/
	{
	     /*Extract AM/PM flag*/
	    time->ampm = (time->hours & (1 << 5)) ? PM : AM;

	    /* Extract hour value (BCD)*/
	    uint32_t rawHour = time->hours & 0x1F;
	    time->hours = BcdToDecimal(rawHour);

	}

	time->days = BcdToDecimal(time->days & PCF85063TP_AT_DAYS_MASK);
	time->weekdays = BcdToDecimal(time->weekdays & PCF85063TP_AT_WEEKDAYS_MASK);
	time->months = BcdToDecimal(time->months & PCF85063TP_AT_MONTHS_MASK);
	time->years = BcdToDecimal(time->years) ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_12h_24h_Mode_Set(PCF85063TP_AT_sensorhandle_t *pSensorHandle, Mode12h_24h is_mode12h)
{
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

	/*! Set 12/24 mode */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL1, (uint8_t)(((is_mode12h == mode12H) ? mode12H : mode24H )<< PCF85063TP_AT_CTRL1_12_HOUR_24_HOUR_MODE_SHIFT ), PCF85063TP_AT_CTRL1_12_HOUR_24_HOUR_MODE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_12h_24h_Mode_Get(PCF85063TP_AT_sensorhandle_t *pSensorHandle, Mode12h_24h *pmode_12_24)
{
	int32_t status;
	PCF85063TP_AT_CTRL_1 Ctrl1_Reg;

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
			PCF85063TP_AT_CTRL1, PCF85063TP_AT_REG_SIZE_BYTE, (uint8_t *)&Ctrl1_Reg);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	*pmode_12_24 = Ctrl1_Reg.b.mode_12_24;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_CapSel_7(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering capacitor selection.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! select 7pF capacitor frequency*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				PCF85063TP_AT_CTRL1,(uint8_t)(capSel7pf << PCF85063TP_AT_CTRL1_CAP_SEL_SHIFT ),PCF85063TP_AT_CTRL1_CAP_SEL_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_CapSel_12(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering capacitor selection.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! select 12.5pF capacitor frequency*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				PCF85063TP_AT_CTRL1,(uint8_t)(capSel12pf << PCF85063TP_AT_CTRL1_CAP_SEL_SHIFT ),PCF85063TP_AT_CTRL1_CAP_SEL_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_NormalMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering capacitor selection.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Set normal mode*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				PCF85063TP_AT_CTRL1,(uint8_t)(normalMode << PCF85063TP_AT_CTRL1_EXT_TEST_SHIFT ),PCF85063TP_AT_CTRL1_EXT_TEST_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_ExtTestMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering capacitor selection.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! set external test mode*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				PCF85063TP_AT_CTRL1,(uint8_t)(extTestMode << PCF85063TP_AT_CTRL1_EXT_TEST_SHIFT ),PCF85063TP_AT_CTRL1_EXT_TEST_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_Check_TimerFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle, IntState *pIntStatus)
{
	int32_t status;
	PCF85063TP_AT_CTRL_2 Ctrl2_Reg;

	/*! Validate for the correct handle and Interrupt status read variable.*/
	if ((pSensorHandle == NULL) || (pIntStatus == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Minute/half minute/countdown timer interrupt flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL2, PCF85063TP_AT_REG_SIZE_BYTE, (uint8_t *)&Ctrl2_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
    *pIntStatus = Ctrl2_Reg.b.tf ;
	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_Clear_TimerFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! clear Minute/half minute/countdown timer interrupt flag */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL2, (uint8_t)(intClear << PCF85063TP_AT_CTRL2_TF_SHIFT), PCF85063TP_AT_CTRL2_TF_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_MinInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Minute Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL2, (uint8_t)(intEnable << PCF85063TP_AT_CTRL2_MI_SHIFT ), PCF85063TP_AT_CTRL2_MI_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85063TP_AT_MinInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Minute Interrupt Disable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL2,(uint8_t)(intDisable << PCF85063TP_AT_CTRL2_MI_SHIFT ), PCF85063TP_AT_CTRL2_MI_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_HalfMinInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Half Minute Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL2, (uint8_t)(intEnable << PCF85063TP_AT_CTRL2_HMI_SHIFT ), PCF85063TP_AT_CTRL2_HMI_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
}

int32_t PCF85063TP_AT_HalfMinInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Half Minute Interrupt Disable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL2,(uint8_t)(intDisable << PCF85063TP_AT_CTRL2_HMI_SHIFT ), PCF85063TP_AT_CTRL2_HMI_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_TestFreeRAMByte(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*!Free RAM Byte */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_RAM_BYTE,0x3c,0x00,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_NormalOffsetMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Normal offset mode */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_OFFSET,(uint8_t)(normal_mode << PCF85063TP_AT_OFFSET_MODE_SHIFT),PCF85063TP_AT_OFFSET_MODE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_CourseOffsetMode(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Course offset mode */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_OFFSET,(course_mode << PCF85063TP_AT_OFFSET_MODE_SHIFT),PCF85063TP_AT_OFFSET_MODE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_CI_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Correction Interrupt enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL1,(intEnable << PCF85063TP_AT_CTRL1_CIE_SHIFT),PCF85063TP_AT_CTRL1_CIE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_CI_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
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

	/*! Correction Interrupt Disable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_CTRL1,(intDisable << PCF85063TP_AT_CTRL1_CIE_SHIFT),PCF85063TP_AT_CTRL1_CIE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063TP_AT_SetOffset(PCF85063TP_AT_sensorhandle_t *pSensorHandle, int8_t offset)
{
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

	/*! To choose offset*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063TP_AT_OFFSET, offset, PCF85063TP_AT_OFFSET_MASK ,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}
