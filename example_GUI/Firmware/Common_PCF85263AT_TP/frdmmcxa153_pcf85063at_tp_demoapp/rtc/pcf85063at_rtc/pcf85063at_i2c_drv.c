/*
 * Copyright 2024, 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * PCF85063AT_i2c_drv.c
 *
 * @file PCF85063AT_i2c_drv.c
 * @brief The PCF85063AT_i2c_drv.c file implements the PCF85063AT RTC driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------

#include "app.h"
#include "pcf85063at_drv.h"
#include "pcf85063tp_at_drv.h"
#include "issdk_hal.h"
#include "systick_utils.h"
#include "fsl_debug_console.h"


//-----------------------------------------------------------------------
// Global Variables
//-----------------------------------------------------------------------
bool repeatedStart = 1;
ARM_DRIVER_I2C *pdriver = &I2C_S_DRIVER;
//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------


/*! -----------------------------------------------------------------------
 *  @brief       Initialize PCF85063TP_AT Interrupt INTB Source and Enable IRQ
 *  @details     This function initializes PCF85063TP_AT interrupt pin
 *  @return      void  There is no return value.
 *  -----------------------------------------------------------------------*/
void PCF85063AT_Init_INTB(void)
{
	ALERT_GPIO_INTERFACE.Setup(ALERT_GPIO_PIN_1, NULL);
	ALERT_GPIO_INTERFACE.SetDirection(ALERT_GPIO_PIN_1, ARM_GPIO_INPUT);

	ALERT_GPIO_INTERFACE.SetEventTrigger(ALERT_GPIO_PIN_1, ARM_GPIO_TRIGGER_FALLING_EDGE);

	NVIC_SetPriority (PCF85063AT_INTB_IRQ, 1);
	__NVIC_EnableIRQ(PCF85063AT_INTB_IRQ);
}

int32_t PCF85063AT_Initialize(PCF85063TP_AT_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress)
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

int32_t PCF85063AT_Clear_AlarmIntFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Clear Alarm flag */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_CTRL2, (uint8_t)(intClear << PCF85063AT_CTRL2_AF_SHIFT), PCF85063AT_CTRL2_AF_MASK,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_Check_AlarmIntFlag(PCF85063TP_AT_sensorhandle_t *pSensorHandle, IntState *pAlarmState)
{
	int32_t status;
	PCF85063AT_CTRL_2 Ctrl2_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL) || (pAlarmState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! check Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_CTRL2, PCF85063TP_AT_REG_SIZE_BYTE, (uint8_t *)&Ctrl2_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*pAlarmState = Ctrl2_Reg.b.af ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_AlarmInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle and Interrupt status read variable.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Enable Alarm */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_CTRL2, (uint8_t)(intEnable << PCF85063AT_CTRL2_AIE_SHIFT), PCF85063AT_CTRL2_AIE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_SECOND_ALARM, (uint8_t)( 0 << PCF85063AT_AEN_S_SHIFT), PCF85063AT_AEN_S_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_MINUTE_ALARM, (uint8_t)( 0 << PCF85063AT_AEN_M_SHIFT), PCF85063AT_AEN_M_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_HOUR_ALARM, (uint8_t)( 0 << PCF85063AT_AEN_H_SHIFT), PCF85063AT_AEN_H_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_DAY_ALARM, (uint8_t)( 0 << PCF85063AT_AEN_D_SHIFT), PCF85063AT_AEN_D_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_WEEKDAY_ALARM, (uint8_t)( 0 << PCF85063AT_AEN_W_SHIFT), PCF85063AT_AEN_W_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85063AT_AlarmInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle and Interrupt status read variable.*/
	if (pSensorHandle == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Disable Alarm */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_CTRL2, (uint8_t)(intDisable << PCF85063AT_CTRL2_AIE_SHIFT), PCF85063AT_CTRL2_AIE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_GetAlarmTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle , PCF85063AT_alarmdata_t *alarmtime)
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

	/*! Get Alarm time.*/
	const registerreadlist_t pcf85063atalarmdata[] = {{.readFrom = PCF85063AT_SECOND_ALARM, .numBytes = PCF85063AT_ALARM_TIME_SIZE_BYTE}, __END_READ_DATA__};

	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t *) &pcf85063atalarmdata, ( uint8_t *)alarmtime);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}


	/*! after read convert BCD to Decimal */
	alarmtime->second = BcdToDecimal(alarmtime->second & PCF85063AT_SECONDS_ALARM_MASK) ;
	alarmtime->minutes = BcdToDecimal(alarmtime->minutes & PCF85063AT_MINUTES_ALARM_MASK) ;
	PCF85063TP_AT_12h_24h_Mode_Get(pSensorHandle, &mode12_24);
	if(mode12_24 ==  mode24H)
	{
		alarmtime->hours = BcdToDecimal(alarmtime->hours & PCF85063AT_HOURS_ALARM_MASK_24H) ;
		alarmtime->ampm = h24;
	}
	else   /* Set AM/PM */
	{
		if( (alarmtime->hours >> 5) & 0x01 )
			alarmtime->ampm = PM;
		else
			alarmtime->ampm = AM;
		alarmtime->hours =  BcdToDecimal(alarmtime->hours & PCF85063AT_HOURS_ALARM_MASK_12H);
	}
	alarmtime->days = BcdToDecimal(alarmtime->days & PCF85063AT_DAYS_ALARM_MASK);
	alarmtime->weekdays = BcdToDecimal(alarmtime->weekdays & PCF85063AT_WEEKDAYS_ALARM_MASK);

	return SENSOR_ERROR_NONE;
}


