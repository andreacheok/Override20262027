#include "main.h"
#include "auto/autoselector.hpp"
#include "auto/autoroutines.hpp"
#include "robotconfig.h"
#include "utils/math-utils.hpp"
#include "utils/pid.hpp"
#include "auto/lift.h" 


void initialize() {
	pros::lcd::initialize();
	autoselector::init();
	imu.reset(true);
	imu.set_heading(0);
	claw.set_value(true);
	left_mg.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);
	right_mg.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);

  	left_mg.set_brake_mode_all(pros::MotorBrake::hold);
  	right_mg.set_brake_mode_all(pros::MotorBrake::hold);

	lift_ctl::init();
}

void disabled() {}

void competition_initialize() {}

void driveForwardBack() {
	left_mg.set_brake_mode_all(pros::MotorBrake::brake);
	right_mg.set_brake_mode_all(pros::MotorBrake::brake);

	left_mg.move_voltage(-12000);
	right_mg.move_voltage(-12000);
	pros::delay(600);               // forward time: adjust for distance

	left_mg.move_voltage(12000);
	right_mg.move_voltage(12000);
	pros::delay(900);    

	left_mg.move_voltage(-12000);
	right_mg.move_voltage(-12000);
	pros::delay(600);               // forward time: adjust for distance

	left_mg.move_voltage(12000);
	right_mg.move_voltage(12000);
	pros::delay(900);
 
	left_mg.brake();
	right_mg.brake(); 
} 

void autonomous() {

	//tuning(); 
	//hardcoded_skills();
	hardcoded_redleft();
	//blue_right();
	//driveForwardBack();
		 /*witch (autoselector::get()) {
		case autoselector::Routine::red_left:     break;  // TODO: call your routine
		case autoselector::Routine::red_right:    break;
		case autoselector::Routine::blue_left:    break;
		case autoselector::Routine::blue_right:   break;
		case autoselector::Routine::skills:       break;
		case autoselector::Routine::quick_skills: break;
		*/
	}

void opcontrol() {
	pros::lcd::print(0, "lift: %.0f", lift_ctl::height());

	left_mg.set_brake_mode_all(pros::MotorBrake::brake);
	right_mg.set_brake_mode_all(pros::MotorBrake::brake);

	lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

	bool claw_extended = false;

	while (true) {

		float throttle = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		if (throttle < 5 && throttle > -5) {
			throttle = 0;
		}
		throttle = throttle / 1.27f;

		float turn = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);      
		if (turn < 5 && turn > -5) {
			turn = 0;
		}
		turn = turn / 1.27f;

		throttle = pow(throttle, 3) / 10000;
		turn = pow(turn, 3) / 10000;

		float leftpow = throttle - turn;
		float rightpow = throttle + turn;

		if (leftpow == 0) {
			left_mg.brake();
		}

		if (rightpow == 0) {
			right_mg.brake();
		} 

		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
      	lift.move_voltage(12000);    // up
    	} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
      	lift.move_voltage(-12000);   // down
    	} else {
      	lift.brake();                // hold in place
    	}
		
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
			claw_extended = !claw_extended;
			claw.set_value(claw_extended);
		}

		if(master.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
			toggle.move_voltage(12000);
		} else if(master.get_digital(pros::E_CONTROLLER_DIGITAL_Y)) {
			toggle.move_voltage(-12000);
		} else {
			toggle.brake();
		}

		left_mg.move_voltage(leftpow * 120);
		right_mg.move_voltage(rightpow * 120);

		pros::delay(20);
	}
}
