/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef _APP_H_
#define _APP_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*${macro:start}*/

#define ALERT_GPIO_INTERFACE       Driver_GPIO_PORT2

#define ALERT_GPIO_INTERFACE_1     Driver_GPIO_PORT3

#define ALERT_GPIO_PIN             GPIO_INTA
#define ALERT_GPIO_PIN_1           GPIO_INTB

/*${macro:end}*/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*${prototype:start}*/
void BOARD_InitHardware(void);
/*${prototype:end}*/

#endif /* _APP_H_ */