int32_t PCF85063AT_SetAlarmTime(PCF85063TP_AT_sensorhandle_t *pSensorHandle, PCF85063AT_alarmdata_t *alarmtime)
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
			PCF85063AT_SECOND_ALARM, DecimaltoBcd(alarmtime->second & PCF85063AT_SECONDS_ALARM_MASK), PCF85063AT_SECONDS_ALARM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Minute.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_MINUTE_ALARM, DecimaltoBcd(alarmtime->minutes & PCF85063AT_MINUTES_ALARM_MASK), PCF85063AT_MINUTES_ALARM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Update AM/PM Bit.*/
	if(alarmtime->ampm == AM)
	{
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85063AT_HOURS_ALARM_MASK_12H);
		alarmtime->hours = ((alarmtime->hours) & (~(PM << PCF85063TP_AT_AM_PM_SHIFT)));
	}
	else if(alarmtime->ampm == PM)
	{
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85063AT_HOURS_ALARM_MASK_12H);
		alarmtime->hours = (alarmtime->hours | (PM << PCF85063TP_AT_AM_PM_SHIFT));
	}
	else
		alarmtime->hours = DecimaltoBcd(alarmtime->hours & PCF85063AT_HOURS_ALARM_MASK_24H);

	/*! Set Alarm Hours.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_HOUR_ALARM, alarmtime->hours , PCF85063AT_HOURS_ALARM_MASK_24H,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm Day.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_DAY_ALARM, DecimaltoBcd(alarmtime->days & PCF85063AT_DAYS_ALARM_MASK) , PCF85063AT_DAYS_ALARM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	/*! Set Alarm WeekDay.*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_WEEKDAY_ALARM, DecimaltoBcd(alarmtime->weekdays & PCF85063AT_WEEKDAYS_ALARM_MASK) , PCF85063AT_WEEKDAYS_ALARM_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_TimerInt_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Timer Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE, (uint8_t)(intEnable << PCF85063AT_SECONDS_TIE_SHIFT ), PCF85063AT_SECONDS_TIE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
}

int32_t PCF85063AT_TimerInt_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Timer Interrupt Disable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(uint8_t)(intDisable << PCF85063AT_SECONDS_TIE_SHIFT ), PCF85063AT_SECONDS_TIE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_Check_TI_TP_Mode(PCF85063TP_AT_sensorhandle_t *pSensorHandle, TI_TP_State *pTI_TPState)
{
	int32_t status;
	PCF85063AT_TIMER_mode TimerMode_Reg;

	/*! Validate for the correct handle and Interrupt status read variable.*/
	if ((pSensorHandle == NULL) || (pTI_TPState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Check Timer Interrupt Mode */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE, PCF85063TP_AT_REG_SIZE_BYTE, (uint8_t *)&TimerMode_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	*pTI_TPState = TimerMode_Reg.b.ti_tp ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_TPmode_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Timer Interrupt mode Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE, (uint8_t)( pulse << PCF85063AT_SECONDS_TI_TP_SHIFT ), PCF85063AT_SECONDS_TI_TP_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
}

int32_t PCF85063AT_TImode_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Timer Interrupt mode Disable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(uint8_t)(timer_flag << PCF85063AT_SECONDS_TI_TP_SHIFT ), PCF85063AT_SECONDS_TI_TP_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}


int32_t PCF85063AT_Timer_Enable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Timer enabled */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(intEnable << PCF85063AT_SECONDS_TE_SHIFT),PCF85063AT_SECONDS_TE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_Timer_Disable(PCF85063TP_AT_sensorhandle_t *pSensorHandle)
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

	/*! Timer Disabled */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(intDisable << PCF85063AT_SECONDS_TE_SHIFT),PCF85063AT_SECONDS_TE_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85063AT_SetTimerClockFreq(PCF85063TP_AT_sensorhandle_t *pSensorHandle, int32_t tcf)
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

	/*setting timer clock frequency*/
	switch (tcf)
	{
	case 0: /*4.096 kHz timer source clock*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(timer1 << PCF85063AT_SECONDS_TCF_SHIFT),PCF85063AT_SECONDS_TCF_MASK,repeatedStart);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_WRITE;
		}
		return SENSOR_ERROR_NONE;


	case 1: /*64 Hz timer source clock*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(timer2 << PCF85063AT_SECONDS_TCF_SHIFT),PCF85063AT_SECONDS_TCF_MASK,repeatedStart);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_WRITE;
		}
		return SENSOR_ERROR_NONE;

	case 2: /*1 Hz timer source clock*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(timer3 << PCF85063AT_SECONDS_TCF_SHIFT),PCF85063AT_SECONDS_TCF_MASK,repeatedStart);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_WRITE;
		}
		return SENSOR_ERROR_NONE;


	case 3: /*1⁄60 Hz timer source clock*/
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_MODE,(timer4 << PCF85063AT_SECONDS_TCF_SHIFT),PCF85063AT_SECONDS_TCF_MASK,repeatedStart);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_WRITE;
		}
		return SENSOR_ERROR_NONE;
	}

}

int32_t PCF85063AT_CountdownTimerValue(PCF85063TP_AT_sensorhandle_t *pSensorHandle, int32_t CT_value)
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

	/*! Set Countdown Timer value */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			PCF85063AT_TIMER_VALUE,(CT_value << PCF85063AT_SECONDS_TS_SHIFT),PCF85063AT_SECONDS_TS_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}
