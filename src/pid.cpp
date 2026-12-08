#include "utils/pid.hpp"
#include "utils/math-utils.hpp"
#include "pros/rtos.hpp"
#include <cmath>

namespace utils{
    
PID::PID(const PIDConfig& cfg) : cfg_(cfg) {reset();}

void PID::reset() {
    integral_ = 0.0;  //"_" means this belongs to the class
    prevError_ = 0.0;
    firstRun_ = true;
    inTolerance_ = false;
    startTimeMs_ = lastTimeMs_ = pros::millis();
}

double PID::calculate(double error){
    uint32_t now = pros::millis();
    double dt= (now - lastTimeMs_) / 1000.0; //dt is the time since the last loop, converted to seconds
    lastTimeMs_ = now;
    if (dt <= 0.0) dt = 0.010; //prevent divide by zero, assume 10ms if no time has passeed
//integral
    if (cfg_.integralZone > 0.0 && std::fabs(error) > cfg_.integralZone){
        integral_= 0.0; //reset integral if outside of zone
    } else {
        integral_ += error * dt; //integral is the sum of error over time
    }
    if (cfg_.kI != 0.0) {
        double lim = cfg_.maxIntegral / std::fabs(cfg_.kI);
        integral_=mathutil::clamp(integral_, -lim, lim); //prevent windup
    }
//derivative
    double derivative = firstRun_ ? 0.0 : (error - prevError_) / dt; //one line if/else statement, if first run, derivative is 0, else compute derivative
    //how fast error is shrinking; on first error their is no previous error, so we use 0 to avoid a big false spike
    firstRun_= false;
    prevError_ = error;
//when to settle
    if (mathutil::withinTolerance(error, 0.0, cfg_.exitTolerance)) { //is the error within a tolerance of 0.0? if so, we are in tolerance
        if (!inTolerance_) {inTolerance_ = true; toleranceSinceMs_ = now;}
    } else {
        inTolerance_ = false;
    }
    
    double out= cfg_.kP * error + cfg_.kI * integral_ + cfg_.kD * derivative; //PID formula
    return mathutil::clamp(out, -cfg_.outputMax, cfg_.outputMax); //limit output to max voltage
}

bool PID::isSettled() const {
    return inTolerance_ && (pros::millis() - toleranceSinceMs_ >= cfg_.settleTimeMs);
}

bool PID::isTimedOut() const {
    return (pros::millis() - startTimeMs_ >= cfg_.timeoutMs);
}

}