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
#include "hardware_init.h"
#include "dib.h"
#include "fsl_debug_console_cmsis.h"

char buf_read_write[256];
uint32_t Mode_Of_Operation;
uint8_t r_Estatus;
extern PCF85263ATL_i2c_sensorhandle_t PCF85263ATL_I2Cdriver;
pcf85263atl_CounterTimedata_t Counter_timeData;
pcf85263atl_SWalarm1data_t SW_alarm1Data;
pcf85263atl_SWalarm2data_t SW_alarm2Data;
pcf85263atl_SWtimestamp_t SW_tsData;
pcf85263atl_timedata_t Rtc_timeData;
pcf85263atl_alarm1data_t Rtc_alarm1Data;
pcf85263atl_alarm2data_t Rtc_alarm2Data;
pcf85263atl_timestamp_t Rtc_tsData;
RtcRegBuff rtcRegList;
CommonRegSet CommonReg;
IntState intstateA1;
IntState intstateA2;
IntState piState;
IntState Ts1State;
IntState Ts2State;
IntState Ts3State;
IntState bsoState;
TsNum num;
extern int PIcounter;
int Estatus;
const registerreadlist_t RtcRegList[]= {{.readFrom =RTCM_100THS , .numBytes = 17}, __END_READ_DATA__};
//const registerreadlist_t CommonRegList[]= {{.readFrom =RTCM_TS_MODE , .numBytes = 13}, __END_READ_DATA__};

