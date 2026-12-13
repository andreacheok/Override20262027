#include "main.h"
#include "robotconfig.h"
#include "auto/chassis.hpp"
#include "auto/autoroutines.hpp"
#include "auto/autoselector.hpp"
#include "utils/pid.hpp"
#include "utils/math-utils.hpp"   // add to the includes at the top if it isn't there already
#include "auto/lift.h"

// ---------- Hard-coded helpers (no PID of our own, no IMU) ----------
namespace {
constexpr int DRIVE_VEL = 300;      // motor rpm (blue max is 600)
constexpr int TURN_VEL  = 200;

void wait_for_drive(double target_units, int timeout_ms) {
  int t = 0;
  while (t < timeout_ms) {
    if (mathutil::withinTolerance(left_mg.get_position(0), target_units, 10)) break;
    pros::delay(10);
    t += 10;
  }
  left_mg.brake();
  right_mg.brake();
  pros::delay(100);
}

// inches > 0 = forward, < 0 = backward
void drive_in(double inches, int timeout_ms = 3000) {
  double units = mathutil::inchesToUnits(inches);
  left_mg.tare_position();
  right_mg.tare_position();
  left_mg.move_relative(units, DRIVE_VEL);
  right_mg.move_relative(units, DRIVE_VEL);
  wait_for_drive(units, timeout_ms);
}

// degrees > 0 = turn right (clockwise), < 0 = turn left
void turn_deg(double degrees, int timeout_ms = 2000) {
  double units = mathutil::inchesToUnits(mathutil::turnDegreesToWheelInches(degrees));
  left_mg.tare_position();
  right_mg.tare_position();
  left_mg.move_relative(units, TURN_VEL);
  right_mg.move_relative(-units, TURN_VEL);
  wait_for_drive(units, timeout_ms);
}
}  // namespace

void hardcoded_skills(){
    left_mg.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);
  right_mg.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);

  // 1) Forward and back, twice
  for (int i = 0; i < 2; i++) {
    drive_in(12);
    drive_in(-16);
  }

  drive_in(13);
  turn_deg(-90);
  lift_ctl::set_target(lift_ctl::SCORE_POS);   // returns immediately
  drive_in(24.5);
  lift_ctl::wait_until_settled(2000);   
  
  lift_ctl::set_target(lift_ctl::BOTTOM);
  lift_ctl::wait_until_settled(2000);
  claw.set_value(false);

  //drive_in(-25);

  

  //claw.set_value(false); temporary


  // 2) ~24 in forward
  //drive_in(16); //24in og temp

  // 3) Turn 45 left, then 24.5 in forward
 /*/ turn_deg(55); //-45
  drive_in(30); //24.5in o

  // 4) Extend claw
  claw.set_value(true);
  pros::delay(300);

  // 5) 45 -> 180 is 135 more in the same direction (left)
  turn_deg(-135); //-135

  // 6) Lift up while driving 24 in forward
  lift_ctl::set_target(lift_ctl::STACK2_POS);   // returns immediately
  drive_in(24);
  lift_ctl::wait_until_settled(2000);          // make sure it arrived

  // 7) Lower the lift, then retract the claw
  lift_ctl::set_target(lift_ctl::BOTTOM);
  lift_ctl::wait_until_settled(2000);
  claw.set_value(false);

  lift_ctl::stop();                           // release control at the end

*/
}

void hardcoded_redleft() {
  left_mg.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);
  right_mg.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);

  // 1) Forward and back, twice
  for (int i = 0; i < 2; i++) {
    drive_in(12);
    drive_in(-16);
  }
