/**
  ******************************************************************************
  * @file    combo_sensor.h
  * @author  MCD Application Team
  * @brief   This header file contains the functions prototypes for the
  *          combo sensor(temperature and humidity) driver
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef COMBO_SENSOR_H
#define COMBO_SENSOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup COMPONENTS COMPONENTS
  * @{
  */

/** @addtogroup COMMON COMMON
  * @{
  */

/** @addtogroup COMBO_SENSOR COMBO SENSOR
  * @{
  */

/** @addtogroup COMBO_SENSOR_Public_Types COMBO SENSOR Public types
  * @{
  */

/**
  * @brief  COMBO SENSOR driver structure definition
  */
typedef struct
{
  int32_t (*Init)(void *);
  int32_t (*DeInit)(void *);
  int32_t (*ReadID)(void *, uint8_t *);
  int32_t (*GetCapabilities)(void *, void *);
  int32_t (*GetSerial)(void *, uint32_t *);
  int32_t (*SoftReset)(void *);
  int32_t (*GetValues)(void *, int32_t *, int32_t *);
  int32_t (*EnableLowPower)(void *, uint8_t);
  int32_t (*HeaterHPM)(void *, int32_t *, int32_t *);
} COMBO_SENSOR_CommonDrv_t;

typedef struct
{
  int32_t (*GetValues)(void *, int32_t *, int32_t *);
} COMBO_SENSOR_FuncDrv_t;

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* COMBO_SENSOR_H */
