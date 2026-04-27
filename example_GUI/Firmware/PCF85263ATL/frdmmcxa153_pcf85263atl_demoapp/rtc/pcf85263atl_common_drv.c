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
#include "pcf85263atl_rtcm_i2c_drv.h"
#include "pcf85263atl_common_drv.h"
#include "app.h"

/*APIs*/
extern bool repeatedStart;
extern int PIcounter;
ARM_DRIVER_I2C *pdriver = &I2C_S_DRIVER;

uint8_t DecimaltoBcd(uint8_t val)
{
	return (((val/10) << 4) | (((val) % 10) & 0x0f));
}

uint8_t BcdToDecimal(uint8_t val)
{
	return (((val) >> 4) * 10 + ((val) & 0x0f)) ;
}

/*! -----------------------------------------------------------------------
 *  @brief       Initialize PCF85263ATL Interrupt INTA Source and Enable IRQ
 *  @details     This function initializes PCF85263ATL interrupt pin
 *  @return      void  There is no return value.
 *  -----------------------------------------------------------------------*/
void PCF85263ATL_Init_INTA(void)
{
	ALERT_GPIO_INTERFACE.Setup(ALERT_GPIO_PIN, NULL);
	ALERT_GPIO_INTERFACE.SetDirection(ALERT_GPIO_PIN, ARM_GPIO_INPUT);

	ALERT_GPIO_INTERFACE.SetEventTrigger(ALERT_GPIO_PIN, ARM_GPIO_TRIGGER_FALLING_EDGE);

	NVIC_SetPriority (PCF85263ATL_INTA_IRQ, 1);
	__NVIC_EnableIRQ(PCF85263ATL_INTA_IRQ);
}

/*! -----------------------------------------------------------------------
 *  @brief       Initialize PCF85263ATL Interrupt INTB Source and Enable IRQ
 *  @details     This function initializes PCF85263ATL interrupt pin
 *  @return      void  There is no return value.
 *  -----------------------------------------------------------------------*/
void PCF85263ATL_Init_INTB(void)
{
	ALERT_GPIO_INTERFACE_1.Setup(ALERT_GPIO_PIN_1, NULL);
	ALERT_GPIO_INTERFACE_1.SetDirection(ALERT_GPIO_PIN_1, ARM_GPIO_INPUT);

	ALERT_GPIO_INTERFACE_1.SetEventTrigger(ALERT_GPIO_PIN_1, ARM_GPIO_TRIGGER_FALLING_EDGE);

	NVIC_SetPriority (PCF85263ATL_INTB_IRQ, 1);
	__NVIC_EnableIRQ(PCF85263ATL_INTB_IRQ);
}

