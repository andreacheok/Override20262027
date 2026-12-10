#include "main.h"
#include "robotconfig.h"
#include "auto/chassis.hpp"
#include "auto/autoroutines.hpp"
#include "auto/autoselector.hpp"
#include "utils/pid.hpp"
#include "utils/math-utils.hpp"   // add to the includes at the top if it isn't there already


void red_left() {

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
    turnToHeading(90);
    pros::delay(1000);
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