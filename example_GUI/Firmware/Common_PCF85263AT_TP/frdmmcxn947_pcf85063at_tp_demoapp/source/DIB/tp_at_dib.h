/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef TP_DIB_H_

#define TP_DIB_H_

#include "pcf85063tp_at_drv.h"

int PCF85063TP_AT_Handling(parse_vcom_t *vcom_msg);

#define PCF85063TP_AT_init 0
#define PCF85063TP_AT_rtc_start 1
#define PCF85063TP_AT_rtc_timer 2
#define PCF85063TP_AT_rtc_stop 3
#define PCF85063TP_AT_set_rtc 4
#define PCF85063TP_AT_set_HMI 5
#define PCF85063TP_AT_set_MI 6
#define PCF85063TP_AT_clear_TF 7
#define PCF85063TP_AT_set_Offset 8
#define PCF85063TP_AT_clear_CI 9
#define PCF85063TP_AT_set_LC 10
#define PCF85063TP_AT_reset 11
#define PCF85063TP_AT_ReadAllReg 12

#endif /* TP_DIB_H_ */
