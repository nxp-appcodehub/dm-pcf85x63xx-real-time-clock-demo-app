/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/**
 * @file PCF85263ATL.h
 * @brief This file contains the PCF85263ATL Temperature Sensor register definitions, access macros etc
 */
#ifndef PCF85263ATL_H_
#define PCF85263ATL_H_
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
/* ISSDK Includes */
#include "register_io_i2c.h"

/**
 * @brief The PCF85263ATL Register Definition types
 */
/**
 **
 **  @brief The PCF85263ATL Sensor Internal Register Map.
 */

/*!
 * @brief This defines the sensor specific information for I2C.
 */
typedef struct
{
    registerDeviceInfo_t deviceInfo; /*!< I2C device context. */
    ARM_DRIVER_I2C *pCommDrv;        /*!< Pointer to the i2c driver. */
    bool isInitialized;              /*!< whether sensor is intialized or not.*/
    uint16_t slaveAddress;           /*!< slave address.*/
} PCF85263ATL_i2c_sensorhandle_t;


typedef enum
{
	STATE_IDLE,
	STATE_HEADER,
	STATE_DATA,
	STATE_FOOTER,
}IOStates_t;

/*! @brief This structure defines the input and output message via UART*/

typedef struct parse_vcom_t
{
	uint32_t isize;
	uint32_t osize;
	uint8_t *imsg;
	uint8_t *omsg;
	uint8_t itype;
	uint8_t otype;
}parse_vcom_t;


typedef struct
{
	uint8_t sensor_mode;
	uint8_t latch_mode;
	uint8_t conversion_rate;
	float tLOW;
	float tHIGH;
}config_params_sensor_t;

typedef enum STOP_CTRL{

	RTC_start = 0,
	RTC_stop = 1,

}stop_ctrl;

typedef enum TS_STATE{

	TSL_high = 0,
	TSL_low = 1,

}ts_state;

typedef enum STOPM_FUNC_CTRL{

	stop_cntrl = 0,
	stop_ts_cntrl = 1,

}stopm_func_ctrl;

typedef enum RTCM_FUNC_CTRL{

	RTC_mode = 0,
	STOPWATCH_mode = 1,

}rtcm_func_ctrl;

/*--------------------------------
 ** Enum: IntState
 ** @brief: store Interrupt state
 ** ------------------------------*/
typedef enum INTSTATE
{
	nointOccurred = 0x00,    /* No Interrupt Occurred */
	intOccurred = 0x01,      /* Interrupt Occurred */
}IntState;

typedef enum{
	/*
	 * Date/Time registers
	 */
	RTCM_100THS    =   0x00, //dec- 0
	RTCM_SECS      =   0x01,
	RTCM_MINUTES   =   0x02,
	RTCM_HOURS     =   0x03,
	RTCM_DAYS      =   0x04,
	RTCM_WEEKDAYS  =   0x05,
	RTCM_MONTHS    =   0x06,
	RTCM_YEARS     =   0x07,

	/*
	* Alarm registers
	*/
	RTCM_SECOND_ALM1 = 0x08,
	RTCM_MINUTE_ALM1 = 0x09,
	RTCM_HOUR_ALM1   =  0x0a,
	RTCM_DAY_ALM1    =  0x0b,
	RTCM_MONTH_ALM1  =  0x0c,
	RTCM_MINUTE_ALM2 = 0x0d,
	RTCM_HOUR_ALM2   = 0x0e,
	RTCM_WEEKDAY_ALM2= 0x0f,
	RTCM_ALARM_EN    = 0x10,

	 /*
	 * Time stamp registers
	 */
	 RTCM_TIMESTAMP1 =  0x11, //dec - 17
	 RTCM_TIMESTAMP2 =  0x17,
	 RTCM_TIMESTAMP3 =  0x1d,
	 RTCM_TS_MODE    =  0x23,

	 /*
	* StopWatch Time registers
	*/
	 SW_100THS		=	0x00,
	 SW_SECS		=	0x01,
	 SW_MINUTES		=	0x02,
	 SW_HOURS_XX_XX_00 = 0x03,
	 SW_HOURS_XX_00_XX = 0x04,
	 SW_HOURS_00_XX_XX = 0x05,

	 /*
	* Alarm registers
	*/
	 SW_SECS_ALM1		=	0x08,
	 SW_MINUTE_ALM1		=	0x09,
	 SW_HOURS_XX_XX_00_ALM1	= 0x0a,
	 SW_HOURS_XX_00_XX_ALM1	= 0x0b,
	 SW_HOURS_00_XX_XX_ALM1	= 0x0c,
	 SW_MINUTE_ALM2		=	0x0d,
	 SW_HOURS_XX_00_ALM2	=	0x0e,
	 SW_HOURS_00_XX_ALM2	=	0x0f,
	 SW_ALARM_EN	=		0x10,

	 /*
	* Time stamp registers
	*/
	 SW_TIMESTAMP1		=	0x11,
	 SW_TIMESTAMP2		=	0x17,
	 SW_TIMESTAMP3		=	0x1d,
	 SW_TS_MODE			=	0x23, // using same as rtc mode

	  /*
	 * control registers
	 */
	 CTRL_OFFSET  =   0x24,
	 CTRL_OSCILLATOR =0x25, //y
	 CTRL_BATTERY   = 0x26, // Y
	 CTRL_PIN_IO   =  0x27, //y
	 CTRL_FUNCTION =  0x28, //y
	 CTRL_INTA_EN  =  0x29, //y
	 CTRL_INTB_EN  =  0x2a, //Y
	 CTRL_FLAGS    =  0x2b, //y
	 CTRL_RAMBYTE  =  0x2c,
	 CTRL_WDOG     =  0x2d, //y
	 CTRL_STOP_EN   =  0x2e, //y
	 CTRL_RESETS   =  0x2f, //y   47
	 CTRL_RAM      =  0x40,

}registerSet;

