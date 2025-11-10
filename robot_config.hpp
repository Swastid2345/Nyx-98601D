#pragma once
#include "main.h"
#include "EZ-Template/drive/drive.hpp"

// All robot configuration functions and constants are declared here
namespace robot_config {
    // Drive configuration
    extern const std::initializer_list<int> DRIVE_LEFT_PORTS;   // Left drive motor ports
    extern const std::initializer_list<int> DRIVE_RIGHT_PORTS;  // Right drive motor ports
    extern const int IMU_PORT;                                  // IMU sensor port
    extern const double WHEEL_DIAMETER;                         // Drive wheel diameter in inches
    extern const double WHEEL_RPM;                             // Drive wheel RPM

    // Initialize the chassis with the configured settings
    ez::Drive& init_chassis();
    
    // Add your other subsystem configurations here
    // Example:
    // namespace intake {
    //     extern const int MOTOR_PORT;
    //     void init();
    // }
    
    // namespace lift {
    //     extern const int MOTOR_PORT;
    //     extern const int LIMIT_SWITCH_PORT;
    //     void init();
    // }
}