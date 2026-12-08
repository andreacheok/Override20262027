#pragma once
#include "main.h"

extern pros::Controller master;

extern pros::MotorGroup left_mg;
extern pros::MotorGroup right_mg;

//extern pros::Motor intake;

extern pros::MotorGroup lift;
extern pros::Motor toggle;

extern pros::adi::DigitalOut claw;

extern pros::Imu imu;
extern pros::Rotation rotation_sensor;
extern pros::Rotation rotation_sensor2;

//helper functions

void turnToHeading(double targetDeg);
void driveDistance(double inches);
