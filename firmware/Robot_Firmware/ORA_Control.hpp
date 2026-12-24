/****************************************************************
File Name  : ORA_Control.hpp
Description:
****************************************************************/

#ifndef ORA_CONTROL_H
#define ORA_CONTROL_H
  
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

bool ORA_Control_Init(void);
void ORA_Control_Loop(void);
bool ORA_Control_GetEstopState(void);
void ORA_Control_SetEstopState(bool state);
bool ORA_Control_GetAutonState(void);
void ORA_Control_SetAutonState(bool state);

#endif // ORA_CONTROL_H