/****************************************************************
File Name  : flags.hpp
Description:
****************************************************************/

#ifndef FLAGS_HPP
#define FLAGS_HPP

/****************************************************************
*   INCLUDES
****************************************************************/

#include <Arduino.h>
#include <stdint.h>

/****************************************************************
*   DEFINES, CONSTANTS, ENUMS, STRUCTS
****************************************************************/

/*******************************
*   Defines
*******************************/

// Conditional compilation flags

// Set to 1 if printing data is wanted or features only needed for debugging
#define DEBUG 1

// Set to 1 if local encoder processing is wanted
#define LOCAL_ENCODER_PROCESSING 0

const bool IMU_PRINT_ACCEL = true;
const bool IMU_PRINT_GYRO = true;
const bool IMU_PRINT_QUAT = true;

#endif // FLAGS_HPP