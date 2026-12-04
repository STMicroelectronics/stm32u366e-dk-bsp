/**
  ******************************************************************************
  * @file    stm32u366e_discovery_combo_sensor.c
  * @author  GPAM Application Team
  * @brief   This file provides a set of functions needed to manage the
  *          combo sensor(temperature and humidity) for the STM32U366E-DK board.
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

/* Includes ------------------------------------------------------------------*/
#include "stm32u366e_discovery_bus.h"
#include "stm32u366e_discovery_combo_sensor.h"

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup STM32U366E_DK STM32U366E-DK
  * @{
  */

/** @defgroup STM32U366E_DK_COMBO_SENSOR STM32U366E-DK COMBO SENSOR
  * @{
  */

/** @defgroup STM32U366E_DK_COMBO_SENSOR_Exported_Variables STM32U366E-DK COMBO SENSOR Exported Variables
  * @{
  */

extern void
*ComboCompObj[COMBO_SENSOR_INSTANCES_NBR]; /* This "redundant" line is here to fulfil MISRA C-2012 rule 8.4 */
void *ComboCompObj[COMBO_SENSOR_INSTANCES_NBR];

/**
  * @}
  */

/** @defgroup STM32U366E_DK_COMBO_SENSOR_Private_Variables STM32U366E-DK COMBO SENSOR Private Variables
  * @{
  */

/* We define a jump table in order to get the correct index from the desired function. */
/* This table should have a size equal to the maximum value of a function plus 1.      */
static COMBO_SENSOR_CommonDrv_t *ComboDrv[COMBO_SENSOR_INSTANCES_NBR];

/**
  * @}
  */

/** @defgroup STM32U366E_DK_COMBO_SENSOR_Private_Function_Prototypes STM32U366E-DK COMBO SENSOR Private Function
              Prototypes
  * @{
  */

#if (USE_COMBO_SENSOR_SHT40_0 == 1)
static int32_t SHT40_0_Probe(void);
#endif /* USE_COMBO_SENSOR_SHT40_0 */

/**
  * @}
  */

/** @defgroup STM32U366E_DK_COMBO_SENSOR_Exported_Functions STM32U366E-DK COMBO SENSOR Exported Functions
  * @{
  */

/**
  * @brief  Initializes the combo sensor
  * @param  Instance combo sensor instance to be used
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_Init(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;
  COMBO_SENSOR_Capabilities_t cap;

  switch (Instance)
  {
#if (USE_COMBO_SENSOR_SHT40_0 == 1)
    case COMBO_SENSOR_SHT40_0:
      if (SHT40_0_Probe() != BSP_ERROR_NONE)
      {
        return BSP_ERROR_NO_INIT;
      }
      if (ComboDrv[Instance]->GetCapabilities(ComboCompObj[Instance], (void *)&cap) != BSP_ERROR_NONE)
      {
        return BSP_ERROR_UNKNOWN_COMPONENT;
      }
      break;
#endif /* USE_COMBO_SENSOR_SHT40_0 */

    default:
      ret = BSP_ERROR_WRONG_PARAM;
      break;
  }

  if (ret != BSP_ERROR_NONE)
  {
    return ret;
  }

  return ret;
}

