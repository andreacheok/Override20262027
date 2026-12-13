#include "main.h"
#include "robotconfig.h"          // for `imu`
#include "utils/math-utils.hpp"   // for mathutil::wrap360
#include "auto/odom.hpp"
#include <cmath>
#include <mutex>

namespace odom {

// ======================= EDIT THESE =======================
constexpr int    POD_PORT        = 1;      // V5 Rotation Sensor port of the odom pod
constexpr bool   POD_REVERSED    = false;  // set true if rolling forward gives NEGATIVE distance
constexpr double POD_DIAMETER_IN = 2.0;    // measure it, then fine-tune with the 48 in push test
constexpr double POD_OFFSET_IN   = 0.0;    // sideways offset from the center of rotation,
                                           // + = pod is to the RIGHT of center. 0 if truly centered.
constexpr double IMU_SCALE       = 360 / 356.8;  // keep identical to the one in chassis.cpp
constexpr uint32_t LOOP_MS       = 10;
// ==========================================================

constexpr double PI = 3.14159265358979323846;
constexpr double DEG2RAD = PI / 180.0;

static pros::Rotation pod(POD_PORT);
static pros::Mutex mtx;

static double x_ = 0.0, y_ = 0.0;   // inches
static double theta_ = 0.0;         // radians, clockwise positive, NOT wrapped
static double podTotalIn_ = 0.0;    // total pod travel, for calibration

static double lastPodDeg_ = 0.0;
static double lastRotDeg_ = 0.0;
static bool started_ = false;

// Returns false if either sensor gave a bad reading this loop.
static bool readSensors(double& podDeg, double& rotDeg) {
    int32_t raw = pod.get_position();             // centidegrees
    double rot = imu.get_rotation();              // degrees, continuous
    if (raw == PROS_ERR || !std::isfinite(rot)) return false;
    podDeg = raw / 100.0;
    rotDeg = rot * IMU_SCALE;
    return true;
}

static void loop() {
    while (true) {
        double podDeg, rotDeg;
        if (readSensors(podDeg, rotDeg)) {
            // distance the pod wheel rolled since last loop (inches)
            double dPod = (podDeg - lastPodDeg_) / 360.0 * PI * POD_DIAMETER_IN;
            // change in heading since last loop (radians, clockwise positive)
            double dTheta = (rotDeg - lastRotDeg_) * DEG2RAD;
            lastPodDeg_ = podDeg;
            lastRotDeg_ = rotDeg;

            // Turning moves an off-center pod along an arc of radius POD_OFFSET_IN.
            // Remove that so we are left with the travel of the robot's center.
            double dCenter = dPod + POD_OFFSET_IN * dTheta;

            // Robot center follows a small arc; convert arc length to straight chord.
            double chord = (std::fabs(dTheta) < 1e-6)
                               ? dCenter
                               : dCenter * std::sin(dTheta / 2.0) / (dTheta / 2.0);

            std::lock_guard<pros::Mutex> lock(mtx);
            double thetaMid = theta_ + dTheta / 2.0;   // average heading over this step
            x_ += chord * std::sin(thetaMid);          // heading 0 = +y, clockwise positive
            y_ += chord * std::cos(thetaMid);
            theta_ += dTheta;
            podTotalIn_ += dPod;
        }
        pros::delay(LOOP_MS);
    }
}

void start() {
    if (started_) return;
    started_ = true;
    pod.set_reversed(POD_REVERSED);
    pod.reset_position();
    pros::delay(50);                                   // let the sensor settle
    double podDeg, rotDeg;
    if (readSensors(podDeg, rotDeg)) {
        lastPodDeg_ = podDeg;
        lastRotDeg_ = rotDeg;
    }
    static pros::Task task(loop);                      // runs for the life of the program
}

Pose getPose() {
    std::lock_guard<pros::Mutex> lock(mtx);
    return Pose{x_, y_, mathutil::wrap360(theta_ / DEG2RAD)};
}

void setPose(double x, double y, double headingDeg) {
    std::lock_guard<pros::Mutex> lock(mtx);
    x_ = x;
    y_ = y;
    theta_ = headingDeg * DEG2RAD;
}

double podDistanceIn() {
    std::lock_guard<pros::Mutex> lock(mtx);
    return podTotalIn_;
}

}  // namespace odom
