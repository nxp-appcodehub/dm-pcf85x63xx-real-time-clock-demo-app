/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include <at_dib.h>
#include <stdlib.h>
#include <string.h>
#include <Driver_I2C.h>
#include "RTE_Device.h"
#include <frdmmcxn947.h>
#include <issdk_hal.h>
#include <tp_at_dib.h>
#include "hardware_init.h"
#include "fsl_debug_console_cmsis.h"

extern char buf_read_write[256];

extern PCF85063TP_AT_sensorhandle_t PCF85063TP_AT_I2Cdriver;
PCF85063TP_AT_timedata_t Rtc_ATtimeData;
PCF85063AT_alarmdata_t Rtc_alarmData;
extern IntState TfState;
IntState AIFstate;
extern int CI;
int TPflag = 0;
extern int PIcounter;
extern int CIcounter;
extern int PulseCounter;
extern int Estatus;

int PCF85063AT_Handling(parse_vcom_t *vcom_msg){
	uint8_t action = vcom_msg->imsg[0];

	switch(action){

	case(PCF85063AT_init):

		Estatus = PCF85063AT_Initialize(&PCF85063TP_AT_I2Cdriver, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCF85063AT_I2C_ADDR);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_Rtc_Stop(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;

		break;


	case(PCF85063AT_rtc_timer):

		Estatus = PCF85063TP_AT_Check_TimerFlag(&PCF85063TP_AT_I2Cdriver, &TfState);
		if(Estatus) goto error;

		Estatus = PCF85063AT_Check_AlarmIntFlag(&PCF85063TP_AT_I2Cdriver, &AIFstate);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_GetTime(&PCF85063TP_AT_I2Cdriver, &Rtc_ATtimeData);
		if(Estatus) goto error;

		vcom_msg->osize = 12;
		vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

		vcom_msg->omsg[0] = Rtc_ATtimeData.second;
		vcom_msg->omsg[1] = Rtc_ATtimeData.minutes;
		vcom_msg->omsg[2] = Rtc_ATtimeData.hours;
		vcom_msg->omsg[3] = Rtc_ATtimeData.days;
		vcom_msg->omsg[4] = Rtc_ATtimeData.weekdays;
		vcom_msg->omsg[5] = Rtc_ATtimeData.months;
		vcom_msg->omsg[6] = Rtc_ATtimeData.years;
		vcom_msg->omsg[7] = Rtc_ATtimeData.ampm;

		if(TfState == 0x01){
			vcom_msg->omsg[8] = 1;
		}
		else{
			vcom_msg->omsg[8] = 0;
		}

		if(CI == 1){

			vcom_msg->omsg[9] = CIcounter;
		}
		else{
			vcom_msg->omsg[9] = 0;
		}

		if(TPflag == 1){
			vcom_msg->omsg[10] = PulseCounter;
		}
		else{
			vcom_msg->omsg[10] = 0;
		}

		if(AIFstate == 1){
			vcom_msg->omsg[11] = 1;
		}
		else{
			vcom_msg->omsg[11] = 0;
		}

		vcom_msg->otype = 1;

		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = vcom_msg->omsg[0]; // sec
		buf_read_write[3] = vcom_msg->omsg[1]; // min
		buf_read_write[4] = vcom_msg->omsg[2]; // hrs
		buf_read_write[5] = vcom_msg->omsg[3]; // days
		buf_read_write[6] = vcom_msg->omsg[4]; // weekday
		buf_read_write[7] = vcom_msg->omsg[5]; // months
		buf_read_write[8] = vcom_msg->omsg[6]; // years
		buf_read_write[9] = vcom_msg->omsg[7]; // ampm
		buf_read_write[10] = vcom_msg->omsg[8]; //TfState_AT
		buf_read_write[11] = vcom_msg->omsg[9]; //CI_AT
		buf_read_write[12] = vcom_msg->omsg[10]; //TPflag
		buf_read_write[13] = vcom_msg->omsg[11]; //AIflag

		free(vcom_msg->omsg);

		break;


	case(PCF85063AT_set_AI):

		Rtc_alarmData.second = vcom_msg->imsg[1];
		Rtc_alarmData.minutes = vcom_msg->imsg[2];
		Rtc_alarmData.hours = vcom_msg->imsg[3];
		Rtc_alarmData.days = vcom_msg->imsg[4];
		Rtc_alarmData.weekdays = vcom_msg->imsg[5];
		Rtc_alarmData.ampm = vcom_msg->imsg[6];

		Estatus = PCF85063AT_SetAlarmTime(&PCF85063TP_AT_I2Cdriver, &Rtc_alarmData);
		if(Estatus) goto error;
		Estatus = PCF85063AT_AlarmInt_Enable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063AT_clear_AIF):

		Estatus = PCF85063AT_Clear_AlarmIntFlag(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;
		Estatus = PCF85063AT_AlarmInt_Disable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063AT_set_Timer):

		Estatus = PCF85063AT_TimerInt_Enable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		TPflag = 1;

		Estatus = PCF85063AT_Timer_Enable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		int32_t tcf = vcom_msg->imsg[1];
		int32_t ctv = vcom_msg->imsg[2];
		int TimerMode = vcom_msg->imsg[3];

		Estatus = PCF85063AT_SetTimerClockFreq(&PCF85063TP_AT_I2Cdriver, tcf);
		if(Estatus) goto error;
		Estatus = PCF85063AT_CountdownTimerValue(&PCF85063TP_AT_I2Cdriver, ctv);
		if(Estatus) goto error;

		if(TimerMode == 0){
			Estatus = PCF85063AT_TImode_Enable(&PCF85063TP_AT_I2Cdriver);
			if(Estatus) goto error;
		}
		else{
			Estatus = PCF85063AT_TPmode_Enable(&PCF85063TP_AT_I2Cdriver);
			if(Estatus) goto error;
		}

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063AT_Disable_Timer):

		int Mode = vcom_msg->imsg[1];

		if(Mode == 0){

			Estatus = PCF85063TP_AT_Clear_TimerFlag(&PCF85063TP_AT_I2Cdriver);
			if(Estatus) goto error;

		}
		else{
			Estatus = PCF85063AT_TimerInt_Disable(&PCF85063TP_AT_I2Cdriver);
			if(Estatus) goto error;

			Estatus = PCF85063AT_Timer_Disable(&PCF85063TP_AT_I2Cdriver);
			if(Estatus) goto error;

			Estatus = PCF85063TP_AT_Clear_TimerFlag(&PCF85063TP_AT_I2Cdriver);
			if(Estatus) goto error;

			TPflag = 0;
			PulseCounter = 0;
		}

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063AT_Disable_TimerINT):

		Estatus = PCF85063AT_TimerInt_Disable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		Estatus = PCF85063AT_Timer_Disable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_Clear_TimerFlag(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		TPflag = 0;
		PulseCounter = 0;

		/*No error*/
		goto No_Error;

		break;

	}
	return 0;

error:
	vcom_msg->osize = 1;
	vcom_msg->otype = 1;
	buf_read_write[0] = vcom_msg->osize;
	buf_read_write[1] = vcom_msg->otype;
	buf_read_write[2] = Estatus;
	return -1;

No_Error:
	vcom_msg->osize = 1;
	vcom_msg->otype = 1;
	buf_read_write[0] = vcom_msg->osize;
	buf_read_write[1] = vcom_msg->otype;
	buf_read_write[2] = 0;
}