/*--------------------------------
 ** Enum: WeekDays
 ** @brief store Weekday
 ** ------------------------------*/
typedef enum WEEKDAYS
{
	Sunday = 0x00,         /* 0 Corresponds to Sunday */
	Monday  = 0x01,        /* 1 Corresponds to Monday */
	Tuesday = 0x02,        /* 2 Corresponds to Tuesday */
	Wednesday = 0x03,      /* 3 Corresponds to Wednesday */
	Thursday  = 0x04,      /* 4 Corresponds to Thursday */
	Friday   = 0x05,       /* 5 Corresponds to Friday */
	Saturday = 0x06,       /* 6 Corresponds to Saturday */
}WeekDays;

/*--------------------------------
 ** Enum: Months
 ** @brief Months
 ** ------------------------------*/
typedef enum MONTHS
{
	January = 0x00,         /* 0 Corresponds to January */
	February = 0x01,        /* 1 Corresponds to February */
	March  = 0x02,          /* 2 Corresponds to March */
	April = 0x03,           /* 3 Corresponds to April */
	May = 0x05,             /* 4 Corresponds to May */
	June = 0x06,            /* 5 Corresponds to June */
	July = 0x07,            /* 6 Corresponds to July */
	August = 0x08,          /* 7 Corresponds to August */
	September = 0x09,       /* 8 Corresponds to September */
	October = 0x0A,         /* 9 Corresponds to October */
	November = 0x0B,        /* 10 Corresponds to November */
	December = 0x0C,        /* 11 Corresponds to December */
}Months;


#define PCF85263ATL_REG_SIZE_BYTE  (1)           /*!< size of register of PCF2131 in byte. */

typedef uint8_t PCF85263ATL_100TH_SECONDS;
/*
 * 100th_Seconds - Bit field mask definitions
 */
#define PCF85263ATL_SECONDS_100TH_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_SECONDS_100TH_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t seconds : 7;  /* Actual seconds coded in BCD format (0-59)*/
		uint8_t osf : 1;      /* 0- Clock integrity is guaranteed 1- Clock integrity is not guaranteed*/
	} b;
	uint8_t w;
} PCF85263ATL_SECONDS;

/*
 *  Seconds - Bit field mask definitions
 */
#define PCF85263ATL_OSF_MASK    ((uint8_t)0x80)
#define PCF85263ATL_OSF_SHIFT    ((uint8_t)7)

#define PCF85263ATL_SECONDS_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SECONDS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t minutes : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_ : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_MINUTES;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_MINUTES_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_MINUTES_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t hours : 6 ;         /* Actual hours coded in BCD format when in 12/24-hour mode*/
		uint8_t _reserved_1 : 1;    /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1;    /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_HOURS;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_MASK_24H    ((uint8_t)0x3F)
#define PCF85263ATL_HOURS_MASK_12H    ((uint8_t)0x1F)

#define PCF85263ATL_HOURS_SHIFT       ((uint8_t)0)
#define PCF85263ATL_AM_PM_SHIFT       ((uint8_t)5)

typedef union
{
	struct
	{
		uint8_t days: 6; /* Actual day coded in BCD format (1-31)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused)  */

	} b;
	uint8_t w;
} PCF85263ATL_DAYS;

/*
 * Days - Bit field mask definitions
 */
#define PCF85263ATL_DAYS_MASK    ((uint8_t)0x3F)
#define PCF85263ATL_DAYS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t weekdays : 3; /* Actual weekday value (0-6)*/
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_3 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_4 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_5 : 1; /* Reserved Bit (Unused)  */
	} b;
	uint8_t w;
} PCF85263ATL_WEEKDAYS;

