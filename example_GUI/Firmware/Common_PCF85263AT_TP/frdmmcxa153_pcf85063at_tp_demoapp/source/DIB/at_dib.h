/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef AT_DIB_H_

#define AT_DIB_H_

#include "pcf85063at_drv.h"
#include "pcf85063tp_at_drv.h"

int PCF85063AT_Handling(parse_vcom_t *vcom_msg);

#define PCF85063AT_init 0
#define PCF85063AT_rtc_timer 1
#define PCF85063AT_set_AI 2
#define PCF85063AT_clear_AIF 3
#define PCF85063AT_set_Timer 4
#define PCF85063AT_Disable_Timer 5
#define PCF85063AT_Disable_TimerINT 6
#define PCF85063AT_ReadAllReg 7

#endif /* AT_DIB_H_ */
