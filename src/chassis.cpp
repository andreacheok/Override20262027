//functions for turning and driving
#include "robotconfig.h"
#include "utils/math-utils.hpp"
#include "utils/pid.hpp"
#include <cmath>
#include <climits>
#include "auto/chassis.hpp"

constexpr double DRIVE_SCALE = 24.0 / 18.85;   // about 1.273, true inches / printed inches

double drivePositionIn() { //func is priv to this file
    auto avg = [](const std::vector<double>& v){ //lambda function to compute the average of a vector
        double s = 0; for (double x : v) s += x; return s / v.size();
    };
    double units = (avg(left_mg.get_position_all()) + avg(right_mg.get_position_all())) / 2.0; //returns a list (std::vector) with the position of every motor in the group
    //average each side, then average the two side
return mathutil::unitsToInches(units) * DRIVE_SCALE;
}

constexpr double IMU_SCALE = 360 / 356.8;

static double readHeading() {
  double h = imu.get_heading();
    return mathutil::wrap360(imu.get_rotation() * IMU_SCALE);
}

void turnToHeading(double targetDeg) {
    utils::PIDConfig cfg;
    cfg.kP = 0.11; //0.11
    cfg.kI = 0.0;
    cfg.kD = 0.0015;
    cfg.exitTolerance = 1.5;
    utils::PID pid(cfg);

while (!pid.isDone()) { //loop repeats until PID says its settled or timed out
    double error = mathutil::angleError(targetDeg, readHeading());
    double voltage = pid.calculate(error);
    left_mg.move_voltage(mathutil::voltsToMillivolts(voltage));
    right_mg.move_voltage(mathutil::voltsToMillivolts(-voltage));
    pros::delay(10);
    }
    left_mg.brake();
    right_mg.brake();
}

void driveDistance (double In) {
    utils::PIDConfig driveCfg;
    driveCfg.kP = 0.9; 
    driveCfg.kD = 0.0;  
    driveCfg.exitTolerance = 0.5;  

    utils::PIDConfig headCfg;
    headCfg.kP = 0.3;
    headCfg.outputMax = 9.0;

    utils::PID drivePid(driveCfg), headPid(headCfg);
//drive PID handles distance, head PID keeps it driving straight
    left_mg.tare_position(); //resets encoders to zero
    right_mg.tare_position();
    const double startHeading = readHeading(); //cant change afterwards

while (!drivePid.isDone()) {
    double fwd = drivePid.calculate(In - drivePositionIn()); //forward voltage (target distance - distance traveled)
    printf("%u,%.2f,%.2f\n", (unsigned)pros::millis(), In - drivePositionIn(), fwd);  // NEW: LOG TIME, DISTANCE ERROR (IN), AND FORWARD VOLTAGE
    double turn = headPid.calculate(mathutil::angleError(startHeading, readHeading())); //small corrections
    left_mg.move_voltage(mathutil::voltsToMillivolts(fwd + turn));
    right_mg.move_voltage(mathutil::voltsToMillivolts(fwd - turn));
    pros::delay(10);
    }
    left_mg.brake();
    right_mg.brake();
}

