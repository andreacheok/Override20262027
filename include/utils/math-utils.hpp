/* Unit conversions: degrees to radians and back, inches to wheel ticks or degrees, and ticks to inches. You’ll use these constantly in odometry.
Angle utilities: wrapping an angle to a fixed range (like -180 to 180), and finding the shortest signed difference between two headings. Turning PID breaks without this.
Clamping and limiting: keeping a value within min/max bounds, which you’ll use for motor power limits.
Sign and absolute value helpers, plus a simple “is this within tolerance of that” check.
Basic geometry: distance between two points and angle from one point to another, for driving to coordinates later.
Constants: pi and anything else you’d otherwise retype.
*/


/* robot measurements:
width: 12.5 inches
length: 15.5 inches
2.75" wheels
450rpm
10.375 track width*/

#pragma once
#include <cmath>

namespace mathutil {
 
// ---------------------------------------------------------------------------
// Robot constants
// Set encoder units explicitly in initialize() so UNITS_PER_MOTOR_REV is right:
//   motor.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);   // 360 per rev
// (If you use E_MOTOR_ENCODER_COUNTS instead, a blue cartridge is 300.)
// ---------------------------------------------------------------------------
namespace robot {
constexpr double WHEEL_DIAMETER_IN   = 2.75;
constexpr double TRACK_WIDTH_IN      = 10.375;  
constexpr double ROBOT_WIDTH_IN      = 12.5;
constexpr double ROBOT_LENGTH_IN     = 15.5;
constexpr double GEAR_RATIO          = 0.75;   
constexpr double UNITS_PER_MOTOR_REV = 360.0;  
constexpr double WHEEL_RPM           = 450.0;   
}  // namespace robot
 
// ---------------------------------------------------------------------------
// Basic constants and conversions
// ---------------------------------------------------------------------------
constexpr double PI = 3.14159265358979323846;
 
inline double toRad(double deg) { return deg * PI / 180.0; }
inline double toDeg(double rad) { return rad * 180.0 / PI; }
 
// ---------------------------------------------------------------------------
// General helpers
// ---------------------------------------------------------------------------
 
// Limit v to the range [lo, hi].
inline double clamp(double v, double lo, double hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}
 
// Sign of v: -1, 0, or 1.
inline int sgn(double v) { return (v > 0) - (v < 0); }
 
// Linear interpolation: t = 0 gives a, t = 1 gives b.
inline double lerp(double a, double b, double t) { return a + (b - a) * t; }
 
// Zero out values smaller than the threshold (joystick drift, tiny PID output).
inline double deadband(double v, double threshold) {
  return std::fabs(v) < threshold ? 0.0 : v;
}
 
// True if |a - b| <= tolerance.
inline bool withinTolerance(double a, double b, double tolerance) {
  return std::fabs(a - b) <= tolerance;
}
 
// ---------------------------------------------------------------------------
// Angles (degrees)
// Heading convention: 0 = straight ahead (+Y), positive = clockwise,
// which matches the inertial sensor's get_heading()/get_rotation().
// ---------------------------------------------------------------------------
 
// Wrap an angle to (-180, 180].
inline double wrap180(double deg) {
  deg = std::fmod(deg, 360.0);
  if (deg > 180.0) deg -= 360.0;
  if (deg <= -180.0) deg += 360.0;
  return deg;
}
 
// Wrap an angle to [0, 360).
inline double wrap360(double deg) {
  deg = std::fmod(deg, 360.0);
  if (deg < 0.0) deg += 360.0;
  return deg;
}
 
// Shortest signed turn from current to target (positive = clockwise).
inline double angleError(double targetDeg, double currentDeg) {
  return wrap180(targetDeg - currentDeg);
}
 
// ---------------------------------------------------------------------------
// Geometry (inches)
// ---------------------------------------------------------------------------
 
inline double distance(double x1, double y1, double x2, double y2) {
  return std::hypot(x2 - x1, y2 - y1);
}
 
// Heading (degrees, 0 = +Y, clockwise positive) from one point to another.
inline double angleToPoint(double x, double y, double targetX, double targetY) {
  return wrap360(toDeg(std::atan2(targetX - x, targetY - y)));
}
 
// Convert a movement in the robot's frame (localX = right, localY = forward)
// into field-frame deltas, given the robot's heading in degrees.
inline void localToGlobal(double localX, double localY, double headingDeg,
                          double& globalX, double& globalY) {
  const double h = toRad(headingDeg);
  globalX = localX * std::cos(h) + localY * std::sin(h);
  globalY = -localX * std::sin(h) + localY * std::cos(h);
}
 
// ---------------------------------------------------------------------------
// Drivetrain conversions
// ---------------------------------------------------------------------------
 
constexpr double WHEEL_CIRCUMFERENCE_IN = PI * robot::WHEEL_DIAMETER_IN;  // ~8.639 in
 
// Encoder units per wheel revolution (motor units / gear ratio).
constexpr double UNITS_PER_WHEEL_REV =
    robot::UNITS_PER_MOTOR_REV / robot::GEAR_RATIO;  // 480 for degrees
 
// Motor encoder units -> inches the wheel has traveled.
inline double unitsToInches(double units) {
  return units / UNITS_PER_WHEEL_REV * WHEEL_CIRCUMFERENCE_IN;
}
 
// Inches -> motor encoder units (for target positions).
inline double inchesToUnits(double inches) {
  return inches / WHEEL_CIRCUMFERENCE_IN * UNITS_PER_WHEEL_REV;
}
 
// Generic version for other sensors (tracking wheels, rotation sensors).
inline double ticksToInches(double ticks, double wheelDiameterIn,
                            double ticksPerRev, double gearRatio = 1.0) {
  return ticks / ticksPerRev * gearRatio * PI * wheelDiameterIn;
}
 
// Distance each wheel travels (inches) to turn in place by this many degrees.
inline double turnDegreesToWheelInches(double deg) {
  return toRad(deg) * (robot::TRACK_WIDTH_IN / 2.0);
}
 
// Heading change (degrees) from left/right wheel travel (inches).
// Positive = clockwise (right wheel travels less than left).
inline double headingChangeFromWheels(double leftIn, double rightIn) {
  return toDeg((leftIn - rightIn) / robot::TRACK_WIDTH_IN);
}
 
// Wheel speed (rpm) -> linear speed (inches per second).
inline double rpmToInchesPerSec(double rpm) {
  return rpm * WHEEL_CIRCUMFERENCE_IN / 60.0;
}
 
// ---------------------------------------------------------------------------
// Motor command conversions
// ---------------------------------------------------------------------------
 
// Percent (-100..100) -> millivolts for move_voltage (-12000..12000).
inline double percentToMillivolts(double percent) {
  return clamp(percent, -100.0, 100.0) * 120.0;
}

 inline double voltsToMillivolts(double volts) {
  return clamp(volts, -12.0, 12.0) * 1000.0;
}

// Joystick (-127..127) -> millivolts for move_voltage.
inline double joystickToMillivolts(double stick) {
  return clamp(stick, -127.0, 127.0) * (12000.0 / 127.0);
}
 
// Joystick response curve. curve = 1 is linear; higher values give finer
// control near center (try 1.5 to 2.5). Keeps the sign and the -127..127 range.
inline double joystickCurve(double stick, double curve = 3.0) {
  const double normalized = clamp(std::fabs(stick) / 127.0, 0.0, 1.0);
  return sgn(stick) * std::pow(normalized, curve) * 127.0;
}


 
}  // namespace mathutil