/*
 * Weekdays - Bit field mask definitions
 */
#define PCF85263ATL_WEEKDAYS_MASK    ((uint8_t)0x07)
#define PCF85263ATL_WEEKDAYS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t months : 5; /* Actual month coded in BCD format (1-12) */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_3 : 1; /* Reserved Bit (Unused)  */
	} b;
	uint8_t w;
} PCF85263ATL_MONTHS;

/*
 * Months - Bit field mask definitions
 */
#define PCF85263ATL_MONTHS_MASK    ((uint8_t)0x1F)
#define PCF85263ATL_MONTHS_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_YEARS; /* Actual year coded in BCD format*/

/*
 * Years - Bit field mask definitions
 */
#define PCF85263ATL_YEARS_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_YEARS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t Second_alarm1 : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_ : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_SECOND_ALARM1;

/*
 * Seconds - Bit field mask definitions
 */
#define PCF85263ATL_SECOND_ALARM1_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SECOND_ALARM1_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t Minute_alarm1 : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_ : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_MINUTES_ALARM1;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_MINUTES_ALARM1_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_MINUTES_ALARM1_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t Hour_alarm1 : 6; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_HOUR_ALARM1;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOUR_ALARM1_MASK_24H    ((uint8_t)0x3F)
#define PCF85263ATL_HOUR_ALARM1_MASK_12H    ((uint8_t)0x1F)

#define PCF85263ATL_HOUR_ALARM1_SHIFT       	((uint8_t)0)
#define PCF85263ATL_AM_PM_HOUR_ALARM1_SHIFT     ((uint8_t)5)

typedef union
{
	struct
	{
		uint8_t  Day_alarm1 : 6; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_DAY_ALARM1;

/*
 * Day - Bit field mask definitions
 */
#define PCF85263ATL_DAY_ALARM1_MASK    ((uint8_t)0x3F)
#define PCF85263ATL_DAY_ALARM1_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t  Months_alarm1 : 5; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_3 : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_MONTHS_ALARM1;

/*
 * Months - Bit field mask definitions
 */
#define PCF85263ATL_MONTHS_ALARM1_MASK    ((uint8_t)0x1F)
#define PCF85263ATL_MONTHS_ALARM1_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t Minute_alarm2 : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_ : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_MINUTES_ALARM2;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_MINUTES_ALARM2_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_MINUTES_ALARM2_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t Hour_alarm2 : 6; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_HOUR_ALARM2;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOUR_ALARM2_MASK_24H    ((uint8_t)0x3F)
#define PCF85263ATL_HOUR_ALARM2_MASK_12H    ((uint8_t)0x1F)

#define PCF85263ATL_HOUR_ALARM2_SHIFT       	((uint8_t)0)
#define PCF85263ATL_AM_PM_HOUR_ALARM2_SHIFT     ((uint8_t)5)

typedef union{
	struct{
		uint8_t Weekday_alarm2 : 3;
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_3 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_4 : 1; /* Reserved Bit (Unused) */
		uint8_t _reserved_5 : 1; /* Reserved Bit (Unused) */
	};
}PCF85263ATL_WEEKDAY_ALARM2;

/*
 * WEEKDAY - Bit field mask definitions
 */
#define PCF85263ATL_WEEKDAY_ALARM2_MASK    ((uint8_t)0x07)
#define PCF85263ATL_WEEKDAY_ALARM2_SHIFT    ((uint8_t)0)

typedef union{
	struct{
		uint8_t SecAlarm1_enable : 1; /* Reserved Bit (Unused) */
		uint8_t MinAlarm1_enable : 1; /* Reserved Bit (Unused) */
		uint8_t HrAlarm1_enable : 1; /* Reserved Bit (Unused) */
		uint8_t DayAlarm1_enable : 1; /* Reserved Bit (Unused) */
		uint8_t MonAlarm1_enable : 1; /* Reserved Bit (Unused) */
		uint8_t MonAlarm2_enable : 1; /* Reserved Bit (Unused) */
		uint8_t HrAlarm2_enable : 1; /* Reserved Bit (Unused) */
		uint8_t WdayAlarm2_enable : 1; /* Reserved Bit (Unused) */
	};
}PCF85263ATL_ALARM1_ALARM2_CTRL;

/*
 * Alarms Enable - Bit field mask definitions
 */

#define PCF85263ATL_WDAY_ALARM2E_MASK    ((uint8_t)0x80)
#define PCF85263ATL_WDAY_ALARM2E_SHIFT    ((uint8_t)7)

#define PCF85263ATL_HR_ALARM2E_MASK    ((uint8_t)0x40)
#define PCF85263ATL_HR_ALARM2E_SHIFT    ((uint8_t)6)

#define PCF85263ATL_MIN_ALARM2E_MASK    ((uint8_t)0x20)
#define PCF85263ATL_MIN_ALARM2E_SHIFT    ((uint8_t)5)

#define PCF85263ATL_MON_ALARM1E_MASK    ((uint8_t)0x10)
#define PCF85263ATL_MON_ALARM1E_SHIFT    ((uint8_t)4)

#define PCF85263ATL_DAY_ALARM1E_MASK    ((uint8_t)0x08)
#define PCF85263ATL_DAY_ALARM1E_SHIFT    ((uint8_t)3)

#define PCF85263ATL_HR_ALARM1E_MASK    ((uint8_t)0x04)
#define PCF85263ATL_HR_ALARM1E_SHIFT    ((uint8_t)2)

#define PCF85263ATL_MIN_ALARM1E_MASK    ((uint8_t)0x02)
#define PCF85263ATL_MIN_ALARM1E_SHIFT    ((uint8_t)1)

#define PCF85263ATL_SEC_ALARM1E_MASK    ((uint8_t)0x01)
#define PCF85263ATL_SEC_ALARM1E_SHIFT    ((uint8_t)0)


typedef union
{
	struct
	{
		uint8_t TSR_seconds : 7;  /* Actual seconds coded in BCD format (0-59)*/
		uint8_t _reserved_ : 1;      /* 0- Clock integrity is guaranteed 1- Clock integrity is not guaranteed*/
	} b;
	uint8_t w;
} PCF85263ATL_TSR_SECONDS;

/*
 *  TSR_Seconds - Bit field mask definitions
 */

#define PCF85263ATL_TSR_SECONDS_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_TSR_SECONDS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t TSR_minutes : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_ : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_TSR_MINUTES;

/*
 * TSR_MINUTES - Bit field mask definitions
 */
#define PCF85263ATL_TSR_MINUTES_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_TSR_MINUTES_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t TSR_hours : 6 ;         /* Actual hours coded in BCD format when in 12/24-hour mode*/
		uint8_t _reserved_1 : 1;    /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1;    /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_TSR_HOURS;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_TSR_HOURS_MASK_24H    ((uint8_t)0x3F)
#define PCF85263ATL_TSR_HOURS_MASK_12H    ((uint8_t)0x1F)

#define PCF85263ATL_HOURS_SHIFT       ((uint8_t)0)
#define PCF85263ATL_AM_PM_SHIFT       ((uint8_t)5)

typedef union
{
	struct
	{
		uint8_t TSR_days: 6; /* Actual day coded in BCD format (1-31)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused)  */

	} b;
	uint8_t w;
} PCF85263ATL_TSR_DAYS;

/*
 * Days - Bit field mask definitions
 */
#define PCF85263ATL_TSR_DAYS_MASK    ((uint8_t)0x3F)
#define PCF85263ATL_TSR_DAYS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t TSR_months : 5; /* Actual month coded in BCD format (1-12) */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_2 : 1; /* Reserved Bit (Unused)  */
		uint8_t _reserved_3 : 1; /* Reserved Bit (Unused)  */
	} b;
	uint8_t w;
} PCF85263ATL_TSR_MONTHS;

