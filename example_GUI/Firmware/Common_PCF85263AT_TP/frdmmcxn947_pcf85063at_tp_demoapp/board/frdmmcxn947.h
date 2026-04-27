/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/**
 * @file frdmmcxn947.h
 * @brief The frdmmcxn947.h file defines GPIO pin mappings for frdmmcxn947 board
 */
/*******************************************************************************
 * Definitions
 ******************************************************************************/

//-----------------------------------------------------------------------
// Macros
//-----------------------------------------------------------------------

#ifndef FRDM_MCXN947_H_
#define FRDM_MCXN947_H_

/* @brief dummy arguement to Power Mode Wait Wrapper. */
#define SMC NULL
#define I2C2 LPI2C2

#include "board.h"
#include "fsl_lpi2c_cmsis.h"
#include "fsl_i3c_cmsis.h"
#include "fsl_gpio_cmsis.h"
#include "register_io_i2c.h"

//Alert Pin GPIO
#define GPIO_INTA 6u
#define GPIO_INTB 29u

// I2C_S1: Pin mapping and driver information for default I2C brought to shield

#define I2C_S1_DRIVER       Driver_I2C2
#define I2C_S1_DEVICE_INDEX I2C2_INDEX
#define I2C_S1_SIGNAL_EVENT	I2C2_SignalEvent_t

#define I3C_S1_DRIVER       Driver_I3C
#define I3C_S1_DEVICE_INDEX I3C_INDEX
#define I3C_S1_SIGNAL_EVENT I3C_SignalEvent_t

// UART: Driver information for default UART to communicate with HOST PC.
#define HOST_S_DRIVER       Driver_USART4
#define HOST_S_SIGNAL_EVENT HOST_SignalEvent_t
#define HOST_B_DRIVER       Driver_USART4
#define HOST_B_SIGNAL_EVENT HOST_SignalEvent_t

/* @brief  Ask use input to resume after specified samples have been processed. */
#define ASK_USER_TO_RESUME(x)                                                          \
    static bool askResume            = true;                                           \
    static uint16_t samplesToProcess = x - 1;                                          \
    if (askResume && !samplesToProcess--)                                              \
    {                                                                                  \
        PRINTF("\r\n Specified samples processed, press any key to continue... \r\n"); \
        GETCHAR();                                                                     \
        askResume = false;                                                             \
    }

/* @brief Kinetis style Wrapper API for Power Mode Wait (Wait for Interrupt). */
status_t SMC_SetPowerModeWait(void *arg);
/* @brief Kinetis style Wrapper API for Power Mode VLPR (Wait for Interrupt). */
status_t SMC_SetPowerModeVlpr(void *arg);
/* @brief Kinetis style Wrapper API for handling all Clock related configurations. */
void BOARD_BootClockRUN(void);
#endif /* FRDM_MCXA153_H_ */
