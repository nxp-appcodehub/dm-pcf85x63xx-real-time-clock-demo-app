/*
 * Copyright 2022, 2024, 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*! File: frdm_stbi_pcF85063at_shield.h
* @brief The frdm_stbi_pcF85063at_shield.h file declares arduino pin mapping for frdm_stbi_pcf85063at_shield expansion board.
*/

#ifndef _FRDM_PCF85063AT_SHIELD_H_
#define _FRDM_PCF85063AT_SHIELD_H_

/* The shield name */
#define SHIELD_NAME "FRDM-PCF85063AT"

// PCF85063AT RTC Information

#define PCF85063AT_I2C_ADDR 0x51
#define PCF85063TP_I2C_ADDR 0x51

#define PCF85063AT_INTA_IRQ      	GPIO3_IRQn
#define PCF85063AT_INTA_ISR      	GPIO3_IRQHandler

#define PCF85063AT_INTB_IRQ      	GPIO2_IRQn
#define PCF85063AT_INTB_ISR      	GPIO2_IRQHandler

#define EXAMPLE_LPI2C_DMA_BASEADDR DMA0
#define EXAMPLE_LPI2C_DMA_CLOCK    kCLOCK_GateDMA

#endif /* _FRDM_PCF85063AT_SHIELD_H_ */
