/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef DIB_H_

#define DIB_H_

#include "pcf85263atl_swm_i2c_drv.h"

void PCF85263ATL_Handling(parse_vcom_t *vcom_msg);

#define pcf85263atl_init 0
#define pcf85263atl_rtc_start 1
#define pcf85263atl_rtc_timer 2
#define pcf85263atl_rtc_stop 3
#define pcf85263atl_set_rtc 4
#define pcf85263atl_set_alarm1 5
#define pcf85263atl_set_alarm2 6
#define pcf85263atl_check_alarm1 7
#define pcf85263atl_check_alarm2 8
#define pcf85263atl_clear_alarm1 9
#define pcf85263atl_clear_alarm2 10
#define pcf85263atl_set_PI 11
#define pcf85263atl_set_TS 12
#define pcf85263atl_get_TS 13
#define pcf85263atl_clear_TS 14
#define pcf85263atl_set_BSO 15
#define pcf85263atl_set_LC 16
#define pcf85263atl_set_WD 17
#define pcf85263atl_read_WD 18
#define pcf85263atl_reset 19
#define pcf85263atl_ReadAllReg 20

#endif /* DIB_H_ */
