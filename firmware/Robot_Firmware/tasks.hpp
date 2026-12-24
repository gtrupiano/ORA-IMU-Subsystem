/****************************************************************
File Name  : tasks.hpp
Description:
****************************************************************/

#ifndef TASKS_HPP
#define TASKS_HPP

/****************************************************************
*   INCLUDES
****************************************************************/

// Library Includes
#include <Arduino.h>
#include <stdint.h>

/****************************************************************
*   DEFINES, CONSTANTS, ENUMS, STRUCTS
****************************************************************/

/*******************************
*   Constants
*******************************/

const unsigned long CAN_TASK_PERIOD_MS = 10;
const unsigned long IMU_TASK_PERIOD_MS = 2; // Keeping fast to allow for short reads more frequently to allow for IMU task to not block schedule for a long time at once
const unsigned long CONTROL_TASK_PERIOD_MS = 75;

/*******************************
*   Enums
*******************************/

typedef enum
{
    CAN_TASK = 0,
    IMU_TASK,
    CONTROL_TASK,
    MAX_NUM_OF_TASKS
} Task_List_e;

/*******************************
*   Structures
*******************************/

typedef struct 
{
    // Time is in MS
    unsigned long period;
    unsigned long lastTime;
} Task_t;

#endif // TASKS_HPP