/*
 * Months - Bit field mask definitions
 */
#define PCF85263ATL_TSR_MONTHS_MASK    ((uint8_t)0x1F)
#define PCF85263ATL_TSR_MONTHS_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_TSR_YEARS;
/*
 * YEARS - Bit field mask definitions
 */
#define PCF85263ATL_TSR_YEARS_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_TSR_YEARS_SHIFT    ((uint8_t)0)


typedef union
{
	struct
	{
		uint8_t TSRM1 : 2; /* Actual month coded in BCD format (1-12) */
		uint8_t TSRM2 : 3; /* Reserved Bit (Unused)  */
		uint8_t _reserved_3 : 1; /* Reserved Bit (Unused)  */
		uint8_t TSRM3 : 2; /* Reserved Bit (Unused)  */
	} b;
	uint8_t w;
} PCF85263ATL_TSRM_CTRL;

/*
 * Months - Bit field mask definitions
 */
#define PCF85263ATL_TSR3_RTCM_CTRL_MASK    ((uint8_t)0xC0)
#define PCF85263ATL_TSR3_RTCM_CTRL_SHIFT    ((uint8_t)6)

#define PCF85263ATL_TSR2_RTCM_CTRL_MASK    ((uint8_t)0x1C)
#define PCF85263ATL_TSR2_RTCM_CTRL_SHIFT    ((uint8_t)2)

#define PCF85263ATL_TSR1_RTCM_CTRL_MASK    ((uint8_t)0X03)
#define PCF85263ATL_TSR1_RTCM_CTRL_SHIFT    ((uint8_t)0)


typedef uint8_t PCF85263ATL_100TH_SECONDS_SWM;
/*
 * 100th_Seconds - Bit field mask definitions
 */
