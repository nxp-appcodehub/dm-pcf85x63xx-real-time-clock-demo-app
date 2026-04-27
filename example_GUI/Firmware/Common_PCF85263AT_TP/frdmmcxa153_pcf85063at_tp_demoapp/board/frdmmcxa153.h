/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/**
 * @file frdmMCXA153.h
 * @brief The frdmMCXA153.h file defines GPIO pin mappings for frdmMCXA153 board
 */

#ifndef FRDM_MCXA153_H_
#define FRDM_MCXA153_H_

#include <board.h>
//#include <RTE_Device.h>
#include <pin_mux.h>
#include <fsl_gpio_cmsis.h>
#include <clock_config.h>

//Alert Pin GPIO
#define GPIO_INTA 1u
#define GPIO_INTB 4u

// I2C_S1: Pin mapping and driver information for default I2C brought to shield
#define I2C_S1_SCL_PIN      D19
#define I2C_S1_SDA_PIN      D18
#define I2C_S1_DRIVER       Driver_I2C0
#define I2C_S1_DEVICE_INDEX I2C0_INDEX
#define I2C_S1_SIGNAL_EVENT I2C0_SignalEvent_t

// I3C_S1: Pin mapping and driver information for default I3C brought to shield
#define I3C_S1_SCL_PIN      D19
#define I3C_S1_SDA_PIN      D18
#define I3C_S1_DRIVER       Driver_I3C
#define I3C_S1_DEVICE_INDEX I3C_INDEX
#define I3C_S1_SIGNAL_EVENT I3C_SignalEvent_t

// UART: Driver information for default UART to communicate with HOST PC.
#define HOST_S_DRIVER       Driver_USART0
#define HOST_S_SIGNAL_EVENT HOST_SignalEvent_t
#define HOST_B_DRIVER       Driver_USART1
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

/* @brief dummy arguement to Power Mode Wait Wrapper. */
#define SMC NULL
#define I2C0 LPI2C0

/* @brief Kinetis style Wrapper API for Power Mode Wait (Wait for Interrupt). */
status_t SMC_SetPowerModeWait(void *arg);
/* @brief Kinetis style Wrapper API for Power Mode VLPR (Wait for Interrupt). */
status_t SMC_SetPowerModeVlpr(void *arg);
/* @brief Kinetis style Wrapper API for handling all Clock related configurations. */
void BOARD_BootClockRUN(void);
#endif /* FRDM_MCXA153_H_ */
