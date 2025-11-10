#include "robot_config.hpp"

namespace robot_config {
    // Drive Train Configuration
    const std::initializer_list<int> DRIVE_LEFT_PORTS = {1, 2, 3};    // Left motors (positive values)
    const std::initializer_list<int> DRIVE_RIGHT_PORTS = {-4, -5, -6}; // Right motors (negative to reverse)
    
    // Sensor Configuration
    namespace sensors {
        // Inertial Sensor (IMU)
        const int IMU_PORT = 7;  // IMU port number
        
        // Rotation Sensors for Odometry
        namespace rotation {
            // Port numbers (make these negative to reverse direction)
            const int LEFT_PORT = 8;    // Left tracking wheel rotation sensor
            const int RIGHT_PORT = 9;   // Right tracking wheel rotation sensor
            const int BACK_PORT = 10;   // Back tracking wheel rotation sensor
            
            // Tracking wheel measurements
            const double WHEEL_DIAMETER = 2.75;    // Tracking wheel diameter (inches)
            const double TRACK_WIDTH = 4.0;        // Distance from center of robot to tracking wheel (inches)
            
            // Whether each sensor is reversed
            const bool LEFT_REVERSED = false;
            const bool RIGHT_REVERSED = false;
            const bool BACK_REVERSED = false;
        }
    }

    // Chassis initialization
    ez::Drive& init_chassis() {
        // Create and configure the chassis
        static ez::Drive chassis(
            DRIVE_LEFT_PORTS,          // Left motors (first is used for sensing)
            DRIVE_RIGHT_PORTS,         // Right motors
            sensors::IMU_PORT,         // IMU port
            4.125,                     // Drive wheel diameter (inches)
            343                        // Drive wheel RPM
        );

        // Initialize tracking wheels for odometry
        pros::Rotation left_rotation(sensors::rotation::LEFT_PORT);
        pros::Rotation right_rotation(sensors::rotation::RIGHT_PORT);
        pros::Rotation back_rotation(sensors::rotation::BACK_PORT);
        
        // Reverse sensors if needed
        if (sensors::rotation::LEFT_REVERSED) left_rotation.reverse();
        if (sensors::rotation::RIGHT_REVERSED) right_rotation.reverse();
        if (sensors::rotation::BACK_REVERSED) back_rotation.reverse();

        // Configure chassis for odometry
        ez::tracking_wheel left_tracker(
            sensors::rotation::LEFT_PORT,
            sensors::rotation::WHEEL_DIAMETER,
            sensors::rotation::TRACK_WIDTH
        );
        
        ez::tracking_wheel right_tracker(
            sensors::rotation::RIGHT_PORT,
            sensors::rotation::WHEEL_DIAMETER,
            sensors::rotation::TRACK_WIDTH
        );
        
        ez::tracking_wheel back_tracker(
            sensors::rotation::BACK_PORT,
            sensors::rotation::WHEEL_DIAMETER,
            sensors::rotation::TRACK_WIDTH
        );

        // Set up odometry with tracking wheels
        chassis.odom_tracker_left_set(&left_tracker);
        chassis.odom_tracker_right_set(&right_tracker);
        chassis.odom_tracker_back_set(&back_tracker);

        // Basic chassis configuration
        chassis.opcontrol_curve_buttons_toggle(true);   // Enable curve adjustment buttons
        chassis.opcontrol_drive_activebrake_set(0.0);  // Set active brake (0.0 to disable)
        chassis.opcontrol_curve_default_set(0.0, 0.0); // Default curve values

        return chassis;
    }

    // Add your other subsystem configurations here
    // Example:
    // namespace intake {
    //     const int MOTOR_PORT = 8;
    //     
    //     void init() {
    //         // Initialize intake motor
    //         pros::Motor intake_motor(MOTOR_PORT);
    //         intake_motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    //     }
    // }
    
    // namespace lift {
    //     const int MOTOR_PORT = 9;
    //     const int LIMIT_SWITCH_PORT = 'A';
    //     
    //     void init() {
    //         // Initialize lift motor
    //         pros::Motor lift_motor(MOTOR_PORT);
    //         lift_motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    //         
    //         // Initialize limit switch
    //         pros::ADIDigitalIn limit_switch(LIMIT_SWITCH_PORT);
    //     }
    // }
}