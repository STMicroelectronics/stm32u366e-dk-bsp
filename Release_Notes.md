
# Release Notes for <mark>STM32U366E_DK BSP Drivers</mark>
Copyright &copy; 2026 STMicroelectronics\
    
[![ST logo](_htmresc/st_logo_2020.png)](https://www.st.com)

# Purpose

The BSP (Board Specific Package) drivers are parts of the STM32Cube package based on the HAL drivers and provide a set of high level APIs relative to the hardware components and features in the evaluation boards, discovery kits and nucleo boards coming with the STM32Cube package for a given STM32 series.

The BSP drivers allow a quick access to the boards’ services using high level APIs and without any specific configuration as the link with the HAL and the external components is done in intrinsic within the drivers. 

From project settings points of view, user has only to add the necessary driver’s files in the workspace and call the needed functions from examples. However some low level configuration functions are weak and can be overridden by the applications if user wants to change some BSP drivers default behavior.


# Update History


<label for="collapse-section2" aria-hidden="true">__V1.1.0 / 28-October-2026__</label>
<div>
## Official Release

- Second Release V1.1.0 of STM32CubeU3 Discovery BSP Drivers supporting STM32U356xx/STM32U366xx devices  

## Contents

- Release V1.0.0
- Remove sht40 from BSP folder as it is now a part of BSP components
- Optimise I2C_GetTiming performance
- MCUAstyle fixes
- Add document STM32U366E-DK_BSP_User_Manual.chm 

## Known Limitations

- None

## Dependencies

- None

## Notes

- None
</div>



<label for="collapse-section1" aria-hidden="true">__V1.0.0 / 03-June-2026__</label>
<div>
## Official Release

- First Release V1.0.0 of STM32CubeU3 Discovery BSP Drivers supporting STM32U356xx/STM32U366xx devices  

## Contents

- Release of board drivers for **DK-U366VET6Q board**
	- in line with STM32Cube BSP drivers development guidelines (UM2298 - revision 2)
- BSP files have been validated on MB2284-U366E
- BSP driver provides APIs to access components/features present on Discovery board
    - LCD module
    - SHT40 environment sensors for temperature and humidity
    - Supports Joystick

## Known Limitations

- None

## Dependencies

- None

## Notes

- None
</div>



For complete documentation on <mark>STM32 Microcontrollers</mark> ,
visit: [[www.st.com](http://www.st.com/STM32