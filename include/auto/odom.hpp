#pragma once
// One-pod odometry: a forward-facing tracking wheel + the IMU.
//
// Field frame (matches your readHeading(), compass style):
//   +y = straight ahead at start, +x = to the right
//   heading 0 = +y, positive = clockwise, range 0..360 degrees
// Units: inches and degrees.

namespace odom {

struct Pose {
    double x;        // inches
    double y;        // inches
    double heading;  // degrees, 0..360, clockwise positive
};

// Call once in initialize(), AFTER imu.reset(true). Starts the background task.
void start();

// Thread-safe copy of the current pose.
Pose getPose();

// Set the pose (use at the start of auto, e.g. setPose(0, 0, 0)).
void setPose(double x, double y, double headingDeg);

// Total signed distance the pod wheel has rolled since start (for calibration).
double podDistanceIn();

}  // namespace odom