void PCF85263ATL_Handling(parse_vcom_t *vcom_msg){
	uint8_t action = vcom_msg->imsg[0];

	switch(action){

	case(pcf85263atl_init):

		Mode_Of_Operation = vcom_msg->imsg[1];
		Estatus = PCF85263ATL_Initialize(&PCF85263ATL_I2Cdriver, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCF85263ATL_I2C_ADDR);


		if(Mode_Of_Operation == 0){
			Estatus += PCF85263ATL_RTCmodeEn(&PCF85263ATL_I2Cdriver);
			Estatus += PCF85263ATL_TimerStop(&PCF85263ATL_I2Cdriver);
		}
		else{
			Estatus += PCF85263ATL_SWmodeEn(&PCF85263ATL_I2Cdriver);

			Counter_timeData.second_100th = 0;
			Counter_timeData.second = 0;
			Counter_timeData.minutes = 0;
			Counter_timeData.hoursxxxx00 = 0;
			Counter_timeData.hoursxx00xx = 0;
			Counter_timeData.hours00xxxx = 0;

			Estatus += PCF85263ATL_SwSetTime(&PCF85263ATL_I2Cdriver, &Counter_timeData);
			Estatus += PCF85263ATL_TimerStop(&PCF85263ATL_I2Cdriver);
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;
		break;

	case(pcf85263atl_rtc_start):

		Estatus = PCF85263ATL_TimerStart(&PCF85263ATL_I2Cdriver);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_rtc_timer):

			Estatus =  PCF85263ATL_CheckAlarm1IntFlag(&PCF85263ATL_I2Cdriver, &intstateA1);
			Estatus += PCF85263ATL_CheckAlarm2IntFlag(&PCF85263ATL_I2Cdriver, &intstateA2);
			Estatus += PCF85263ATL_CheckPIIntFlag(&PCF85263ATL_I2Cdriver, &piState);
			Estatus += PCF85263ATL_CheckBSOIntFlag(&PCF85263ATL_I2Cdriver, &bsoState);
			int32_t counterV;
			Estatus += PCF85263ATL_GetWDcounter(&PCF85263ATL_I2Cdriver, &counterV);
			Estatus += PCF85263ATL_CheckTS1IntFlag(&PCF85263ATL_I2Cdriver, &Ts1State);
			Estatus += PCF85263ATL_CheckTS2IntFlag(&PCF85263ATL_I2Cdriver, &Ts2State);
			Estatus += PCF85263ATL_CheckTS3IntFlag(&PCF85263ATL_I2Cdriver, &Ts3State);

			if(Mode_Of_Operation == 0){

				Estatus += PCF85263ATL_GetTime(&PCF85263ATL_I2Cdriver, &Rtc_timeData);

				vcom_msg->osize = 18;
				vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

				vcom_msg->omsg[0] = Rtc_timeData.second_100th;
				vcom_msg->omsg[1] = Rtc_timeData.second;
				vcom_msg->omsg[2] = Rtc_timeData.minutes;
				vcom_msg->omsg[3] = Rtc_timeData.hours;
				vcom_msg->omsg[4] = Rtc_timeData.days;
				vcom_msg->omsg[5] = Rtc_timeData.weekdays;
				vcom_msg->omsg[6] = Rtc_timeData.months;
				vcom_msg->omsg[7] = Rtc_timeData.years;

				if(intstateA1 == 0x01){
					vcom_msg->omsg[8] = 1;
				}
				else{
					vcom_msg->omsg[8] = 0;
				}

				if(intstateA2 == 0x01){
					vcom_msg->omsg[9] = 1;
				}
				else{
					vcom_msg->omsg[9] = 0;
				}

				if(piState == 0x01){
					vcom_msg->omsg[10] = PIcounter;
				}
				else{
					vcom_msg->omsg[10] = 0;
				}

				if(bsoState == 0x01){
					vcom_msg->omsg[11] = 1;
				}
				else{
					vcom_msg->omsg[11] = 0;
				}

				vcom_msg->omsg[12] = counterV;

				if(Ts1State == 0x01){
					vcom_msg->omsg[13] = 1;
				}
				else{
					vcom_msg->omsg[13] = 0;
				}

				if(Ts2State == 0x01){
					vcom_msg->omsg[14] = 1;
				}
				else{
					vcom_msg->omsg[14] = 0;
				}

				if(Ts3State == 0x01){
					vcom_msg->omsg[15] = 1;
				}
				else{
					vcom_msg->omsg[15] = 0;
				}
				vcom_msg->omsg[16] = Estatus;
				vcom_msg->omsg[17] = Rtc_timeData.ampm;

				vcom_msg->otype = 1;

				buf_read_write[0] = vcom_msg->osize;
				buf_read_write[1] = vcom_msg->otype;
				buf_read_write[2] = vcom_msg->omsg[0]; // hrs
				buf_read_write[3] = vcom_msg->omsg[1]; // min
				buf_read_write[4] = vcom_msg->omsg[2]; // sec
				buf_read_write[5] = vcom_msg->omsg[3]; // 100th sec
				buf_read_write[6] = vcom_msg->omsg[4]; // weekday
				buf_read_write[7] = vcom_msg->omsg[5]; // days
				buf_read_write[8] = vcom_msg->omsg[6]; // months
				buf_read_write[9] = vcom_msg->omsg[7]; // years
				buf_read_write[10] = vcom_msg->omsg[8]; //alarm1
				buf_read_write[11] = vcom_msg->omsg[9]; //alarm1
				buf_read_write[12] = vcom_msg->omsg[10]; //pi
				buf_read_write[13] = vcom_msg->omsg[11]; //bso
				buf_read_write[14] = vcom_msg->omsg[12]; //wdc
				buf_read_write[15] = vcom_msg->omsg[13]; //ts1
				buf_read_write[16] = vcom_msg->omsg[14]; //ts2
				buf_read_write[17] = vcom_msg->omsg[15]; //ts3
				buf_read_write[18] = vcom_msg->omsg[16]; //error
				buf_read_write[19] = vcom_msg->omsg[17]; //am/pm
			}

			else{

				Estatus += PCF85263ATL_SwGetTime(&PCF85263ATL_I2Cdriver, &Counter_timeData);

				vcom_msg->osize = 15;
				vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

				vcom_msg->omsg[0] = Counter_timeData.second_100th;
				vcom_msg->omsg[1] = Counter_timeData.second;
				vcom_msg->omsg[2] = Counter_timeData.minutes;
				vcom_msg->omsg[3] = Counter_timeData.hoursxxxx00;
				vcom_msg->omsg[4] = Counter_timeData.hoursxx00xx;
				vcom_msg->omsg[5] = Counter_timeData.hours00xxxx;

				vcom_msg->otype = 1;

				buf_read_write[0] = vcom_msg->osize;
				buf_read_write[1] = vcom_msg->otype;
				buf_read_write[2] = vcom_msg->omsg[0]; // 100th sec
				buf_read_write[3] = vcom_msg->omsg[1]; // sec
				buf_read_write[4] = vcom_msg->omsg[2]; // min
				buf_read_write[5] = vcom_msg->omsg[3]; // hrs
				buf_read_write[6] = vcom_msg->omsg[4]; // hrs
				buf_read_write[7] = vcom_msg->omsg[5]; // hrs

				if(intstateA1 == 0x01){
					vcom_msg->omsg[6] = 1;
				}
				else{
					vcom_msg->omsg[6] = 0;
				}

				if(intstateA2 == 0x01){
					vcom_msg->omsg[7] = 1;
				}
				else{
					vcom_msg->omsg[7] = 0;
				}

				if(piState == 0x01){
					vcom_msg->omsg[8] = PIcounter;
				}
				else{
					vcom_msg->omsg[8] = 0;
				}

				if(bsoState == 0x01){
					vcom_msg->omsg[9] = 1;
				}
				else{
					vcom_msg->omsg[9] = 0;
				}

				vcom_msg->omsg[10] = counterV;

				if(Ts1State == 0x01){
					vcom_msg->omsg[11] = 1;
				}
				else{
					vcom_msg->omsg[11] = 0;
				}

				if(Ts2State == 0x01){
					vcom_msg->omsg[12] = 1;
				}
				else{
					vcom_msg->omsg[12] = 0;
				}

				if(Ts3State == 0x01){
					vcom_msg->omsg[13] = 1;
				}
				else{
					vcom_msg->omsg[13] = 0;
				}

				vcom_msg->omsg[14] = Estatus;

				buf_read_write[8] = vcom_msg->omsg[6]; // alrm1
				buf_read_write[9] = vcom_msg->omsg[7]; // alarm2
				buf_read_write[10] = vcom_msg->omsg[8]; //pi
				buf_read_write[11] = vcom_msg->omsg[9]; //bso
				buf_read_write[12] = vcom_msg->omsg[10]; //wdt
				buf_read_write[13] = vcom_msg->omsg[11]; //ts1
				buf_read_write[14] = vcom_msg->omsg[12]; //ts2
				buf_read_write[15] = vcom_msg->omsg[13]; //ts3
				buf_read_write[16] = vcom_msg->omsg[14]; //error

			}

		free(vcom_msg->omsg);

		break;

	case(pcf85263atl_rtc_stop):

		Estatus = PCF85263ATL_TimerStop(&PCF85263ATL_I2Cdriver);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;
		break;

	case(pcf85263atl_set_rtc):

		if(Mode_Of_Operation == 0){

			Rtc_timeData.second_100th = vcom_msg->imsg[1];
			Rtc_timeData.second = vcom_msg->imsg[2];
			Rtc_timeData.minutes = vcom_msg->imsg[3];
			Rtc_timeData.hours = vcom_msg->imsg[4];
			Rtc_timeData.days = vcom_msg->imsg[5];
			Rtc_timeData.weekdays = vcom_msg->imsg[6];
			Rtc_timeData.months = vcom_msg->imsg[7];
			Rtc_timeData.years = vcom_msg->imsg[8];
			Rtc_timeData.ampm = vcom_msg->imsg[9];

			Estatus = PCF85263ATL_SetTime(&PCF85263ATL_I2Cdriver, &Rtc_timeData);
		}
		else{

			Counter_timeData.second_100th = vcom_msg->imsg[1];
			Counter_timeData.second = vcom_msg->imsg[2];
			Counter_timeData.minutes = vcom_msg->imsg[3];
			Counter_timeData.hoursxxxx00 = vcom_msg->imsg[4];
			Counter_timeData.hoursxx00xx = vcom_msg->imsg[5];
			Counter_timeData.hours00xxxx = vcom_msg->imsg[6];

			Estatus = PCF85263ATL_SwSetTime(&PCF85263ATL_I2Cdriver, &Counter_timeData);
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_set_alarm1):

		if(Mode_Of_Operation == 0){

			Rtc_alarm1Data.second = vcom_msg->imsg[1];
			Rtc_alarm1Data.minutes = vcom_msg->imsg[2];
			Rtc_alarm1Data.hours = vcom_msg->imsg[3];
			Rtc_alarm1Data.days = vcom_msg->imsg[4];
			Rtc_alarm1Data.months = vcom_msg->imsg[5];
			Rtc_alarm1Data.ampm = vcom_msg->imsg[6];

			Estatus = PCF85263ATL_SetAlarm1Time(&PCF85263ATL_I2Cdriver, &Rtc_alarm1Data);
		}
		else{

			SW_alarm1Data.second = vcom_msg->imsg[1];
			SW_alarm1Data.minutes = vcom_msg->imsg[2];
			SW_alarm1Data.hoursxxxx00 = vcom_msg->imsg[3];
			SW_alarm1Data.hoursxx00xx = vcom_msg->imsg[4];
			SW_alarm1Data.hours00xxxx = vcom_msg->imsg[5];

			Estatus = PCF85263ATL_SwSetAlarm1Time(&PCF85263ATL_I2Cdriver, &SW_alarm1Data);
		}

		Estatus += PCF85263ATL_A1Int_Enable(&PCF85263ATL_I2Cdriver);
		Estatus += PCF85263ATL_EnableAlarm1(&PCF85263ATL_I2Cdriver);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_set_alarm2):

		if(Mode_Of_Operation == 0){

			Rtc_alarm2Data.minutes = vcom_msg->imsg[1];
			Rtc_alarm2Data.hours = vcom_msg->imsg[2];
			Rtc_alarm2Data.weekdays = vcom_msg->imsg[3];
			Rtc_alarm2Data.ampm = vcom_msg->imsg[4];

			Estatus = PCF85263ATL_SetAlarm2Time(&PCF85263ATL_I2Cdriver, &Rtc_alarm2Data);
		}

		else{
			SW_alarm2Data.minutes = vcom_msg->imsg[1];
			SW_alarm2Data.hoursxxxx00 = vcom_msg->imsg[2];
			SW_alarm2Data.hoursxx00xx = vcom_msg->imsg[3];

			Estatus = PCF85263ATL_SwSetAlarm2Time(&PCF85263ATL_I2Cdriver, &SW_alarm2Data);
		}

		Estatus += PCF85263ATL_A2Int_Enable(&PCF85263ATL_I2Cdriver);
		Estatus += PCF85263ATL_EnableAlarm2(&PCF85263ATL_I2Cdriver);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_check_alarm1):

		PCF85263ATL_CheckAlarm1IntFlag(&PCF85263ATL_I2Cdriver, &intstateA1);

		if(intstateA1 == 0x01){
			vcom_msg->omsg = (uint8_t*)malloc(1*sizeof(uint8_t));
			vcom_msg->omsg[0] = 1;
			vcom_msg->osize = 1;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			free(vcom_msg->omsg);
		}

			break;

	case(pcf85263atl_check_alarm2):
		PCF85263ATL_CheckAlarm2IntFlag(&PCF85263ATL_I2Cdriver, &intstateA2);

		if(intstateA2 == 0x01){
			vcom_msg->omsg = (uint8_t*)malloc(1*sizeof(uint8_t));
			vcom_msg->omsg[0] = 1;
			vcom_msg->osize = 1;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];

			free(vcom_msg->omsg);
		}
		break;

	case(pcf85263atl_clear_alarm1):

		Estatus = PCF85263ATL_ClearAlarm1Int(&PCF85263ATL_I2Cdriver);
		Estatus += PCF85263ATL_DisableAlarm1(&PCF85263ATL_I2Cdriver);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_clear_alarm2):

		Estatus = PCF85263ATL_ClearAlarm2Int(&PCF85263ATL_I2Cdriver);
		Estatus += PCF85263ATL_DisableAlarm2(&PCF85263ATL_I2Cdriver);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_set_PI):

		SetPI pi = vcom_msg->imsg[1];

		Estatus = PCF85263ATL_SetPI(&PCF85263ATL_I2Cdriver, pi);

		if(pi == 0){
			Estatus += PCF85263ATL_PIint_Disable(&PCF85263ATL_I2Cdriver);
		}
		else{
			Estatus += PCF85263ATL_PIint_Enable(&PCF85263ATL_I2Cdriver);
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;
		break;

	case(pcf85263atl_set_TS):

		num = vcom_msg->imsg[1];
		Estatus = PCF85263ATL_TSInt_Enable(&PCF85263ATL_I2Cdriver);

		if(num == 1){
			Ts1OnOff onoff = vcom_msg->imsg[2];

			if(onoff == 0){
				Estatus += PCF85263ATL_TimeStamp_Off(&PCF85263ATL_I2Cdriver , 1);
			}
			else{
				Estatus += PCF85263ATL_TimeStamp1_On(&PCF85263ATL_I2Cdriver, onoff);
			}
		}

		if(num == 2){

			Ts2OnOff onoff = vcom_msg->imsg[2];

			if(onoff == 0){
				Estatus += PCF85263ATL_TimeStamp_Off(&PCF85263ATL_I2Cdriver , 2);
			}
			else{
				Estatus += PCF85263ATL_TimeStamp2_On(&PCF85263ATL_I2Cdriver, onoff);
			}
		}

		if(num == 3){

			Ts3OnOff onoff = vcom_msg->imsg[2];

			if(onoff == 0){
				Estatus += PCF85263ATL_TimeStamp_Off(&PCF85263ATL_I2Cdriver , 3);
			}
			else{
				Estatus += PCF85263ATL_TimeStamp3_On(&PCF85263ATL_I2Cdriver, onoff);
			}
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_get_TS):

		Estatus = PCF85263ATL_TSIM(&PCF85263ATL_I2Cdriver);
		Estatus += PCF85263ATL_InputTSPM(&PCF85263ATL_I2Cdriver);

		if(Mode_Of_Operation == 0){

			if(num == 1){
				Estatus += PCF85263ATL_GetTs(&PCF85263ATL_I2Cdriver, 1, &Rtc_tsData);
				Estatus += PCF85263ATL_CheckTS1IntFlag(&PCF85263ATL_I2Cdriver, &Ts1State);
			}
			if(num == 2){
				Estatus += PCF85263ATL_GetTs(&PCF85263ATL_I2Cdriver, 2, &Rtc_tsData);
				Estatus += PCF85263ATL_CheckTS2IntFlag(&PCF85263ATL_I2Cdriver, &Ts2State);
			}
			if(num == 3){
				Estatus += PCF85263ATL_GetTs(&PCF85263ATL_I2Cdriver, 3, &Rtc_tsData);
				Estatus += PCF85263ATL_CheckTS3IntFlag(&PCF85263ATL_I2Cdriver, &Ts3State);
			}

			vcom_msg->osize = 10;
			vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

			vcom_msg->omsg[0] = Rtc_tsData.second;
			vcom_msg->omsg[1] = Rtc_tsData.minutes;
			vcom_msg->omsg[2] = Rtc_tsData.hours;
			vcom_msg->omsg[3] = Rtc_tsData.days;
			vcom_msg->omsg[4] = Rtc_tsData.months;
			vcom_msg->omsg[5] = Rtc_tsData.years;

			if(Ts1State == 0x01)
				vcom_msg->omsg[6] = 1;
			else
				vcom_msg->omsg[6] = 0;

			if(Ts2State == 0x01)
				vcom_msg->omsg[7] = 1;
			else
				vcom_msg->omsg[7] = 0;

			if(Ts3State == 0x01)
				vcom_msg->omsg[8] = 1;
			else
				vcom_msg->omsg[8] = 0;

			vcom_msg->omsg[9] = Estatus;

			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0]; // sec
			buf_read_write[3] = vcom_msg->omsg[1]; // min
			buf_read_write[4] = vcom_msg->omsg[2]; // hrs
			buf_read_write[5] = vcom_msg->omsg[3]; // days
			buf_read_write[6] = vcom_msg->omsg[4]; // months
			buf_read_write[7] = vcom_msg->omsg[5]; // yrs
			buf_read_write[8] = vcom_msg->omsg[6]; // tsf1
			buf_read_write[9] = vcom_msg->omsg[7]; // tsf2
			buf_read_write[10] = vcom_msg->omsg[8]; //tsf3
			buf_read_write[11] = vcom_msg->omsg[9]; //error
		}

		else{

			if(num == 1){
				Estatus += PCF85263ATL_SwGetTs(&PCF85263ATL_I2Cdriver, 1, &SW_tsData);
				Estatus += PCF85263ATL_CheckTS1IntFlag(&PCF85263ATL_I2Cdriver, &Ts1State);
			}
			if(num == 2){
				Estatus += PCF85263ATL_SwGetTs(&PCF85263ATL_I2Cdriver, 2, &SW_tsData);
				Estatus += PCF85263ATL_CheckTS2IntFlag(&PCF85263ATL_I2Cdriver, &Ts2State);
			}
			if(num == 3){
				Estatus += PCF85263ATL_SwGetTs(&PCF85263ATL_I2Cdriver, 3, &SW_tsData);
				Estatus += PCF85263ATL_CheckTS3IntFlag(&PCF85263ATL_I2Cdriver, &Ts3State);
			}

			vcom_msg->osize = 9;
			vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

			vcom_msg->omsg[0] = SW_tsData.second;
			vcom_msg->omsg[1] = SW_tsData.minutes;
			vcom_msg->omsg[2] = SW_tsData.hoursxxxx00;
			vcom_msg->omsg[3] = SW_tsData.hoursxx00xx;
			vcom_msg->omsg[4] = SW_tsData.hours00xxxx;

			if(Ts1State == 0x01)
				vcom_msg->omsg[5] = 1;
			else
				vcom_msg->omsg[5] = 0;

			if(Ts2State == 0x01)
				vcom_msg->omsg[6] = 1;
			else
				vcom_msg->omsg[6] = 0;

			if(Ts3State == 0x01)
				vcom_msg->omsg[7] = 1;
			else
				vcom_msg->omsg[7] = 0;

			vcom_msg->omsg[8] = Estatus;

			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0]; // sec
			buf_read_write[3] = vcom_msg->omsg[1]; // min
			buf_read_write[4] = vcom_msg->omsg[2]; // hrs
			buf_read_write[5] = vcom_msg->omsg[3]; // hrs
			buf_read_write[6] = vcom_msg->omsg[4]; // hrs
			buf_read_write[7] = vcom_msg->omsg[5]; // tsf1
			buf_read_write[8] = vcom_msg->omsg[6]; // tsf2
			buf_read_write[9] = vcom_msg->omsg[7]; // tsf3
			buf_read_write[10] = vcom_msg->omsg[8]; // error
		}

		free(vcom_msg->omsg);

		break;

	case(pcf85263atl_clear_TS):

		num = vcom_msg->imsg[1];

		if(num ==1){
			Estatus = PCF85263ATL_ClearTS1Int(&PCF85263ATL_I2Cdriver);
		}
		if(num ==2){
			Estatus = PCF85263ATL_ClearTS2Int(&PCF85263ATL_I2Cdriver);
		}
		if(num ==3){
			Estatus = PCF85263ATL_ClearTS3Int(&PCF85263ATL_I2Cdriver);
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_set_BSO):

		int endis = vcom_msg->imsg[1];

		if(endis == 1){
			Estatus = PCF85263ATL_BSOint_Enable(&PCF85263ATL_I2Cdriver);
			Estatus +=  PCF85263ATL_BSO_Enable(&PCF85263ATL_I2Cdriver);
		}else{
			Estatus = PCF85263ATL_BSOint_Disable(&PCF85263ATL_I2Cdriver);
			Estatus += PCF85263ATL_BSO_Disable(&PCF85263ATL_I2Cdriver);
			Estatus += PCF85263ATL_ClearBsoInt(&PCF85263ATL_I2Cdriver);
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;
		break;

	case(pcf85263atl_set_LC):

		SetCL cap = vcom_msg->imsg[1];

		Estatus = PCF85263ATL_SetCap(&PCF85263ATL_I2Cdriver, cap);
		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_set_WD):

		int counterValue = vcom_msg->imsg[1];
		SetWDS wds = vcom_msg->imsg[2];
		SetWDM wdm = vcom_msg->imsg[3];


		Estatus = PCF85263ATL_SetWDstepSize(&PCF85263ATL_I2Cdriver, wds);
		Estatus += PCF85263ATL_SetWDmode(&PCF85263ATL_I2Cdriver, wdm);
		Estatus += PCF85263ATL_SetWDcounter(&PCF85263ATL_I2Cdriver, counterValue);

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_read_WD):

		Estatus = PCF85263ATL_GetWDcounter(&PCF85263ATL_I2Cdriver, &counterV);

		vcom_msg->osize = 2;
		vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

		vcom_msg->omsg[0] = counterV;
		vcom_msg->omsg[1] = Estatus;
		vcom_msg->otype = 1;

		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = vcom_msg->omsg[0]; // wd
		buf_read_write[3] = vcom_msg->omsg[1]; // error

		free(vcom_msg->omsg);

		break;

	case(pcf85263atl_reset):

		Estatus = PCF85263ATL_Reset(&PCF85263ATL_I2Cdriver);

		if(Mode_Of_Operation == 1){

			Estatus += PCF85263ATL_SWmodeEn(&PCF85263ATL_I2Cdriver);

			Counter_timeData.second_100th = 0;
			Counter_timeData.second = 0;
			Counter_timeData.minutes = 0;
			Counter_timeData.hoursxxxx00 = 0;
			Counter_timeData.hoursxx00xx = 0;
			Counter_timeData.hours00xxxx = 0;

			Estatus += PCF85263ATL_SwSetTime(&PCF85263ATL_I2Cdriver, &Counter_timeData);
		}

		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = Estatus;

		break;

	case(pcf85263atl_ReadAllReg):

		if(Mode_Of_Operation == 0){
			Estatus = PCF85263ATL_AllRegRead(&PCF85263ATL_I2Cdriver, (const registerreadlist_t *) &RtcRegList, &rtcRegList);

			vcom_msg->osize = 49;
			vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

			vcom_msg->omsg[0] = (rtcRegList.RTCM_100THS);
			vcom_msg->omsg[1] = BcdToDecimal(rtcRegList.RTCM_SECS & PCF85263ATL_SECONDS_MASK);
			vcom_msg->omsg[2] = BcdToDecimal(rtcRegList.RTCM_MINUTES & PCF85263ATL_MINUTES_MASK) ;
			vcom_msg->omsg[3] = rtcRegList.RTCM_HOURS;
			vcom_msg->omsg[4] = rtcRegList.RTCM_DAYS;
			vcom_msg->omsg[5] = rtcRegList.RTCM_WEEKDAYS;
			vcom_msg->omsg[6] = rtcRegList.RTCM_MONTHS;
			vcom_msg->omsg[7] = rtcRegList.RTCM_YEARS;
			vcom_msg->omsg[8] = BcdToDecimal(rtcRegList.RTCM_SECOND_ALM1& PCF85263ATL_SECOND_ALARM1_MASK);
			vcom_msg->omsg[9] = BcdToDecimal(rtcRegList.RTCM_MINUTE_ALM1& PCF85263ATL_MINUTES_ALARM1_MASK);
			vcom_msg->omsg[10] = BcdToDecimal(rtcRegList.RTCM_HOUR_ALM1);
			vcom_msg->omsg[11] = BcdToDecimal(rtcRegList.RTCM_DAY_ALM1& PCF85263ATL_DAY_ALARM1_MASK);
			vcom_msg->omsg[12] = BcdToDecimal(rtcRegList.RTCM_MONTH_ALM1& PCF85263ATL_MONTHS_ALARM1_MASK);
			vcom_msg->omsg[13] = BcdToDecimal(rtcRegList.RTCM_MINUTE_ALM2& PCF85263ATL_MINUTES_ALARM2_MASK);
			vcom_msg->omsg[14] = rtcRegList.RTCM_HOUR_ALM2;
			vcom_msg->omsg[15] = BcdToDecimal(rtcRegList.RTCM_WEEKDAY_ALM2& PCF85263ATL_WEEKDAY_ALARM2_MASK);
			vcom_msg->omsg[16] = rtcRegList.RTCM_ALARM_EN;

			Estatus += PCF85263ATL_GetTs(&PCF85263ATL_I2Cdriver, 1, &Rtc_tsData);
			vcom_msg->omsg[17] = Rtc_tsData.second;
			vcom_msg->omsg[18] = Rtc_tsData.minutes;
			vcom_msg->omsg[19] = Rtc_tsData.hours;
			vcom_msg->omsg[20] = Rtc_tsData.days;
			vcom_msg->omsg[21] = Rtc_tsData.months;
			vcom_msg->omsg[22] = Rtc_tsData.years;

			Estatus += PCF85263ATL_GetTs(&PCF85263ATL_I2Cdriver, 2, &Rtc_tsData);

			vcom_msg->omsg[23] = Rtc_tsData.second;
			vcom_msg->omsg[24] = Rtc_tsData.minutes;
			vcom_msg->omsg[25] = Rtc_tsData.hours;
			vcom_msg->omsg[26] = Rtc_tsData.days;
			vcom_msg->omsg[27] = Rtc_tsData.months;
			vcom_msg->omsg[28] = Rtc_tsData.years;

			Estatus += PCF85263ATL_GetTs(&PCF85263ATL_I2Cdriver, 3, &Rtc_tsData);

			vcom_msg->omsg[29] = Rtc_tsData.second;
			vcom_msg->omsg[30] = Rtc_tsData.minutes;
			vcom_msg->omsg[31] = Rtc_tsData.hours;
			vcom_msg->omsg[32] = Rtc_tsData.days;
			vcom_msg->omsg[33] = Rtc_tsData.months;
			vcom_msg->omsg[34] = Rtc_tsData.years;

			Estatus += PCF85263ATL_AllCommonRegRead(&PCF85263ATL_I2Cdriver, &CommonReg);

			vcom_msg->omsg[35] = CommonReg.TS_MODE;
			vcom_msg->omsg[36] = CommonReg.CTRL_OFFSET;
			vcom_msg->omsg[37] = CommonReg.CTRL_OSCILLATOR;
			vcom_msg->omsg[38] = CommonReg.CTRL_BATTERY;
			vcom_msg->omsg[39] = CommonReg.CTRL_PIN_IO;
			vcom_msg->omsg[40] = CommonReg.CTRL_FUNCTION;
			vcom_msg->omsg[41] = CommonReg.CTRL_INTA_EN;
			vcom_msg->omsg[42] = CommonReg.CTRL_INTB_EN;
			vcom_msg->omsg[43] = CommonReg.CTRL_FLAGS;
			vcom_msg->omsg[44] = CommonReg.CTRL_RAMBYTE;
			vcom_msg->omsg[45] = CommonReg.CTRL_WDOG;
			vcom_msg->omsg[46] = CommonReg.CTRL_STOP_EN;
			vcom_msg->omsg[47] = CommonReg.CTRL_RESETS;
			vcom_msg->omsg[48] = Estatus;

			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;

			for(int i =0;i<49;i++){
				buf_read_write[i+2] = vcom_msg->omsg[i];
			}

		}
		else{
			Estatus = PCF85263ATL_SwGetTime(&PCF85263ATL_I2Cdriver, &Counter_timeData);

			vcom_msg->osize = 43;
			vcom_msg->omsg = (uint8_t*)malloc(vcom_msg->osize * sizeof(uint8_t));

			vcom_msg->omsg[0] = Counter_timeData.second_100th;
			vcom_msg->omsg[1] = Counter_timeData.second;
			vcom_msg->omsg[2] = Counter_timeData.minutes;
			vcom_msg->omsg[3] = Counter_timeData.hoursxxxx00;
			vcom_msg->omsg[4] = Counter_timeData.hoursxx00xx;
			vcom_msg->omsg[5] = Counter_timeData.hours00xxxx;

			Estatus += PCF85263ATL_SwGetAlarm1Time(&PCF85263ATL_I2Cdriver, &SW_alarm1Data );
			vcom_msg->omsg[6] = SW_alarm1Data.second;
			vcom_msg->omsg[7] = SW_alarm1Data.minutes;
			vcom_msg->omsg[8] = SW_alarm1Data.hoursxxxx00;
			vcom_msg->omsg[9] = SW_alarm1Data.hoursxx00xx;
			vcom_msg->omsg[10] = SW_alarm1Data.hours00xxxx;

			Estatus += PCF85263ATL_SwGetAlarm2Time(&PCF85263ATL_I2Cdriver, &SW_alarm2Data );
			vcom_msg->omsg[11] = SW_alarm2Data.minutes;
			vcom_msg->omsg[12] = SW_alarm2Data.hoursxxxx00;
			vcom_msg->omsg[13] = SW_alarm2Data.hoursxx00xx;

			Estatus += PCF85263ATL_SwGetTs(&PCF85263ATL_I2Cdriver, 1, &SW_tsData);
			vcom_msg->omsg[14] = SW_tsData.second;
			vcom_msg->omsg[15] = SW_tsData.minutes;
			vcom_msg->omsg[16] = SW_tsData.hoursxxxx00;
			vcom_msg->omsg[17] = SW_tsData.hoursxx00xx;
			vcom_msg->omsg[18] = SW_tsData.hours00xxxx;

			Estatus += PCF85263ATL_SwGetTs(&PCF85263ATL_I2Cdriver, 2, &SW_tsData);
			vcom_msg->omsg[19] = SW_tsData.second;
			vcom_msg->omsg[20] = SW_tsData.minutes;
			vcom_msg->omsg[21] = SW_tsData.hoursxxxx00;
			vcom_msg->omsg[22] = SW_tsData.hoursxx00xx;
			vcom_msg->omsg[23] = SW_tsData.hours00xxxx;

			Estatus += PCF85263ATL_SwGetTs(&PCF85263ATL_I2Cdriver, 3, &SW_tsData);
			vcom_msg->omsg[24] = SW_tsData.second;
			vcom_msg->omsg[25] = SW_tsData.minutes;
			vcom_msg->omsg[26] = SW_tsData.hoursxxxx00;
			vcom_msg->omsg[27] = SW_tsData.hoursxx00xx;
			vcom_msg->omsg[28] = SW_tsData.hours00xxxx;

			Estatus += PCF85263ATL_AllCommonRegRead(&PCF85263ATL_I2Cdriver, &CommonReg);

			vcom_msg->omsg[29] = CommonReg.TS_MODE;
			vcom_msg->omsg[30] = CommonReg.CTRL_OFFSET;
			vcom_msg->omsg[31] = CommonReg.CTRL_OSCILLATOR;
			vcom_msg->omsg[32] = CommonReg.CTRL_BATTERY;
			vcom_msg->omsg[33] = CommonReg.CTRL_PIN_IO;
			vcom_msg->omsg[34] = CommonReg.CTRL_FUNCTION;
			vcom_msg->omsg[35] = CommonReg.CTRL_INTA_EN;
			vcom_msg->omsg[36] = CommonReg.CTRL_INTB_EN;
			vcom_msg->omsg[37] = CommonReg.CTRL_FLAGS;
			vcom_msg->omsg[38] = CommonReg.CTRL_RAMBYTE;
			vcom_msg->omsg[39] = CommonReg.CTRL_WDOG;
			vcom_msg->omsg[40] = CommonReg.CTRL_STOP_EN;
			vcom_msg->omsg[41] = CommonReg.CTRL_RESETS;
			vcom_msg->omsg[42] = Estatus;

			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;

			for(int i =0;i<43;i++){
				buf_read_write[i+2] = vcom_msg->omsg[i];
			}
		}

		free(vcom_msg->omsg);
		break;

	}

}
