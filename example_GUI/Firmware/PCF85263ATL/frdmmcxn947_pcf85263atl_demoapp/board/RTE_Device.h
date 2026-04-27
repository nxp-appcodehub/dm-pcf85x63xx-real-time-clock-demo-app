/*
 * Copyright 2026 NXP
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _RTE_DEVICE_H
#define _RTE_DEVICE_H

extern void LPI2C2_InitPins();
extern void LPI2C2_DeinitPins();

extern void LPI3C_InitPins();
extern void LPI3C_DeinitPins();

extern void LPUART4_InitPins();
extern void LPUART4_DeinitPins();

/* Driver name mapping. */
/* User needs to provide the implementation of GPIO set up pins for the enabled GPI instance. */
#define RTE_GPIO_PORT0 1
#define RTE_GPIO_PORT2 1

/* Driver name mapping. */
/* User needs to provide the implementation of LPI2CX_GetFreq/LPI2CX_InitPins/LPI2CX_DeinitPins for the enabled LPI2C
 * instance. */
#define RTE_USART4		1

#define RTE_I2C2        1
#define RTE_I2C2_DMA_EN 0

#define RTE_I3C			1
#define RTE_I3C_DMA_EN	0

/* LPI2C configuration. */
#define RTE_I2C2_PIN_INIT        LPI2C2_InitPins
#define RTE_I2C2_PIN_DEINIT      LPI2C2_DeinitPins
#define RTE_I2C2_DMA_TX_CH       2
#define RTE_I2C2_DMA_TX_PERI_SEL (uint16_t) kDma0RequestMuxLpFlexcomm2Tx
#define RTE_I2C2_DMA_TX_DMA_BASE DMA0
#define RTE_I2C2_DMA_RX_CH       3
#define RTE_I2C2_DMA_RX_PERI_SEL (uint16_t) kDma0RequestMuxLpFlexcomm2Rx
#define RTE_I2C2_DMA_RX_DMA_BASE DMA0

/* I3C configuration. */
#define RTE_I3C_PIN_INIT        LPI3C_InitPins
#define RTE_I3C_PIN_DEINIT      LPI3C_DeinitPins
#define RTE_I3C_DMA_TX_CH       0
#define RTE_I3C_DMA_TX_PERI_SEL (uint16_t) kDma0RequestMuxLpFlexcomm2Tx
#define RTE_I3C_DMA_TX_DMA_BASE DMA0
#define RTE_I3C_DMA_RX_CH       1
#define RTE_I3C_DMA_RX_PERI_SEL (uint16_t) kDma0RequestMuxLpFlexcomm2Rx
#define RTE_I3C_DMA_RX_DMA_BASE DMA0


/* UART configuration. */
#define RTE_USART4_PIN_INIT        LPUART4_InitPins
#define RTE_USART4_PIN_DEINIT      LPUART4_DeinitPins
#define RTE_USART4_DMA_TX_CH       0
#define RTE_USART4_DMA_TX_PERI_SEL (uint16_t) kDma0RequestLPUART0Tx
#define RTE_USART4_DMA_TX_DMA_BASE DMA0
#define RTE_USART4_DMA_RX_CH       1
#define RTE_USART4_DMA_RX_PERI_SEL (uint16_t) kDma0RequestLPUART0Rx
#define RTE_USART4_DMA_RX_DMA_BASE DMA0

#endif /* _RTE_DEVICE_H */
