/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*  Standard C Included Files */
#include <string.h>
#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "board.h"
#include "RTE_Device.h"
#include "stdio.h"
#include "frdmmcxn947.h"
#include "systick_utils.h"
#include "hardware_init.h"

/*  SDK Included Files */
#include "fsl_debug_console_cmsis.h"
#include "fsl_i3c.h"
#include "app.h"
#include "issdk_hal.h"
#include "fsl_gpio_cmsis.h"

#include "Driver_I2C.h"
#include "Driver_GPIO.h"

#include "fsl_lpuart_cmsis.h" 
#include "Driver_USART.h" 

#include "pcf85063tp_at_drv.h"
#include "pcf85063at_drv.h"
#include "at_dib.h"
#include <tp_at_dib.h>
#include "main.h"
#include "app.h"
#include "dib_sys.h"

config_params_sensor_t config_params_sensor0;
#define VALID_HEADER "*#*"   
#define VALID_FOOTER "^&@"	 
static IOStates_t uartCaptureState=STATE_IDLE; 
static int pktcount= 0; 
unsigned char proc_buffer[256]; 
extern char buf_read_write[256]; 

int proc_data_flag = 0; 
int interrupt_wait = 1; 
static char headerbytes[3] = {0}; 
static char footerbytes[3] = {0}; 
volatile bool rxBufferEmpty           = true; 
volatile bool txBufferFull            = false; 
volatile bool txOnGoing               = false; 
volatile bool rxOnGoing               = false; 

ARM_DRIVER_I2C *I2Cdrv = &I2C_S_DRIVER;

PCF85063TP_AT_sensorhandle_t PCF85063TP_AT_I2Cdriver;

volatile bool gPCF85063ATIntFlag = false;
bool is_I3C = false;

extern registerwritelist_t struct_Software_Reset[];

int CIcounter = 0;
int PIcounter = 0;
int PulseCounter = 0;
extern IntState TfState;
extern int CI;
extern int TPflag;
//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------
void PCF85063AT_INTB_ISR(void)
{
	if(CI == 1 && TPflag == 0){
		CIcounter ++;
	}

	if(TPflag == 1){
		PulseCounter++;
	}

	GPIO_GpioClearInterruptFlags(GPIO0, 1U << ALERT_GPIO_PIN_1);

	SDK_ISR_EXIT_BARRIER;
}

int processReceivedPacket(unsigned char rx_byte)
{
	/*
	 * Header Byte buffering
	 * */
	headerbytes[0]=headerbytes[1];
	headerbytes[1]=headerbytes[2];
	headerbytes[2]=rx_byte;
	/*
	 * Footer Byte buffering
	 * */
	footerbytes[0]=footerbytes[1];
	footerbytes[1]=footerbytes[2];
	footerbytes[2]=rx_byte;
	/*
	 * Header Comparison
	 * */
	if(strncmp(headerbytes,VALID_HEADER,3)==0)
	{
		uartCaptureState=STATE_HEADER;

	}
	/*
	 * Footer Comparison
	 * */
	if(strncmp(footerbytes,VALID_FOOTER,3)==0)
	{
		uartCaptureState=STATE_FOOTER;
	}
	switch(uartCaptureState)
	{
	case STATE_IDLE:
		break;
	case STATE_HEADER:
		pktcount=0;
		memset(proc_buffer,0,256);
		uartCaptureState=STATE_DATA;
		break;
	case STATE_DATA:
		proc_buffer[pktcount]=rx_byte;
		pktcount++;
		uartCaptureState=STATE_DATA;
		break;
	case STATE_FOOTER:
		proc_data_flag = 1;
		proc_buffer[pktcount-2] = '\0';
		uartCaptureState=STATE_IDLE;
		break;
	}
	return 0;
}


/*! -----------------------------------------------------------------------
 *  @brief       This is the The main function implementation.
 *  @details     This function invokes board initializes routines, then then brings up the sensor and
 *               finally enters an endless loop to continuously read available samples.
 *  @param[in]   void This is no input parameter.
 *  @return      void  There is no return value.
 *  @constraints None
 *  @reeentrant  No
 *  -----------------------------------------------------------------------*/
int main(void)
{
	int blen;
	uint8_t *imsg; 
	uint8_t *omsg; 
	parse_vcom_t vcom_msg; 
	vcom_msg.isize = 0; 
	vcom_msg.osize=0; 
	vcom_msg.imsg=imsg; 
	vcom_msg.omsg=omsg; 

	extern IntState piState;
#if RTE_I2C2_DMA_EN
	/*  Enable DMA clock. */
	CLOCK_EnableClock(EXAMPLE_LPI2C_DMA_CLOCK);
	edma_config_t edmaConfig = {0};
	EDMA_GetDefaultConfig(&edmaConfig);
	EDMA_Init(EXAMPLE_LPI2C_DMA_BASEADDR, &edmaConfig);
#endif

	RESET_PeripheralReset(kDMA0_RST_SHIFT_RSTn);
	RESET_PeripheralReset(kPORT4_RST_SHIFT_RSTn);
	BOARD_SystickEnable();
	BOARD_InitHardware();


	while(1){

				if(proc_data_flag == 0)
				{
					char data = 0;

					rxOnGoing = true;
					DEMO_USART.Receive(&data, 1);
					while(rxOnGoing);

					processReceivedPacket(data);
				}
				else{
					vcom_msg.imsg = malloc(proc_buffer[0]);
					vcom_msg.isize = proc_buffer[0];
					vcom_msg.itype = proc_buffer[1];
					memcpy(vcom_msg.imsg, proc_buffer + 2, proc_buffer[0]);
							//to           from              no. of bytes

					switch(vcom_msg.itype){

					case(PCF85063AT):
						PCF85063AT_Handling(&vcom_msg);
						break;
					case(PCF85063TP_AT):
						PCF85063TP_AT_Handling(&vcom_msg);
						break;
					case(SYS_REQ):
						SYS_Handling(&vcom_msg);
							break;
					}

					free(vcom_msg.imsg);

					char uart_tx_buffer[256];

					uart_tx_buffer[0] = '*';
					uart_tx_buffer[1] = '#';
					uart_tx_buffer[2] = '*';

					blen = buf_read_write[0]+2;

					memcpy(uart_tx_buffer + 3, buf_read_write, blen);

					uart_tx_buffer[3 + 0 + blen] = '^';
					uart_tx_buffer[3 + 1 + blen] = '&';
					uart_tx_buffer[3 + 2 + blen] = '@';

					txOnGoing = true;
					DEMO_USART.Send(uart_tx_buffer, blen + 6);
					while(txOnGoing);

					proc_data_flag = 0;
					interrupt_wait = 0;

					memset(proc_buffer, 0, sizeof(proc_buffer));
					memset(buf_read_write, 0, sizeof(buf_read_write));
				}
		   }
	}