/**
  * @brief  Deinitialize combo sensor
  * @param  Instance combo sensor instance to be used
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_DeInit(uint32_t Instance)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (ComboDrv[Instance]->DeInit(ComboCompObj[Instance]) != BSP_ERROR_NONE)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  return ret;
}

/**
  * @brief  Get combo sensor instance capabilities
  * @param  Instance Environmental sensor instance
  * @param  Capabilities pointer to Environmental sensor capabilities
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_GetCapabilities(uint32_t Instance, COMBO_SENSOR_Capabilities_t *Capabilities)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (ComboDrv[Instance]->GetCapabilities(ComboCompObj[Instance], Capabilities) != BSP_ERROR_NONE)
  {
    ret = BSP_ERROR_UNKNOWN_COMPONENT;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  return ret;
}

/**
  * @brief  Get ID value
  * @param  Instance combo sensor instance to be used
  * @param  Id: ID value of combo sensor
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_ReadID(uint32_t Instance, uint8_t *Id)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (ComboDrv[Instance]->ReadID(ComboCompObj[Instance], Id) != BSP_ERROR_NONE)
  {
    ret = BSP_ERROR_UNKNOWN_COMPONENT;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  return ret;
}

/**
  * @brief  Get Serial Number value
  * @param  Instance combo sensor instance to be used
  * @param  Serial: pointer to Serial Number value
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_GetSerial(uint32_t Instance, uint32_t *Serial)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (ComboDrv[Instance]->GetSerial(ComboCompObj[Instance], Serial) != BSP_ERROR_NONE)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}

/**
  * @brief  Do SoftReset
  * @param  Instance combo sensor instance to be used
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_SoftReset(uint32_t Instance)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (ComboDrv[Instance]->SoftReset(ComboCompObj[Instance]) != BSP_ERROR_NONE)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}

/**
  * @brief  Get combo sensor value
  * @param  Instance combo sensor instance to be used
  * @param  Temperature: pointer to combo Temperature sensor value
  * @param  Humidity: pointer to combo Humidity sensor value
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_GetValues(uint32_t Instance, int32_t *Temperature, int32_t *Humidity)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (ComboDrv[Instance]->GetValues(ComboCompObj[Instance], Temperature, Humidity) != BSP_ERROR_NONE)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}

/**
  * @brief  Enable/Disable combo sensor LowPower mode
  * @param  Instance combo sensor instance to be used
  * @param  LowPower: Enable(1) or Disable(0) combo sensor LowPower
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_EnableLowPower(uint32_t Instance, uint8_t LowPower)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (ComboDrv[Instance]->EnableLowPower(ComboCompObj[Instance], LowPower) != BSP_ERROR_NONE)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}

/**
  * @brief  Activate Heater, then Do HPM and Get the combo sensor temperature & humidity value
  * @param  Instance combo sensor instance to be used
  * @param  Temperature: pointer to combo Temperature sensor value
  * @param  Humidity: pointer to combo Humidity sensor value
  * @retval BSP status
  */
int32_t BSP_COMBO_SENSOR_HeaterHPM(uint32_t Instance, int32_t *Temperature, int32_t *Humidity)
{
  int32_t ret;

  if (Instance >= COMBO_SENSOR_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (ComboDrv[Instance]->HeaterHPM(ComboCompObj[Instance], Temperature, Humidity) != BSP_ERROR_NONE)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}

/**
  * @}
  */

/** @defgroup STM32U366E_DK_COMBO_SENSOR_Private_Functions STM32U366E-DK COMBO SENSOR Private Functions
  * @{
  */

#if (USE_COMBO_SENSOR_SHT40_0 == 1)
/**
  * @brief  Register Bus IOs for instance 0 if component ID is OK
  * @param  None
  * @retval BSP status
  */
static int32_t SHT40_0_Probe()
{
  SHT40_IO_t            io_ctx;
  int32_t               ret = BSP_ERROR_NONE;
  static SHT40_Object_t sht40_obj_0;
  SHT40_Capabilities_t  cap;

  /* Configure the combo sensor driver */
  io_ctx.BusType     = SHT40_I2C_BUS; /* I2C */
  io_ctx.Address     = SHT40_I2C_ADDRESS;
  io_ctx.Init        = STM32U366E_DK_I2C_Init;
  io_ctx.DeInit      = STM32U366E_DK_I2C_DeInit;
  io_ctx.ReadData    = STM32U366E_DK_I2C_ReadData;
  io_ctx.WriteData   = STM32U366E_DK_I2C_WriteData;
  io_ctx.GetTick     = STM32U366E_DK_GetTick;

  if (SHT40_RegisterBusIO(&sht40_obj_0, &io_ctx) != SHT40_OK)
  {
    ret = BSP_ERROR_UNKNOWN_COMPONENT;
  }
  else
  {
    (void)SHT40_GetCapabilities(&sht40_obj_0, &cap);

    ComboCompObj[COMBO_SENSOR_SHT40_0] = &sht40_obj_0;
    /* The second cast (void *) is added to bypass Misra R11.3 rule */
    ComboDrv[COMBO_SENSOR_SHT40_0] = (COMBO_SENSOR_CommonDrv_t *)(void *)&SHT40_COMMON_Driver;

    if (ComboDrv[COMBO_SENSOR_SHT40_0]->Init(ComboCompObj[COMBO_SENSOR_SHT40_0]) != SHT40_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}
#endif /* USE_COMBO_SENSOR_SHT40_0 */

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
