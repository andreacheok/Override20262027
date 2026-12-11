#include "robotconfig.h"

pros::Controller master(pros::E_CONTROLLER_MASTER);

pros::Imu imu({5});                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             

pros::MotorGroup right_mg({-11,-12,-13}, pros::MotorGears::blue); //* -11 back, -12 front, 13 5.5 front (claw)
pros::MotorGroup left_mg({14, 20, 19}, pros::MotorGears::blue); //* 14 back, 20 front, 19 5.5 

pros::MotorGroup lift({-8, 7}, pros::MotorGears::green); 
pros::Motor toggle({21}, pros::MotorGears::green); 
//pros::adi::DigitalOut claw_clamp({'A', true} );
pros::adi::DigitalOut claw('A', true); // {smart_port, adi_port}  //false = open, true = closed
pros::Rotation rotation_sensor({6});
pros::Rotation rotation_sensor2({16});
