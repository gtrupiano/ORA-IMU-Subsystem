/****************************************************************
*   File Name  : GPIO_Driver.cpp
*   Description:
****************************************************************/

/****************************************************************
*   INCLUDES
****************************************************************/

#include "GPIO_Driver.hpp"

/****************************************************************
*   DEFINES, CONSTANTS
****************************************************************/

const uint8_t ESTOP_PIN = 25;
const uint8_t AUTON_PIN = 26;

/****************************************************************
*   GLOBAL VARIABLES
****************************************************************/

/****************************************************************
*   LOCAL VARIABLES (declare as static)
****************************************************************/

/****************************************************************
*   LOCAL FUNCTION PROTOTYPES (declare as static)
****************************************************************/

static void initPins(void);

/****************************************************************
*   GLOBAL FUNCTIONS
****************************************************************/

/**************************************************
*   Function: GPIO_Driver_Init
*   Description:
**************************************************/

void GPIO_Driver_Init(void)
{
    initPins();
}


/**************************************************
*   Function: GPIO_Driver_GetEstopState
*   Description:
**************************************************/

bool GPIO_Driver_GetEstopState(void)
{
    return digitalRead(ESTOP_PIN);
}


/**************************************************
*   Function: GPIO_Driver_SetEstopState
*   Description:
**************************************************/

void GPIO_Driver_SetEstopState(bool state)
{
    if(state)
    {
        digitalWrite(ESTOP_PIN, HIGH);
    }
    else
    {
        digitalWrite(ESTOP_PIN, LOW);
    }
}


/**************************************************
*   Function: GPIO_Driver_GetAutonState
*   Description:
**************************************************/

bool GPIO_Driver_GetAutonState(void)
{
    return digitalRead(AUTON_PIN);
}


/**************************************************
*   Function: GPIO_Driver_SetAutonState
*   Description:
**************************************************/

void GPIO_Driver_SetAutonState(bool state)
{
    if(state)
    {
        digitalWrite(AUTON_PIN, HIGH);
    }
    else
    {
        digitalWrite(AUTON_PIN, LOW);
    }
}


/****************************************************************
*   LOCAL FUNCTIONS
****************************************************************/

/**************************************************
*   Function: initPins
*   Description: 
**************************************************/

static void initPins(void)
{
    pinMode(ESTOP_PIN, OUTPUT);
    pinMode(AUTON_PIN, OUTPUT);
}