#define PCF85263ATL_SECONDS_100TH_SWM_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_SECONDS_100TH_SWM_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t SWM_seconds : 7;  /* Actual seconds coded in BCD format (0-59)*/
		uint8_t os : 1;      /* 0- Clock integrity is guaranteed 1- Clock integrity is not guaranteed*/
	} b;
	uint8_t w;
} PCF85263ATL_SWM_SECONDS;

/*
 *  Seconds - Bit field mask definitions
 */
#define PCF85263ATL_SWM_OS_MASK    ((uint8_t)0x80)
#define PCF85263ATL_SWM_OS_SHIFT    ((uint8_t)7)

#define PCF85263ATL_SWM_SECONDS_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SWM_SECONDS_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t SWM_minutes : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t emon : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_SWM_MINUTES;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_SWM_MINUTES_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SWM_MINUTES_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_XX_XX_00;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_XX_XX_00_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_XX_XX_00_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_XX_00_XX;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_XX_00_XX_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_XX_00_XX_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_00_XX_XX;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_00_XX_XX_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_00_XX_XX_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t SWM_seconds_alm1 : 7;  /* Actual seconds coded in BCD format (0-59)*/
		uint8_t _reserved_ : 1;      /* 0- Clock integrity is guaranteed 1- Clock integrity is not guaranteed*/
	} b;
	uint8_t w;
} PCF85263ATL_SWM_SECONDS_ALM1;

/*
 *  Seconds - Bit field mask definitions
 */

#define PCF85263ATL_SWM_SECONDS_ALM1_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SWM_SECONDS_ALM1_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t SWM_minutes_alm1 : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_SWM_MINUTES_ALM1;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_SWM_MINUTES_ALM1_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SWM_MINUTES_ALM1_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_XX_XX_00_ALM1;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_ALM_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_XX_XX_00_ALM1_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_XX_00_XX_ALM1;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_XX_00_XX_ALM1_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_XX_00_XX_ALM1_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_00_XX_XX_ALM1;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_00_XX_XX_ALM1_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_00_XX_XX_ALM1_SHIFT    ((uint8_t)0)