int32_t PCF85263ATL_Initialize(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress)
{
	int32_t status;
	uint8_t reg = 0;

	/*init intA*/
	PCF85263ATL_Init_INTA();

	/*init intB*/
	PCF85263ATL_Init_INTB();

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

	/*Reset pcf85263atl*/
	PCF85263ATL_Reset(pSensorHandle);

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_AllRegRead(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, const registerreadlist_t *RegList, RtcRegBuff *buffer){

	int32_t status;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = PCF85263ATL_ReadData(pSensorHandle, RegList, ( uint8_t *)buffer);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_AllCommonRegRead(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, CommonRegSet *buffer){

	int32_t status;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	const registerreadlist_t CommonRegList[]= {{.readFrom =RTCM_TS_MODE , .numBytes = 13}, __END_READ_DATA__};

	/*! Get common reg */
	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			(const registerreadlist_t *) &CommonRegList,( uint8_t *)buffer);


	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_TimerStart(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,CTRL_STOP_EN,
			(uint8_t)(RTC_start << PCF85263ATL_RTC_START_STOP_SHIFT ),PCF85263ATL_RTC_START_STOP_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_TimerStop(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_STOP_EN,(uint8_t)(RTC_stop << PCF85263ATL_RTC_START_STOP_SHIFT ),PCF85263ATL_RTC_START_STOP_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_ReadData(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle,
		const registerreadlist_t *pReadList,
		uint8_t *pBuffer)
{
	int32_t status;

	/*! Validate for the correct handle and register read list.*/
	if ((pSensorHandle == NULL) || (pReadList == NULL) || (pBuffer == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before reading sensor data.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Parse through the read list and read the data one by one. */
	status = Sensor_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			pReadList, pBuffer);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_CheckTS1IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pTsState){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL) || (pTsState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*pTsState = CtrlF_Reg.b.TSR1F ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_CheckTS2IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pTsState){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL) || (pTsState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*pTsState = CtrlF_Reg.b.TSR2F ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_CheckTS3IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pTsState){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL) || (pTsState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*pTsState = CtrlF_Reg.b.TSR3F ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_ClearTS1Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_FLAGS, (uint8_t)(AlarmDis << PCF85263ATL_TSR1F_SHIFT), PCF85263ATL_TSR1F_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_ClearTS2Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_FLAGS, (uint8_t)(AlarmDis << PCF85263ATL_TSR2F_SHIFT), PCF85263ATL_TSR2F_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_ClearTS3Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_FLAGS, (uint8_t)(AlarmDis << PCF85263ATL_TSR3F_SHIFT), PCF85263ATL_TSR3F_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_TSInt_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTB_EN, (uint8_t)(AlarmEn << PCF85263ATL_TSRIEB_SHIFT ), PCF85263ATL_TSRIEB_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_TSInt_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTB_EN, (uint8_t)(AlarmDis << PCF85263ATL_TSRIEB_SHIFT ), PCF85263ATL_TSRIEB_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_TSIM(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_PIN_IO, (uint8_t)(en << PCF85263ATL_TSIM_SHIFT ), PCF85263ATL_TSIM_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_InputTSPM(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_PIN_IO, (uint8_t)(Ip << PCF85263ATL_TSPM_SHIFT ), PCF85263ATL_TSPM_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_CheckAlarm1IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pAlarmState){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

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

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*pAlarmState = CtrlF_Reg.b.A1F ;

	return SENSOR_ERROR_NONE;
}


int32_t PCF85263ATL_CheckAlarm2IntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *pAlarmState){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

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

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*pAlarmState = CtrlF_Reg.b.A2F ;

	return SENSOR_ERROR_NONE;
}


int32_t PCF85263ATL_ClearAlarm1Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_FLAGS, (uint8_t)(AlarmDis << PCF85263ATL_A1F_SHIFT), PCF85263ATL_A1F_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_ClearAlarm2Int(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_FLAGS, (uint8_t)(AlarmDis << PCF85263ATL_A2F_SHIFT), PCF85263ATL_A2F_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_A1Int_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTA_EN, (uint8_t)(AlarmEn << PCF85263ATL_A1IEA_SHIFT ), PCF85263ATL_A1IEA_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_A2Int_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTA_EN, (uint8_t)(AlarmEn << PCF85263ATL_A2IEA_SHIFT ), PCF85263ATL_A2IEA_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
}

int32_t PCF85263ATL_EnableAlarm1(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle){

	int32_t status;

	/*! Validate for the correct handle and Alarm time read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*Enable alarm1*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_ALARM_EN, (ENABLE_ALARM1), ENABLE_ALARM1,repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_EnableAlarm2(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle){

	int32_t status;

	/*! Validate for the correct handle and Alarm time read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*Enable alarm2*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_ALARM_EN, (ENABLE_ALARM2), ENABLE_ALARM2, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_DisableAlarm1(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle){

	int32_t status;

	/*! Validate for the correct handle and Alarm time read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*Disable alarm2*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_ALARM_EN, (dis), dis, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_DisableAlarm2(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle){

	int32_t status;

	/*! Validate for the correct handle and Alarm time read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*Disable alarm2*/
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			RTCM_ALARM_EN, (dis), dis, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_PIint_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	uint8_t data = PIEn << PCF85263ATL_PIEA_SHIFT  | PIDis << PCF85263ATL_ILPA_SHIFT;
	uint8_t mask = PCF85263ATL_PIEA_MASK | PCF85263ATL_ILPA_MASK;

	/*! pi Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTA_EN, (uint8_t)(data), mask, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
}

int32_t PCF85263ATL_PIint_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	uint8_t data = PIEn << PCF85263ATL_ILPA_SHIFT  | PIDis << PCF85263ATL_PIEA_SHIFT;
	uint8_t mask = PCF85263ATL_ILPA_MASK | PCF85263ATL_PIEA_MASK;

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_INTA_EN, (uint8_t)(data ), mask, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_SetPI(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetPI PI)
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

	switch(PI)
	{
	case NoPI:  /*! NO PI */
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (NoPI << PCF85263ATL_PI_CTRL_SHIFT ), PCF85263ATL_PI_CTRL_MASK, repeatedStart);
		break;
	case SecPI:  /*! ONCE PER SEC */
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (SecPI << PCF85263ATL_PI_CTRL_SHIFT ), PCF85263ATL_PI_CTRL_MASK, repeatedStart);
		break;
	case MinPI:  /*! ONCE PER MIN */
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (MinPI << PCF85263ATL_PI_CTRL_SHIFT ), PCF85263ATL_PI_CTRL_MASK, repeatedStart);
		break;

	case HrPI:  /*!ONCE PER HOUR */
		status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
				CTRL_FUNCTION, (HrPI << PCF85263ATL_PI_CTRL_SHIFT ), PCF85263ATL_PI_CTRL_MASK, repeatedStart);
		break;

	default:
		break;
	}

	PIcounter = 0;

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_CheckPIIntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *piState){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL) || (piState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*piState = CtrlF_Reg.b.PIF ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_BSO_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_BATTERY, (uint8_t)(BsoEn << PCF85263ATL_BSOFF_SHIFT ), PCF85263ATL_BSOFF_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}
}

int32_t PCF85263ATL_BSO_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_BATTERY, (uint8_t)(BsoDis << PCF85263ATL_BSOFF_SHIFT ), PCF85263ATL_BSOFF_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

}

