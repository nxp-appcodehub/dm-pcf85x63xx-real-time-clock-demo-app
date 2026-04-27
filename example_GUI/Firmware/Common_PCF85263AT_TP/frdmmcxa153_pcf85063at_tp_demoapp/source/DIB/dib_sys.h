/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef DIB_DIB_SYS_H_
#define DIB_DIB_SYS_H_

#include "pcf85063tp_at_drv.h"
#include "pcf85063at_drv.h"

void SYS_Handling(parse_vcom_t *vcom_msg);

#define SYS_REQ_RESET 0

#endif /* DIB_DIB_SYS_H_ */
