#pragma once
#include <cstdint>
#include <cmath>

namespace utils {
    struct PIDConfig {
        double kP = 0.0;
        double kI = 0.0;
        double kD = 0.0;

        double integralZone = 0.0;
        double maxIntegral = 0.0; //max |I value| in volts to prevent windup
        double outputMax = 12.0; //volts */
        double minOutput = 0.0; //volts, to overcome static friction
        double exitTolerance = 0.5; //acceptabl error in deg or inches
        uint32_t settleTimeMs = 100; //stay in tolerance for this long
        uint32_t timeoutMs = 3000; 
    };

    class PID {
        public:
            explicit PID(const PIDConfig& cfg);
            void reset(); //clears stored mem of integral/etc.
            double calculate(double error); //returns voltage to command, given the current error
            double calculate(double error, double errorRate);
            bool isSettled() const;
            bool isTimedOut() const;
            bool isDone() const {return isSettled() || isTimedOut();} // || means or

            PIDConfig cfg_; //"_" means this belongs to the class

            double integral_ = 0.0;
            double prevError_ = 0.0;
            bool firstRun_ = true; //so first loop does compute bad derivative
            bool inTolerance_ = false;
            uint32_t lastTimeMs_ = 0;
            uint32_t startTimeMs_ = 0;
            uint32_t toleranceSinceMs_ = 0;
    };
}