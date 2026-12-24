/****************************************************************
File Name  : GPIO_Driver.hpp
Description:
****************************************************************/

#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H
  
/****************************************************************
*   INCLUDES
****************************************************************/

// Library Includes
#include <Arduino.h>
#include <cstring>
#include <stdint.h>

/****************************************************************
*   DEFINES, CONSTANTS, ENUMS, STRUCTS
****************************************************************/

/****************************************************************
*   GLOBAL VARIABLES
****************************************************************/

/****************************************************************
*   GLOBAL FUNCTION PROTOTYPES
****************************************************************/

void GPIO_Driver_Init(void);
bool GPIO_Driver_GetEstopState(void);
void GPIO_Driver_SetEstopState(bool state);
bool GPIO_Driver_GetAutonState(void);
void GPIO_Driver_SetAutonState(bool state);

#endif // GPIO_DRIVER_H