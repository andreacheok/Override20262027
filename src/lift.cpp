/*#include "auto/lift.h"

#include <algorithm>
#include <atomic>
#include <cmath>

// Your existing lift motor group (named "lift"). It must be defined once at global scope
// (e.g. in main.cpp) as:  pros::MotorGroup lift({...});
extern pros::MotorGroup lift;

namespace lift_ctl {

// ================= EDIT THESE =================
static constexpr int8_t LIFT_ROT_PORT = 20;       // rotation sensor port
static constexpr bool LIFT_ROT_REVERSED = false;  // flip if height goes NEGATIVE when lift goes up

static constexpr double kP = 0.03;  // volts per degree of error  (tune second)
static constexpr double kG = 0.0;   // volts that hold the lift still (tune first)

static constexpr double MAX_UP_V = 12.0;
static constexpr double MAX_DOWN_V = 6.0;         // gentler descent protects chain/stages
static constexpr double DEADBAND = 3.0;           // degrees; inside this we just apply kG
static constexpr double BOTTOM_REST_ZONE = 15.0;  // near bottom with a bottom target -> motors off
// ===============================================

static pros::Rotation rot(LIFT_ROT_PORT);
static std::atomic<double> g_height{0.0};
static std::atomic<double> g_target{0.0};
static std::atomic<bool> g_active{false};

static void send_volts(double volts) {
  volts = std::clamp(volts, -12.0, 12.0);
  lift.move_voltage(static_cast<int32_t>(volts * 1000.0));
}

// Only control the lift during autonomous. At a competition, this automatically
// stays out of the way in driver control even if stop() is forgotten.
static bool allowed_to_run() {
  if (!g_active) return false;
  if (pros::competition::is_connected() && !pros::competition::is_autonomous()) return false;
  return true;
}

static void control_task() {
  while (true) {
    int32_t raw = rot.get_position();
    if (raw == PROS_ERR) {  // bad read: do nothing this cycle
      if (allowed_to_run()) send_volts(0.0);
      pros::delay(10);
      continue;
    }
    double h = raw / 100.0;  // centidegrees -> degrees
    g_height = h;

    if (!allowed_to_run()) {  // never touch the motors outside autonomous
      pros::delay(10);
      continue;
    }

    double tgt = g_target;
    double err = tgt - h;
    double volts = (std::fabs(err) < DEADBAND) ? kG : kP * err + kG;
    volts = std::clamp(volts, -MAX_DOWN_V, MAX_UP_V);

    // Resting on the bottom stop: don't fight it.
    if (tgt <= MIN_HEIGHT + 1.0 && h <= MIN_HEIGHT + BOTTOM_REST_ZONE) volts = 0.0;

    // Soft limits
    if (h >= MAX_HEIGHT && volts > kG) volts = kG;
    if (h <= MIN_HEIGHT && volts < 0.0) volts = 0.0;

    send_volts(volts);
    pros::delay(10);
  }
}

void init() {
  rot.set_data_rate(5);
  rot.set_reversed(LIFT_ROT_REVERSED);
  rot.reset_position();  // lift must be at the bottom right now
  g_height = 0.0;
  g_target = 0.0;
  g_active = false;
  static pros::Task task(control_task);
}

void set_target(double degrees) {
  g_target = std::clamp(degrees, MIN_HEIGHT, MAX_HEIGHT);
  g_active = true;
}

void stop() { g_active = false; }

double height() { return g_height; }
double target() { return g_target; }

bool settled(double tolerance) {
  return g_active && std::fabs(g_target - g_height) < tolerance;
}

bool wait_until_settled(int timeout_ms, double tolerance) {
  int waited = 0;
  while (!settled(tolerance) && waited < timeout_ms) {
    pros::delay(10);
    waited += 10;
  }
  return settled(tolerance);
}

}  // namespace lift_ctl
  */


#include "auto/lift.h"

#include <algorithm>
#include <cmath>

// Your existing lift motor (group). Must be defined once at global scope, e.g.
//   pros::MotorGroup lift({...});
extern pros::MotorGroup lift;

namespace lift_ctl {

// ================= EDIT THESE =================
static constexpr int UP_RPM   = 200;  // max speed going up   (<= your cartridge's rpm: 100 red / 200 green / 600 blue)
static constexpr int DOWN_RPM = 100;   // gentler going down, protects chain/stages
// ===============================================

static double g_target = 0.0;

void init() {
  lift.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
  lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
  lift.tare_position();  // lift must be at the bottom right now
  g_target = 0.0;
}

void set_target(double degrees) {
  g_target = std::clamp(degrees, MIN_HEIGHT, MAX_HEIGHT);
  // NEW: PRINT A WARNING WHEN A TARGET IS CAPPED, SO A BAD LIMIT CAN'T HIDE AGAIN
  if (g_target != degrees) printf("lift_ctl: target %.0f clamped to %.0f\n", degrees, g_target);
  int rpm = (g_target < height()) ? DOWN_RPM : UP_RPM;
  lift.move_absolute(g_target, rpm);
}

void stop() {
  lift.move_velocity(0);  // cancels the position move; brake hold keeps it in place
}

double height() { return lift.get_position(); }
double target() { return g_target; }

bool settled(double tolerance) {
  return std::fabs(g_target - height()) < tolerance;
}

bool wait_until_settled(int timeout_ms, double tolerance) {
  // NEW: EXTEND THE TIMEOUT IF THE MOVE PHYSICALLY CAN'T FINISH IN THE TIME GIVEN
  // (200 RPM = 1200 DEG/S, 100 RPM = 600 DEG/S, +30% MARGIN +300 MS)
  double dist = std::fabs(g_target - height());
  int rpm = (g_target < height()) ? DOWN_RPM : UP_RPM;
  int needed = static_cast<int>(dist / (rpm * 6.0) * 1000.0 * 1.3) + 300;
  if (timeout_ms < needed) timeout_ms = needed;

  int waited = 0;
  double lastPos = height();   // NEW
  int stillMs = 0;             // NEW
  while (!settled(tolerance) && waited < timeout_ms) {
    pros::delay(10);
    waited += 10;

    // NEW: STALL PROTECTION. IF THE LIFT HASN'T MOVED FOR 0.4 S BEFORE REACHING ITS TARGET
    // (HARD STOP, JAM), HOLD WHERE IT IS INSTEAD OF PUSHING AGAINST IT, AND PRINT THE POSITION
    if (waited % 100 == 0) {
      double pos = height();
      stillMs = (std::fabs(pos - lastPos) < 2.0) ? stillMs + 100 : 0;
      lastPos = pos;
      if (waited > 500 && stillMs >= 400) {
        printf("lift_ctl: stalled at %.0f (target was %.0f)\n", pos, g_target);
        g_target = pos;
        lift.move_absolute(g_target, UP_RPM);
        return false;
      }
    }
  }
  return settled(tolerance);
}

}  // namespace lift_ctl