//
  drive_in(13);
  turn_deg(90);
  lift_ctl::set_target(lift_ctl::SCORE_POS);   // returns immediately
  drive_in(24.5);
  lift_ctl::wait_until_settled(2000);   
  
  lift_ctl::set_target(lift_ctl::BOTTOM);
  lift_ctl::wait_until_settled(2000);
  claw.set_value(false);

 // drive_in(-25);

  

  //claw.set_value(false); temporary


  // 2) ~24 in forward
  //drive_in(16); //24in og temp

  // 3) Turn 45 left, then 24.5 in forward
  /*turn_deg(-55); //-45
  drive_in(30); //24.5in o

  // 4) Extend claw
  claw.set_value(true);
  pros::delay(300);

  // 5) 45 -> 180 is 135 more in the same direction (left)
  turn_deg(135); //-135

  // 6) Lift up while driving 24 in forward
  lift_ctl::set_target(lift_ctl::SCORE_POS);   // returns immediately
  drive_in(24);
  lift_ctl::wait_until_settled(2000);          // make sure it arrived

  // 7) Lower the lift, then retract the claw
  lift_ctl::set_target(lift_ctl::BOTTOM);
  lift_ctl::wait_until_settled(2000);
  claw.set_value(false);

  lift_ctl::stop();       */                     // release control at the end

}


void red_left() {
// 1) Forward and back, twice
  for (int i = 0; i < 2; i++) {
    driveDistance(12, 8.0);
    pros::delay(100);
    driveDistance(-12, 8.0);
    pros::delay(100);
  }

  // 2) ~24 in forward
  driveDistance(24, 6.0);

  // 3) Turn 45, then 24.5 in forward
  turnToHeading(45); //left
  driveDistance(24.5, 4.0);

  // 4) Extend claw piston
  claw.set_value(true);
  pros::delay(300);

  // 5) Turn to 180 (absolute)
  turnToHeading(180);

  // 6) Lift up while driving 24 in forward
  lift_ctl::set_target(lift_ctl::SCORE_POS);   // returns immediately
  driveDistance(24, 6.0);
  lift_ctl::wait_until_settled(2000);          // make sure it arrived

  // 7) Lower the cascade, then retract the claw
  lift_ctl::set_target(lift_ctl::BOTTOM);
  lift_ctl::wait_until_settled(2000);
  claw.set_value(false);

  lift_ctl::stop();                            // release control at the end
}

void red_right() {

}

void blue_left() {

}

void blue_right() {
}

void quick_skills() {

}

void skills(){

}




void tuning(){
    /*turnToHeading(90); //heading is from its orginial position
    pros::delay(1000);
    turnToHeading(-90);*/
    driveDistance(24, 6.0);
    pros::delay(1000);
     //lift_ctl::set_target(lift_ctl::SCORE_POS);
     //lift_ctl::wait_until_settled(1000);
}

// TEMPORARY TEST: run for 20 s while you rotate the robot by hand
void imuTest() {
  printf("IMU TEST: push the robot CLOCKWISE by hand\n");
  double last = imu.get_heading();
  uint32_t start = pros::millis();

  while (pros::millis() - start < 20000) {
    double heading = imu.get_heading();
    double rotation = imu.get_rotation();
    double delta = mathutil::angleError(heading, last);   // shortest signed change, + = heading increased

    const char* dir = "still";
    if (delta > 0.5) dir = "heading INCREASING";
    else if (delta < -0.5) dir = "heading DECREASING";

    printf("heading: %7.2f  rotation: %8.2f  -> %s\n", heading, rotation, dir);

    last = heading;
    pros::delay(100);
  }
  printf("IMU TEST DONE\n");
}

void driveEncoderTest() {
    left_mg.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);   // SO YOU CAN PUSH IT
    right_mg.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    left_mg.tare_position();
    right_mg.tare_position();
    for (int i = 0; i < 75; i++) {   // ABOUT 15 SECONDS
        printf("dist: %.2f in\n", drivePositionIn());
        pros::delay(200);
    }
    auto g = left_mg.get_gearing_all();
    printf("gearset: %d (expect 2 = blue)\n", (int)g[0]);   // CHECKS THE GEARSET THE CODE THINKS THE MOTORS HAVE
}