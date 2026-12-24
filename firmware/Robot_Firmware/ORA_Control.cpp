/****************************************************************
*   File Name  : ORA_Control.cpp
*   Description:
****************************************************************/

/****************************************************************
*   INCLUDES
****************************************************************/

#include "GPIO_Driver.hpp"
#include "ORA_Control.hpp"

/****************************************************************
*   DEFINES, CONSTANTS
****************************************************************/

const uint16_t AUTON_TOGGLE_PERIOD_MS = 500;

/****************************************************************
*   GLOBAL VARIABLES
****************************************************************/

/****************************************************************
*   LOCAL VARIABLES (declare as static)
****************************************************************/

static bool estopState = true;

static bool autonState = false;
static bool autonToggleState = false;
static unsigned long lastAutonToggleTime = 0;

/****************************************************************
*   LOCAL FUNCTION PROTOTYPES (declare as static)
****************************************************************/

static void toggleAutonLight(void);

/****************************************************************
*   GLOBAL FUNCTIONS
****************************************************************/

/**************************************************
*   Function: ORA_Control_Init
*   Description:
**************************************************/

bool ORA_Control_Init(void)
{
    // Configure all GPIO pins
    GPIO_Driver_Init();

    // Set the last time to a known time
    lastAutonToggleTime = millis();

    // In the future, there will motor control processing initialization here.

    // Depending on the initialization, return based on the success of the initialization (right now it's just true since GPIO is always true)
    return true; // TODO: change to be based on init conditions that are true or false
}


/**************************************************
*   Function: ORA_Control_Loop
*   Description:
**************************************************/

void ORA_Control_Loop(void)
{
    // Either toggle or disable Auton light based on commanded state
    if(autonState)
    {
        toggleAutonLight();
    }
    else
    {
        autonToggleState = false;
        lastAutonToggleTime = millis();
        GPIO_Driver_SetAutonState(false);
    }

    // In the future, this loop will be a task and can be used for handling motor control processing.
}


/**************************************************
*   Function: ORA_Control_GetEstopState
*   Description:
**************************************************/

bool ORA_Control_GetEstopState(void)
{
    return estopState;
}


/**************************************************
*   Function: ORA_Control_SetEstopState
*   Description:
**************************************************/

void ORA_Control_SetEstopState(bool state)
{
    estopState = state;
    GPIO_Driver_SetEstopState(state);
}


/**************************************************
*   Function: ORA_Control_GetAutonState
*   Description:
**************************************************/

bool ORA_Control_GetAutonState(void)
{
    return autonState;
}


/**************************************************
*   Function: ORA_Control_SetAutonState
*   Description:
**************************************************/

void ORA_Control_SetAutonState(bool state)
{
    // This will allow the toggling auton light to be enabled
    autonState = state;
}


/****************************************************************
*   LOCAL FUNCTIONS
****************************************************************/

/**************************************************
*   Function: toggleAutonLight
*   Description:
**************************************************/

static void toggleAutonLight(void)
{
    unsigned long currentTime = millis();

    // Inverses the state of Auton light every X ms
    if((currentTime - lastAutonToggleTime) >= AUTON_TOGGLE_PERIOD_MS)
    {
        autonToggleState = !autonToggleState;
        lastAutonToggleTime = currentTime;

        GPIO_Driver_SetAutonState(autonToggleState);
    }
}