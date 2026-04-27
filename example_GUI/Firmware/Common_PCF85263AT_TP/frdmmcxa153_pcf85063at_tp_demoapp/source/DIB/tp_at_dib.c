/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include <stdlib.h>
#include <string.h>
#include <Driver_I2C.h>
#include "RTE_Device.h"
#include <frdmmcxa153.h>
#include <issdk_hal.h>
#include <tp_at_dib.h>
#include "hardware_init.h"
#include "fsl_debug_console_cmsis.h"

char buf_read_write[256];
uint32_t Mode_Of_Operation;
uint8_t r_Estatus;
extern PCF85063TP_AT_sensorhandle_t PCF85063TP_AT_I2Cdriver;
PCF85063TP_AT_timedata_t Rtc_timeData;
IntState TfState;
int CI = 0;
extern int PIcounter;
extern int CIcounter;
int Estatus;

int PCF85063TP_AT_Handling(parse_vcom_t *vcom_msg){
	uint8_t action = vcom_msg->imsg[0];

	switch(action){

	case(PCF85063TP_AT_init):

		Estatus = PCF85063TP_Initialize(&PCF85063TP_AT_I2Cdriver, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCF85063AT_I2C_ADDR);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_Rtc_Stop(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063TP_AT_rtc_start):

		Estatus = PCF85063TP_AT_Rtc_Start(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063TP_AT_rtc_timer):

		Estatus = PCF85063TP_AT_Check_TimerFlag(&PCF85063TP_AT_I2Cdriver, &TfState);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_GetTime(&PCF85063TP_AT_I2Cdriver, &Rtc_timeData);
		if(Estatus) goto error;

		vcom_msg->osize = 10;
		vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

		vcom_msg->omsg[0] = Rtc_timeData.second;
		vcom_msg->omsg[1] = Rtc_timeData.minutes;
		vcom_msg->omsg[2] = Rtc_timeData.hours;
		vcom_msg->omsg[3] = Rtc_timeData.days;
		vcom_msg->omsg[4] = Rtc_timeData.weekdays;
		vcom_msg->omsg[5] = Rtc_timeData.months;
		vcom_msg->omsg[6] = Rtc_timeData.years;
		vcom_msg->omsg[7] = Rtc_timeData.ampm;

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
		buf_read_write[9] = vcom_msg->omsg[7]; //ampm
		buf_read_write[10] = vcom_msg->omsg[8]; //TFstate
		buf_read_write[11] = vcom_msg->omsg[9]; //CI

		free(vcom_msg->omsg);

		break;

	case(PCF85063TP_AT_rtc_stop):

		Estatus = PCF85063TP_AT_Rtc_Stop(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063TP_AT_set_rtc):


		Rtc_timeData.second = vcom_msg->imsg[1];
		Rtc_timeData.minutes = vcom_msg->imsg[2];
		Rtc_timeData.hours = vcom_msg->imsg[3];
		Rtc_timeData.days = vcom_msg->imsg[4];
		Rtc_timeData.weekdays = vcom_msg->imsg[5];
		Rtc_timeData.months = vcom_msg->imsg[6];
		Rtc_timeData.years = vcom_msg->imsg[7];
		Rtc_timeData.ampm = vcom_msg->imsg[8];

		Estatus = PCF85063TP_AT_SetTime(&PCF85063TP_AT_I2Cdriver, &Rtc_timeData);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063TP_AT_set_HMI):

		Estatus = PCF85063TP_AT_HalfMinInt_Enable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063TP_AT_set_MI):

		Estatus = PCF85063TP_AT_MinInt_Enable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;

		break;

	case(PCF85063TP_AT_clear_TF):

		Estatus = PCF85063TP_AT_MinInt_Disable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_HalfMinInt_Disable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_Clear_TimerFlag(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063TP_AT_set_Offset):

		Estatus = PCF85063TP_AT_CI_Disable(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

		Estatus = PCF85063TP_AT_CI_Enable(&PCF85063TP_AT_I2Cdriver);
//		CI = 1;
		if(Estatus) goto error;

		int OffsetValue = vcom_msg->imsg[1];
		int mode = vcom_msg->imsg[2];

		Estatus = PCF85063TP_AT_SetOffset(&PCF85063TP_AT_I2Cdriver, OffsetValue);
		if(Estatus) goto error;

		if(mode == 0){
			Estatus = PCF85063TP_AT_NormalOffsetMode(&PCF85063TP_AT_I2Cdriver);
		}else{
			Estatus = PCF85063TP_AT_CourseOffsetMode(&PCF85063TP_AT_I2Cdriver);
		}

		CI = 1;
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063TP_AT_clear_CI):

		Estatus = PCF85063TP_AT_CI_Disable(&PCF85063TP_AT_I2Cdriver);
		CI = 0;
		CIcounter = 0;
		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063TP_AT_set_LC):

		int cap = vcom_msg->imsg[1];

		if(cap) Estatus = PCF85063TP_AT_CapSel_12(&PCF85063TP_AT_I2Cdriver);
		else Estatus = PCF85063TP_AT_CapSel_7(&PCF85063TP_AT_I2Cdriver);

		if(Estatus) goto error;

		/*No error*/
		goto No_Error;
		break;

	case(PCF85063TP_AT_reset):

		Estatus = PCF85063TP_AT_SwRst(&PCF85063TP_AT_I2Cdriver);
		if(Estatus) goto error;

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
