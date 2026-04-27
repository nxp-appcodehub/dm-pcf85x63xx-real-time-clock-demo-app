/*
 * Copyright 2026 NXP
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _RTE_DEVICE_H
#define _RTE_DEVICE_H

extern void LPI2C0_InitPins();
extern void LPI2C0_DeinitPins();

extern void LPI3C_InitPins();
extern void LPI3C_DeinitPins();

extern void LPUART0_InitPins();
extern void LPUART0_InitPins_deinit();

/* Driver name mapping. */
/* User needs to provide the implementation of GPIO set up pins for the enabled GPI instance. */
#define RTE_GPIO_PORT2        1
//
//#define RTE_GPIO2_IRQ_HANDLER GPIO2_IRQHandler
//#define RTE_GPIO2_IRQ         GPIO2_IRQn

#define RTE_GPIO_PORT3        1

//#define RTE_GPIO3_IRQ_HANDLER GPIO3_IRQHandler
//#define RTE_GPIO3_IRQ         GPIO3_IRQn

/* Driver name mapping. */
/* User needs to provide the implementation of LPI2CX_GetFreq/LPI2CX_InitPins/LPI2CX_DeinitPins for the enabled LPI2C
 * instance. */
#define RTE_I2C0        1
#define RTE_I2C0_DMA_EN 0

/* LPI2C configuration. */
#define RTE_I2C0_PIN_INIT        LPI2C0_InitPins
#define RTE_I2C0_PIN_DEINIT      LPI2C0_DeinitPins
#define RTE_I2C0_DMA_TX_CH       2U
#define RTE_I2C0_DMA_TX_PERI_SEL kDma0RequestLPI2C0Tx
#define RTE_I2C0_DMA_TX_DMA_BASE DMA0
#define RTE_I2C0_DMA_RX_CH       3U
#define RTE_I2C0_DMA_RX_PERI_SEL kDma0RequestLPI2C0Rx
#define RTE_I2C0_DMA_RX_DMA_BASE DMA0

/*LP13C configuration*/
#define RTE_I3C_PIN_INIT        LPI3C_InitPins
#define RTE_I3C_PIN_DEINIT      LPI3C_DeinitPins

/* Driver name mapping. */
/* User needs to provide the implementation of LPUARTX_GetFreq/LPUARTX_InitPins/LPUARTX_DeinitPins for the enabled
 * LPUART instance. */
#define RTE_USART0        1
#define RTE_USART0_DMA_EN 0

/* UART configuration. */
#define RTE_USART0_PIN_INIT        LPUART0_InitPins
#define RTE_USART0_PIN_DEINIT      LPUART0_InitPins_deinit
#define RTE_USART0_DMA_TX_CH       0
#define RTE_USART0_DMA_TX_PERI_SEL (uint16_t) kDma0RequestLPUART0Tx
#define RTE_USART0_DMA_TX_DMA_BASE DMA0
#define RTE_USART0_DMA_RX_CH       1
#define RTE_USART0_DMA_RX_PERI_SEL (uint16_t) kDma0RequestLPUART0Rx
#define RTE_USART0_DMA_RX_DMA_BASE DMA0

#endif /* _RTE_DEVICE_H */