typedef union
{
	struct
	{
		uint8_t SWM_minutes_alm2 : 7; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 1; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_SWM_MINUTES_ALM2;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_SWM_MINUTES_ALM2_MASK    ((uint8_t)0x7F)
#define PCF85263ATL_SWM_MINUTES_ALM2_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_XX_00_XX_ALM2;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_XX_00_XX_ALM2_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_XX_00_XX_ALM2_SHIFT    ((uint8_t)0)

typedef uint8_t PCF85263ATL_HOURS_00_XX_XX_ALM2;

/*
 * Hours - Bit field mask definitions
 */
#define PCF85263ATL_HOURS_00_XX_XX_ALM2_MASK    ((uint8_t)0xFF)
#define PCF85263ATL_HOURS_00_XX_XX_ALM2_SHIFT    ((uint8_t)0)


typedef union{
	struct{
		uint8_t SecAlarm1_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t MinAlarm1_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t Hrxxxx00Alarm1_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t Hrxx00xxAlarm1_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t Hr00xxxxAlarm1_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t MonAlarm2_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t Hrxx00xxAlarm2_enable_swm : 1; /* Reserved Bit (Unused) */
		uint8_t Hr00xxxxAlarm2_enable_swm : 1; /* Reserved Bit (Unused) */
	};
}PCF85263ATL_ALARM1_ALARM2_CTRL_SWM;

/*
 * Alarms Enable - Bit field mask definitions
 */

#define PCF85263ATL_HR_00_XX_XX_ALARM2E_MASK    ((uint8_t)0x80)
#define PCF85263ATL_HR_00_XX_XX_ALARM2E_SHIFT    ((uint8_t)7)

#define PCF85263ATL_HR_XX_00_XX_ALARM2E_MASK    ((uint8_t)0x40)
#define PCF85263ATL_HR_XX_00_XX_ALARM2E_SHIFT    ((uint8_t)6)

#define PCF85263ATL_SWM_MIN_ALARM2E_MASK    ((uint8_t)0x20)
#define PCF85263ATL_SWM_MIN_ALARM2E_SHIFT    ((uint8_t)5)

#define PCF85263ATL_HR_00_XX_XX_ALARM1E_MASK    ((uint8_t)0x10)
#define PCF85263ATL_HR_00_XX_XX_ALARM1E_SHIFT    ((uint8_t)4)

#define PCF85263ATL_HR_XX_00_XX_ALARM1E_MASK    ((uint8_t)0x08)
#define PCF85263ATL_HR_XX_00_XX_ALARM1E_SHIFT    ((uint8_t)3)

#define PCF85263ATL_HR_XX_XX_00_ALARM1E_MASK    ((uint8_t)0x04)
#define PCF85263ATL_HR_XX_XX_00_ALARM1E_SHIFT    ((uint8_t)2)

#define PCF85263ATL_SWM_MIN_ALARM1E_MASK    ((uint8_t)0x02)
#define PCF85263ATL_SWM_MIN_ALARM1E_SHIFT    ((uint8_t)1)

#define PCF85263ATL_SWM_SEC_ALARM1E_MASK    ((uint8_t)0x01)
#define PCF85263ATL_SWM_SEC_ALARM1E_SHIFT    ((uint8_t)0)

// function register
typedef union
{
	struct
	{
		uint8_t COF : 3; /* Actual month coded in BCD format (1-12) */
		uint8_t STOPM : 1; /* Reserved Bit (Unused)  */
		uint8_t RTCM : 1; /* Reserved Bit (Unused)  */
		uint8_t PI : 2; /* Reserved Bit (Unused)  */
		uint8_t sec_100th : 1; /* Reserved Bit (Unused)  */
	} b;
	uint8_t w;
} PCF85263ATL_FUNCTION_CTRL;

/*
 * FUNCTION CONTROL - Bit field mask definitions
 */
#define PCF85263ATL_SEC_100TH_CTRL_MASK    ((uint8_t)0x80)
#define PCF85263ATL_SEC_100TH_CTRL_SHIFT    ((uint8_t)7)

#define PCF85263ATL_PI_CTRL_MASK    ((uint8_t)0x60)
#define PCF85263ATL_PI_CTRL_SHIFT    ((uint8_t)5)

#define PCF85263ATL_RTCM_CTRL_MASK    ((uint8_t)0x10)
#define PCF85263ATL_RTCM_CTRL_SHIFT    ((uint8_t)4)

#define PCF85263ATL_STOPM_CTRL_MASK    ((uint8_t)0x08)
#define PCF85263ATL_STOPM_CTRL_SHIFT    ((uint8_t)3)

#define PCF85263ATL_COF_CTRL_MASK    ((uint8_t)0X07)
#define PCF85263ATL_COF_CTRL_SHIFT    ((uint8_t)0)

//STOP EN

typedef union
{
	struct
	{
		uint8_t STOP : 1; /* Actual minutes coded in BCD format (0-59)  */
		uint8_t _reserved_1 : 7; /* Reserved Bit (Unused) */
	} b;
	uint8_t w;
} PCF85263ATL_RTC_STOP;

/*
 * Minutes - Bit field mask definitions
 */
#define PCF85263ATL_RTC_START_STOP_MASK    ((uint8_t)0x01)
#define PCF85263ATL_RTC_START_STOP_SHIFT    ((uint8_t)0)

// oscillator

typedef union
{
	struct
	{
		uint8_t CL : 2; /* Actual month coded in BCD format (1-12) */
		uint8_t OSCD : 2; /* Reserved Bit (Unused)  */
		uint8_t LOWJ : 1; /* Reserved Bit (Unused)  */
		uint8_t HR_12_24 : 1; /* Reserved Bit (Unused)  */
		uint8_t OFFM : 1; /* Reserved Bit (Unused)  */
		uint8_t CLKIV : 1; /* Reserved Bit (Unused)  */
	} b;
	uint8_t w;
} PCF85263ATL_OSCILLATOR;

/*
 * FUNCTION CONTROL - Bit field mask definitions
 */
#define PCF85263ATL_CLKIV_CTRL_MASK    ((uint8_t)0x80)
#define PCF85263ATL_CLKIV_CTRL_SHIFT    ((uint8_t)7)

#define PCF85263ATL_OFFM_CTRL_MASK    ((uint8_t)0x40)
#define PCF85263ATL_OFFM_CTRL_SHIFT    ((uint8_t)6)

#define PCF85263ATL_HR_12_24_CTRL_MASK    ((uint8_t)0x20)
#define PCF85263ATL_HR_12_24_CTRL_SHIFT    ((uint8_t)5)

#define PCF85263ATL_LOWJ_CTRL_MASK    ((uint8_t)0x10)
#define PCF85263ATL_LOWJ_CTRL_SHIFT    ((uint8_t)4)

#define PCF85263ATL_OSCD_CTRL_MASK    ((uint8_t)0x0C)
#define PCF85263ATL_OSCD_CTRL_SHIFT    ((uint8_t)2)

#define PCF85263ATL_CL_CTRL_MASK    ((uint8_t)0X03)
#define PCF85263ATL_CL_CTRL_SHIFT    ((uint8_t)0)

//control flags
typedef union
{
	struct
	{
		uint8_t TSR1F: 1; /* Actual month coded in BCD format (1-12) */
		uint8_t TSR2F : 1; /* Reserved Bit (Unused)  */
		uint8_t TSR3F : 1; /* Reserved Bit (Unused)  */
		uint8_t BSF : 1; /* Reserved Bit (Unused)  */
		uint8_t WDF : 1; /* Reserved Bit (Unused)  */
		uint8_t A1F : 1; /* Reserved Bit (Unused)  */
		uint8_t A2F : 1;
		uint8_t PIF : 1;

	} b;
	uint8_t w;
} PCF85263ATL_CTRL_FLAGS;

#define PCF85263ATL_PIF_MASK    ((uint8_t)0x80)
#define PCF85263ATL_PIF_SHIFT    ((uint8_t)7)

#define PCF85263ATL_A2F_MASK    ((uint8_t)0x40)
#define PCF85263ATL_A2F_SHIFT    ((uint8_t)6)

#define PCF85263ATL_A1F_MASK    ((uint8_t)0x20)
#define PCF85263ATL_A1F_SHIFT    ((uint8_t)5)

#define PCF85263ATL_WDF_MASK    ((uint8_t)0x10)
#define PCF85263ATL_WDF_SHIFT    ((uint8_t)4)

#define PCF85263ATL_BSF_MASK    ((uint8_t)0x08)
#define PCF85263ATL_BSF_SHIFT    ((uint8_t)3)

#define PCF85263ATL_TSR3F_MASK    ((uint8_t)0x04)
#define PCF85263ATL_TSR3F_SHIFT    ((uint8_t)2)

#define PCF85263ATL_TSR2F_MASK    ((uint8_t)0x02)
#define PCF85263ATL_TSR2F_SHIFT    ((uint8_t)1)

#define PCF85263ATL_TSR1F_MASK    ((uint8_t)0x01)
#define PCF85263ATL_TSR1F_SHIFT    ((uint8_t)0)

//En INTA
typedef union
{
	struct
	{
		uint8_t WDIEA: 1; /* Actual month coded in BCD format (1-12) */
		uint8_t BSIEA : 1; /* Reserved Bit (Unused)  */
		uint8_t TSRIEA : 1; /* Reserved Bit (Unused)  */
		uint8_t A2IEA : 1; /* Reserved Bit (Unused)  */
		uint8_t A1IEA : 1; /* Reserved Bit (Unused)  */
		uint8_t OIEA : 1; /* Reserved Bit (Unused)  */
		uint8_t PIEA : 1;
		uint8_t ILPA : 1;

	} b;
	uint8_t w;
} PCF85263ATL_INTA_CTRL;

#define PCF85263ATL_ILPA_MASK    ((uint8_t)0x80)
#define PCF85263ATL_ILPA_SHIFT    ((uint8_t)7)

#define PCF85263ATL_PIEA_MASK    ((uint8_t)0x40)
#define PCF85263ATL_PIEA_SHIFT    ((uint8_t)6)

#define PCF85263ATL_OIEA_MASK    ((uint8_t)0x20)
#define PCF85263ATL_OIEA_SHIFT    ((uint8_t)5)

#define PCF85263ATL_A1IEA_MASK    ((uint8_t)0x10)
#define PCF85263ATL_A1IEA_SHIFT    ((uint8_t)4)

#define PCF85263ATL_A2IEA_MASK    ((uint8_t)0x08)
#define PCF85263ATL_A2IEA_SHIFT    ((uint8_t)3)

#define PCF85263ATL_TSRIEA_MASK    ((uint8_t)0x04)
#define PCF85263ATL_TSRIEA_SHIFT    ((uint8_t)2)

#define PCF85263ATL_BSIEA_MASK    ((uint8_t)0x02)
#define PCF85263ATL_BSIEA_SHIFT    ((uint8_t)1)

#define PCF85263ATL_WDIEA_MASK    ((uint8_t)0x01)
#define PCF85263ATL_WDIEA_SHIFT    ((uint8_t)0)

//En INTB
typedef union
{
	struct
	{
		uint8_t WDIEB: 1; /* Actual month coded in BCD format (1-12) */
		uint8_t BSIEB : 1; /* Reserved Bit (Unused)  */
		uint8_t TSRIEB : 1; /* Reserved Bit (Unused)  */
		uint8_t A2IEB : 1; /* Reserved Bit (Unused)  */
		uint8_t A1IEB : 1; /* Reserved Bit (Unused)  */
		uint8_t OIEB : 1; /* Reserved Bit (Unused)  */
		uint8_t PIEB : 1;
		uint8_t ILPB : 1;

	} b;
	uint8_t w;
} PCF85263ATL_INTB_CTRL;

#define PCF85263ATL_ILPB_MASK    ((uint8_t)0x80)
#define PCF85263ATL_ILPB_SHIFT    ((uint8_t)7)

#define PCF85263ATL_PIEB_MASK    ((uint8_t)0x40)
#define PCF85263ATL_PIEB_SHIFT    ((uint8_t)6)

#define PCF85263ATL_OIEB_MASK    ((uint8_t)0x20)
#define PCF85263ATL_OIEB_SHIFT    ((uint8_t)5)

#define PCF85263ATL_A1IEB_MASK    ((uint8_t)0x10)
#define PCF85263ATL_A1IEB_SHIFT    ((uint8_t)4)

#define PCF85263ATL_A2IEB_MASK    ((uint8_t)0x08)
#define PCF85263ATL_A2IEB_SHIFT    ((uint8_t)3)

#define PCF85263ATL_TSRIEB_MASK    ((uint8_t)0x04)
#define PCF85263ATL_TSRIEB_SHIFT    ((uint8_t)2)

#define PCF85263ATL_BSIEB_MASK    ((uint8_t)0x02)
#define PCF85263ATL_BSIEB_SHIFT    ((uint8_t)1)

#define PCF85263ATL_WDIEB_MASK    ((uint8_t)0x01)
#define PCF85263ATL_WDIEB_SHIFT    ((uint8_t)0)

//Battery switch over
typedef union
{
	struct
	{
		uint8_t BSOFF : 1; /* Reserved Bit (Unused)  */
		uint8_t BSRR : 1; /* Reserved Bit (Unused)  */
		uint8_t BSM : 2;
		uint8_t BSTH : 1;
		uint8_t reserved_1: 1; /* Actual month coded in BCD format (1-12) */
		uint8_t reserved_2 : 1; /* Reserved Bit (Unused)  */
		uint8_t reserved_3 : 1; /* Reserved Bit (Unused)  */

	} b;
	uint8_t w;
} PCF85263ATL_BSO_CTRL;

#define PCF85263ATL_BSOFF_MASK    ((uint8_t)0x10)
#define PCF85263ATL_BSOFF_SHIFT    ((uint8_t)4)

//IP pin out
typedef union
{
	struct
	{
		uint8_t INTAPM : 2; /* Reserved Bit (Unused)  */
		uint8_t TSPM : 2; /* Reserved Bit (Unused)  */
		uint8_t TSIM : 1;
		uint8_t TSL : 1;
		uint8_t TSPULL: 1; /* Actual month coded in BCD format (1-12) */
		uint8_t CLKPM : 1; /* Reserved Bit (Unused)  */

	} b;
	uint8_t w;
} PCF85263ATL_PinIO_CTRL;

#define PCF85263ATL_TSIM_MASK    ((uint8_t)0x10)
#define PCF85263ATL_TSIM_SHIFT    ((uint8_t)4)

#define PCF85263ATL_TSPM_MASK    ((uint8_t)0x0C)
#define PCF85263ATL_TSPM_SHIFT    ((uint8_t)2)

#define PCF85263ATL_INTAPM_MASK    ((uint8_t)0x03)
#define PCF85263ATL_INTAPM_SHIFT    ((uint8_t)0)

//watchdog control
typedef union
{
	struct
	{
		uint8_t WDS : 2; /* SOURCE CLK  */
		uint8_t WDR : 5; /* Counter value  */
		uint8_t WDM : 1; /* modes*/

	} b;
	uint8_t w;
} PCF85263ATL_WD;

#define PCF85263ATL_WDM_MASK    ((uint8_t)0x80)
#define PCF85263ATL_WDM_SHIFT    ((uint8_t)7)

#define PCF85263ATL_WDR_MASK    ((uint8_t)0x7C)
#define PCF85263ATL_WDR_SHIFT    ((uint8_t)2)

#define PCF85263ATL_WDS_MASK    ((uint8_t)0x03)
#define PCF85263ATL_WDS_SHIFT    ((uint8_t)0)

//reset
typedef union
{
	struct
	{
		uint8_t CTS : 1; /* SOURCE CLK  */
		uint8_t reserved_1: 1;
		uint8_t reserved_2: 1;
		uint8_t SR : 1; /* Counter value  */
		uint8_t reserved_3: 1;
		uint8_t reserved_4: 1;
		uint8_t reserved_5: 1;
		uint8_t CPR : 1; /* modes*/

	} b;
	uint8_t w;
} PCF85263ATL_reset;

#define PCF85263ATL_CPR_MASK    ((uint8_t)0x80)
#define PCF85263ATL_CPR_SHIFT    ((uint8_t)7)

#define PCF85263ATL_SR_MASK    ((uint8_t)0x08)
#define PCF85263ATL_SR_SHIFT    ((uint8_t)3)

#define PCF85263ATL_CTS_MASK    ((uint8_t)0x01)
#define PCF85263ATL_CTS_SHIFT    ((uint8_t)0)
#endif