int32_t PCF85263ATL_CheckBSOIntFlag(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, IntState *bsoState ){

	int32_t status;
	PCF85263ATL_CTRL_FLAGS CtrlF_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL) || (bsoState == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_FLAGS, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*bsoState = CtrlF_Reg.b.BSF ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_ClearBsoInt(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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
			CTRL_FLAGS, (uint8_t)(BsoDis << PCF85263ATL_BSF_SHIFT), PCF85263ATL_BSF_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_BSOint_Enable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTA_EN, (uint8_t)(BsoEn << PCF85263ATL_BSIEA_SHIFT ), PCF85263ATL_BSIEA_MASK, repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_BSOint_Disable(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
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

	/*! A1 Interrupt Enable */
	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTA_EN, (uint8_t)(BsoDis << PCF85263ATL_BSIEA_SHIFT ), PCF85263ATL_BSIEA_MASK,repeatedStart);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;

}

int32_t PCF85263ATL_SetCap(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetCL cl)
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

	/*! A1 Interrupt Enable */
	switch(cl){

	case pf_7: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_OSCILLATOR, (uint8_t)(pf_7 << PCF85263ATL_CL_CTRL_SHIFT ), PCF85263ATL_CL_CTRL_MASK,repeatedStart);
	break;

	case pf_6: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_OSCILLATOR, (uint8_t)(pf_6 << PCF85263ATL_CL_CTRL_SHIFT ), PCF85263ATL_CL_CTRL_MASK,repeatedStart);
	break;

	case pf_12_5: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_OSCILLATOR, (uint8_t)(pf_12_5 << PCF85263ATL_CL_CTRL_SHIFT ), PCF85263ATL_CL_CTRL_MASK,repeatedStart);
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

int32_t PCF85263ATL_SetWDstepSize(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetWDS wds)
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

	/*! A1 Interrupt Enable */
	switch(wds){

	case hz_0_25: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (uint8_t)(hz_0_25 << PCF85263ATL_WDS_SHIFT ), PCF85263ATL_WDS_MASK,repeatedStart);
	break;

	case hz_1: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (uint8_t)(hz_1 << PCF85263ATL_WDS_SHIFT ), PCF85263ATL_WDS_MASK,repeatedStart);
	break;

	case hz_4: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (uint8_t)(hz_4 << PCF85263ATL_WDS_SHIFT ), PCF85263ATL_WDS_MASK,repeatedStart);
	break;

	case hz_16: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (uint8_t)(hz_16 << PCF85263ATL_WDS_SHIFT ), PCF85263ATL_WDS_MASK,repeatedStart);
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

int32_t PCF85263ATL_SetWDcounter(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, int wdr)
{
	int32_t status;
	Mode12h_24h mode12_24;

	/*! Validate for the correct handle and time read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (wdr << PCF85263ATL_WDR_SHIFT), PCF85263ATL_WDR_MASK, repeatedStart);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_GetWDcounter(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, int32_t *counterV){

	int32_t status;
	PCF85263ATL_WD CtrlF_Reg;

	/*! Validate for the correct handle and Alarm status read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Get Alarm flag */
	status = Register_I2C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
			CTRL_WDOG, PCF85263ATL_REG_SIZE_BYTE, (uint8_t *)&CtrlF_Reg);

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}

	*counterV = (CtrlF_Reg.b.WDR) ;

	return SENSOR_ERROR_NONE;
}

int32_t PCF85263ATL_SetWDmode(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle, SetWDM wdm)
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

	/*! A1 Interrupt Enable */
	switch(wdm){

	case Single_shot: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (uint8_t)(Single_shot << PCF85263ATL_WDM_SHIFT ), PCF85263ATL_WDM_MASK, repeatedStart);
	break;

	case Repeat_mode: status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_WDOG, (uint8_t)(Repeat_mode << PCF85263ATL_WDM_SHIFT ), PCF85263ATL_WDM_MASK, repeatedStart);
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

int32_t PCF85263ATL_Reset(PCF85263ATL_i2c_sensorhandle_t *pSensorHandle)
{
	int32_t status;

	/*! Validate for the correct handle and time read variable.*/
	if ((pSensorHandle == NULL))
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*! Check whether sensor handle is initialized before triggering sensor reset.*/
	if (pSensorHandle->isInitialized != true)
	{
		return SENSOR_ERROR_INIT;
	}

	/*! Set 100th Second.*/

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_RESETS, (uint8_t)(SOFTWARE_RESET), MASKING ,repeatedStart);

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_PIN_IO, (uint8_t)(INTA_OP << PCF85263ATL_INTAPM_SHIFT ), PCF85263ATL_INTAPM_MASK, repeatedStart);

	status = Register_I2C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo,pSensorHandle->slaveAddress,
			CTRL_INTA_EN, (uint8_t)(en << PCF85263ATL_ILPA_SHIFT ), PCF85263ATL_ILPA_MASK, repeatedStart);

	PIcounter = 0;

	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_WRITE;
	}

	return SENSOR_ERROR_NONE;
}
