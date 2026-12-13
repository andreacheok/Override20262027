/*#pragma once
#include "main.h"

// Autonomous-only lift controller (namespace lift_ctl): voltage = kP * error + kG, using the V5 rotation sensor.
// Heights are in SENSOR DEGREES from the bottom hard stop (0 = fully down).
// Driver control is untouched: this only runs during autonomous.

namespace lift_ctl {

// ---- EDIT THESE after measuring on your robot ----
constexpr double MIN_HEIGHT = 0.0;     // bottom limit (degrees)
constexpr double MAX_HEIGHT = 1000.0;  // top limit (degrees) - a bit below the real top

constexpr double BOTTOM = 0.0;
constexpr double LOW_POS    = 300.0;
constexpr double MID_POS    = 600.0;
constexpr double HIGH_POS   = 950.0;
// ---------------------------------------------------

// Call once from initialize(). Lift must be fully down when the program starts.
void init();

// Go to a height and hold it. Starts controlling the lift if it wasn't already.
void set_target(double degrees);

// Give the lift back to your driver code. Call at the end of your autonomous routine.
void stop();

double height();   // current height, degrees
double target();   // current target, degrees

bool settled(double tolerance = 10.0);
// Blocks until within tolerance or the timeout passes. Returns true if settled.
bool wait_until_settled(int timeout_ms = 2000, double tolerance = 10.0);

}  // namespace lift_ctl
*/

#pragma once
#include "main.h"

// Autonomous-only lift using the motor's BUILT-IN position control (move_absolute)
// plus brake hold. No tuning. Heights are MOTOR-ENCODER DEGREES from the bottom
// (0 = fully down). Namespace: lift_ctl.

namespace lift_ctl {

// ---- EDIT THESE after measuring on your robot ----
constexpr double MIN_HEIGHT = 0.0;     // bottom limit (motor degrees)
constexpr double MAX_HEIGHT = 4000.0;  // CHANGED: WAS 1000. EVERY TARGET WAS BEING CLAMPED TO THIS. KEEP IT ABOVE YOUR HIGHEST TARGET BUT BELOW THE REAL TOP

constexpr double BOTTOM   = 0.0;
constexpr double SCORE_POS  = 800.0;
constexpr double STACK2_POS  = 1200.0;
constexpr double STACK3_POS = 2000.0;
constexpr double HIGH_POS = 3000.0;    // CHANGED: WAS 8000 (UNREACHABLE BEFORE BECAUSE OF THE CLAMP, SO 3000 WAS NEVER ACTUALLY TESTED)
// ---------------------------------------------------

// Call once from initialize(). Lift must be fully down when the program starts
// (that is what sets zero).
void init();

// Move to a height (motor degrees) and hold it. Returns immediately.
void set_target(double degrees);

// Cancel the move and release control. Call at the end of your autonomous routine.
void stop();

double height();   // current height, motor degrees
double target();   // current target

bool settled(double tolerance = 10.0);
// Blocks until within tolerance or the timeout passes. Returns true if it arrived.
bool wait_until_settled(int timeout_ms = 2000, double tolerance = 10.0);

}  // namespace lift_ctl
