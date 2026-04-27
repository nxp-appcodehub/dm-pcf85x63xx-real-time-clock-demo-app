/*
* Copyright 2026 NXP
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef FSL_I3C_CMSIS_H_
#define FSL_I3C_CMSIS_H_

#include "fsl_common.h"
#include "../CMSIS_driver/Include/DRIVER_I3C.h"
#include "RTE_Device.h"
#include "fsl_i3c.h"
#include "fsl_clock.h"


#if defined(LPI2C2) && defined(RTE_I3C) && RTE_I3C
extern ARM_DRIVER_I3C Driver_I3C;
#endif

extern ARM_DRIVER_I3C Driver_I3C;

/* I3C Driver state flags */
#define I3C_FLAG_UNINIT (0UL)
#define I3C_FLAG_INIT   (1UL << 0)
#define I3C_FLAG_POWER  (1UL << 1)

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define EXAMPLE_MASTER                  I3C1
#define EXAMPLE_I2C_BAUDRATE            100000
#define EXAMPLE_I3C_OD_BAUDRATE         625000
#define EXAMPLE_I3C_PP_BAUDRATE         1250000
#define I3C_MASTER_CLOCK_FREQUENCY      CLOCK_GetI3cClkFreq(1U)

#define WAIT_TIME                       100000
#define EXAMPLE_I3C_HDR_SUPPORT         0
#define EXAMPLE_USE_SETDASA_ASSIGN_ADDR 1
#ifndef I3C_MASTER_SLAVE_ADDR_7BIT
#define I3C_MASTER_SLAVE_ADDR_7BIT 0x1EU
#endif
#ifndef I3C_DATA_LENGTH
#define I3C_DATA_LENGTH 2U
#endif
#ifndef EXAMPLE_I3C_HDR_SUPPORT
#define EXAMPLE_I3C_HDR_SUPPORT 0
#endif

#define CCC_RSTDAA  0x06U
#define CCC_SETDASA 0x87U
#define CCC_SETNEWDA 0x88U
#define CCC_DIRECT_ENEC 0x80U
#define CCC_DIRECT_DISEC 0x81U
#define CCC_DIRECT_GETPID 0x8DU
#define CCC_DIRECT_GETBCR 0x8EU
#define CCC_DIRECT_GETDCR 0x8FU
#define CCC_DIRECT_GETSTATUS 0x90U

#endif /* FSL_I3C_CMSIS_H_ */
