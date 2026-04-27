/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*! File: frdm_stbi_PCF85263ATL_shield.h
* @brief The frdm_stbi_PCF85263ATL_shield.h file declares arduino pin mapping for frdm_stbi_PCF85263ATL_shield expansion board.
*/

#ifndef _FRDM_STBI_PCF85263ATL_SHIELD_H_
#define _FRDM_STBI_PCF85263ATL_SHIELD_H_

/* The shield name */
#define SHIELD_NAME "FRDM-PCF85263ATL"

/* PCF85263ATL Sensor Information*/
#define PCF85263ATL_I2C_ADDR   0x51

#define PCF85263ATL_INTA_IRQ      	GPIO3_IRQn
#define PCF85263ATL_INTA_ISR      	GPIO3_IRQHandler

#define PCF85263ATL_INTB_IRQ      	GPIO2_IRQn
#define PCF85263ATL_INTB_ISR      	GPIO2_IRQHandler

#define EXAMPLE_LPI2C_DMA_BASEADDR DMA0
#define EXAMPLE_LPI2C_DMA_CLOCK    kCLOCK_GateDMA

#endif /* _FRDM_STBI_PCF85263ATL_SHIELD_H_ */
