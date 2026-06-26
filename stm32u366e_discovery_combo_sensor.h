/**
  ******************************************************************************
  * @file    stm32u366e_discovery_combo_sensor.h
  * @author  MCD Application Team
  * @brief   This file contains the common defines and functions prototypes for
  *          the stm32u366e_discovery_combo_sensor.c driver.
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
#ifndef STM32U366E_DK_COMBO_SENSORS_H
#define STM32U366E_DK_COMBO_SENSORS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u366e_discovery_conf.h"
#include "stm32u366e_discovery_errno.h"
#include "combo_sensor.h"

#ifndef USE_COMBO_SENSOR_SHT40_0
#define USE_COMBO_SENSOR_SHT40_0          1
#endif /* USE_COMBO_SENSOR_SHT40_0 */

#if (USE_COMBO_SENSOR_SHT40_0 == 1)
#include "sht40.h"
#endif /* USE_COMBO_SENSOR_SHT40_0 */

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup STM32U366E_DK
  * @{
  */

/** @addtogroup STM32U366E_DK_COMBO_SENSORS
  * @{
  */

/** @defgroup STM32U366E_DK_COMBO_SENSORS_Exported_Types STM32U366E-DK ENV SENSORS Exported Types
  * @{
  */

/* Environmental Sensor instance Info */
typedef struct
{
  uint8_t Temperature;
  uint8_t Humidity;
  uint8_t Pressure;
  uint8_t LowPower;
} COMBO_SENSOR_Capabilities_t;

typedef struct
{
  uint32_t Functions;
} COMBO_SENSOR_Ctx_t;

/**
  * @}
  */

/** @defgroup STM32U366E_DK_COMBO_SENSORS_Exported_Constants STM32U366E-DK ENV SENSORS Exported Constants
  * @{
  */

#if (USE_COMBO_SENSOR_SHT40_0 == 1)
#define COMBO_SENSOR_SHT40_0 0
#endif /* USE_COMBO_SENSOR_SHT40_0 */

#ifndef ENV_TEMPERATURE
#define ENV_TEMPERATURE      1U
#endif /* ENV_TEMPERATURE */
#ifndef ENV_PRESSURE
#define ENV_PRESSURE         2U
#endif /* ENV_PRESSURE */
#ifndef ENV_HUMIDITY
#define ENV_HUMIDITY         4U
#endif /* ENV_HUMIDITY */

#define COMBO_SENSOR_FUNCTIONS_NBR    2U
#define COMBO_SENSOR_INSTANCES_NBR    (USE_COMBO_SENSOR_SHT40_0)

#if (COMBO_SENSOR_INSTANCES_NBR == 0)
#error "No combo sensor instance has been selected"
#endif /* COMBO_SENSOR_INSTANCES_NBR */

/**
  * @}
  */

/** @addtogroup STM32U366E_DK_COMBO_SENSORS_Exported_Functions
  * @{
  */

int32_t BSP_COMBO_SENSOR_Init(uint32_t Instance);
int32_t BSP_COMBO_SENSOR_DeInit(uint32_t Instance);
int32_t BSP_COMBO_SENSOR_GetCapabilities(uint32_t Instance, COMBO_SENSOR_Capabilities_t *Capabilities);
int32_t BSP_COMBO_SENSOR_ReadID(uint32_t Instance, uint8_t *Id);

int32_t BSP_COMBO_SENSOR_GetSerial(uint32_t Instance, uint32_t *Serial);
int32_t BSP_COMBO_SENSOR_SoftReset(uint32_t Instance);
int32_t BSP_COMBO_SENSOR_GetValues(uint32_t Instance, int32_t *Temperature, int32_t *Humidity);
int32_t BSP_COMBO_SENSOR_EnableLowPower(uint32_t Instance, uint8_t LowPower);
int32_t BSP_COMBO_SENSOR_HeaterHPM(uint32_t Instance, int32_t *Temperature, int32_t *Humidity);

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

#endif /* STM32U366E_DK_COMBO_SENSORS_H */
