#pragma region VEXcode Generated Robot Configuration
// Make sure all required headers are included.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>


#include "vex.h"

using namespace vex;

// Brain should be defined by default
brain Brain;


// START IQ MACROS
#define waitUntil(condition)                                                   \
  do {                                                                         \
    wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)
// END IQ MACROS


// Robot configuration code.
inertial BrainInertial = inertial();
motor LeftDriveSmart = motor(PORT9, 1, true);
motor RightDriveSmart = motor(PORT10, 1, false);
drivetrain Drivetrain = drivetrain(LeftDriveSmart, RightDriveSmart, 200, 173, 76, mm, 1);
controller Controller = controller();
motor RatchetMotorA = motor(PORT12, true);
motor RatchetMotorB = motor(PORT7, false);
motor_group Ratchet = motor_group(RatchetMotorA, RatchetMotorB);

touchled TouchLED = touchled(PORT8);
motor Lift = motor(PORT1, false);
motor Intake = motor(PORT6, true);
sonar Distance_Sensor = sonar(PORT2);


// generating and setting random seed
void initializeRandomSeed(){
  wait(100,msec);
  double xAxis = BrainInertial.acceleration(xaxis) * 1000;
  double yAxis = BrainInertial.acceleration(yaxis) * 1000;
  double zAxis = BrainInertial.acceleration(zaxis) * 1000;
  // Combine these values into a single integer
  int seed = int(
    xAxis + yAxis + zAxis
  );
  // Set the seed
  srand(seed); 
}



void vexcodeInit() {

  // Initializing random seed.
  initializeRandomSeed(); 
}


// define variable for remote controller enable/disable
bool RemoteControlCodeEnabled = true;
// define variables used for controlling motors based on controller inputs
bool DrivetrainLNeedsToBeStopped_Controller = true;
bool DrivetrainRNeedsToBeStopped_Controller = true;

// define a task that will handle monitoring inputs from Controller
int rc_auto_loop_function_Controller() {
  // process the controller input every 20 milliseconds
  // update the motors based on the input values
  while(true) {
    if(RemoteControlCodeEnabled) {
      
      // calculate the drivetrain motor velocities from the controller joystick axies
      // left = AxisA + AxisC
      // right = AxisA - AxisC
      int drivetrainLeftSideSpeed = Controller.AxisA.position() + Controller.AxisC.position();
      int drivetrainRightSideSpeed = Controller.AxisA.position() - Controller.AxisC.position();
      
      // check if the value is inside of the deadband range
      if (drivetrainLeftSideSpeed < 5 && drivetrainLeftSideSpeed > -5) {
        // check if the left motor has already been stopped
        if (DrivetrainLNeedsToBeStopped_Controller) {
          // stop the left drive motor
          LeftDriveSmart.stop();
          // tell the code that the left motor has been stopped
          DrivetrainLNeedsToBeStopped_Controller = false;
        }
      } else {
        // reset the toggle so that the deadband code knows to stop the left motor nexttime the input is in the deadband range
        DrivetrainLNeedsToBeStopped_Controller = true;
      }
      // check if the value is inside of the deadband range
      if (drivetrainRightSideSpeed < 5 && drivetrainRightSideSpeed > -5) {
        // check if the right motor has already been stopped
        if (DrivetrainRNeedsToBeStopped_Controller) {
          // stop the right drive motor
          RightDriveSmart.stop();
          // tell the code that the right motor has been stopped
          DrivetrainRNeedsToBeStopped_Controller = false;
        }
      } else {
        // reset the toggle so that the deadband code knows to stop the right motor next time the input is in the deadband range
        DrivetrainRNeedsToBeStopped_Controller = true;
      }
      
      // only tell the left drive motor to spin if the values are not in the deadband range
      if (DrivetrainLNeedsToBeStopped_Controller) {
        LeftDriveSmart.setVelocity(drivetrainLeftSideSpeed, percent);
        LeftDriveSmart.spin(forward);
      }
      // only tell the right drive motor to spin if the values are not in the deadband range
      if (DrivetrainRNeedsToBeStopped_Controller) {
        RightDriveSmart.setVelocity(drivetrainRightSideSpeed, percent);
        RightDriveSmart.spin(forward);
      }
    }
    // wait before repeating the process
    wait(20, msec);
  }
  return 0;
}

task rc_auto_loop_task_Controller(rc_auto_loop_function_Controller);

#pragma endregion VEXcode Generated Robot Configuration

// LED behavior:
//   blue   - calibrating, touch ignored
//   green  - ready, touch to start
//   orange - running, touch to stop IMMEDIATELY (no start lockout)
//   red    - finished: touch to start again
//            stopped with the TouchLED: touch to lower the lift and recalibrate
// The joystick drives the robot while it is ready (green) or stopped (red
// after a TouchLED stop), never during a run or while stopping.
//
// Joystick: the generated section above has its own joystick task (from the
// Controller's drive setting in Devices). main() switches it off at startup
// and reads the joystick itself, so nothing can drive the motors during a
// run. Leave the generated section as VEXcode writes it.
//
// Run policy: every step does its best and the run always carries on, as the
// original code did. A turn that doesn't settle, a drive that stops short or
// a lift that misses its position is counted on the time report, never a
// reason to stop. Only a TouchLED press stops a run.

const int LIFT_SCORE_POS = 730;        // degrees
const int LIFT_TIMEOUT_MS = 3000;
const double LIFT_POS_TOLERANCE = 20;  // degrees (tune on robot)
const double DRIVE_VELOCITY = 15;     // percent
const int DRIVE_DEFAULT_TIMEOUT_MS = 3000;
const double DRIVE_WHEEL_TRAVEL_MM = 200.0; // same as drivetrain configuration
// A drive that ends further than this from its distance is counted as a miss.
const double DRIVE_DISTANCE_TOLERANCE_MM = 10.0; // tune on robot
// Right after a non-blocking motor command, isDone() can still report the
// previous (finished) move, so wait this long before polling it.
const int MOTION_START_MS = 50;

// driveStraight() tuning. The structure (heading PD with a deadband, filtered
// derivative, slew-limited speed and steering) follows driveDistanceMM() in
// dd-vex-mix-match/state/DDStateAuto84Blue.iqcpp, plus a small integral so a
// steadily weaker motor doesn't leave a lasting heading error. The numbers
// were chosen in a simple simulation of this drivetrain (5-15% weaker motor,
// motor and sensor lag) and still need tuning on the robot: if it wobbles,
// lower KP; if it still curves, raise KP or KI.
//
// Steering is a FRACTION OF THE CURRENT SPEED: each wheel runs at
// speed x (1 + steer) or speed x (1 - steer). The motors hold the speed they
// are given, so a mismatch between the sides (wheel size, scrub, weight) is a
// fixed fraction of the speed, and steering in the same form stays right as
// the robot slows near the end. (A fixed % of motor power, tuned at full
// speed, steered twice as hard at the slow end and turned the robot right.)
// At 20% speed these equal 1.0% / 2.0% / 0.06% of motor power.
const double STRAIGHT_KP = 0.05;          // steering per degree off heading
const double STRAIGHT_KI = 0.10;          // steering per degree-second
const double STRAIGHT_KD = 0.003;         // steering per degree/second
const double STRAIGHT_DEADBAND_DEG = 0.5; // ignore heading errors below this
const double STRAIGHT_MAX_STEER = 0.30;   // most steering (wheels 0.7x to 1.3x)
const double STRAIGHT_STEER_SLEW = 0.06;  // most steering change per 10 ms
const double STRAIGHT_SPEED_SLEW = 2.5;   // most speed change per 10 ms (ramp)
const double STRAIGHT_SLOW_KP = 1.0;      // speed % per mm left (slows ~last 2 cm)
const double STRAIGHT_MIN_SPEED = 10;     // slowest speed while moving (%)
const double STRAIGHT_STOP_MM = 3;        // stop this close to the distance
// After a drive (not a push), turn back if it ended further off its starting
// heading than this. Compensates for the right side of the drive dragging.
const double STRAIGHT_SQUARE_DEG = 2.0;
// The square-up turn runs at a steady slow speed and cuts the motors
// SQUARE_LEAD_DEG before reaching the heading, because the robot keeps turning
// a little after they stop; it doesn't correct afterwards (no back-and-forth).
// Using the route turn controller instead slid 3 degrees past (ended left).
// Tune SQUARE_LEAD_DEG from the report's n (+ = right): if n ends negative
// (still too far left), make it bigger; if n ends positive, make it smaller.
const double SQUARE_SPEED = 12;           // turn speed, %
const double SQUARE_LEAD_DEG = 1.0;       // stop this many degrees early
const int SQUARE_TIMEOUT_MS = 1000;       // give up after this long
const int SQUARE_SETTLE_MS = 100;         // let it come to rest afterwards
// driveStraight() first waits until the robot has stopped turning: the heading
// changes less than STILL_DEG per 10 ms, 5 readings in a row (or STILL_MAX_MS
// passes). A turn ends while the robot is still sliding, and a drive that
// grabbed its heading mid-slide steered against the slide and ended turned.
const double STILL_DEG = 0.05;            // 5 degrees/second
const int STILL_MAX_MS = 500;
const int PRESS_LOCKOUT_MS = 500;    // applies to START / RECALIBRATE only
const double JOYSTICK_DEADBAND = 5;

// NOTE: These settings intentionally preserve your original turn controller.
const bool HEADING_REVERSED = false;
const double TURN_KP = 1.2;
const double TURN_MIN_SPEED = 14;
const double TURN_MAX_SPEED = 40;
const double TURN_TOLERANCE = 1.5;
// Very small turns use half the turn size as their tolerance (never less than
// this), so a 1-degree turn doesn't start out already "settled".
const double TURN_FINE_TOLERANCE = 0.5;
const double TURN_KICK_SPEED = 30;
const int TURN_KICK_CYCLES = 1;      // one 10-ms control-loop iteration
const double TURN_KICK_MIN_ERROR = 8;
const int TURN_TIMEOUT_MS = 2500;
const double TURN_MAX_JUMP = 10;
const int TURN_GLITCH_ACCEPT = 5;
const double TURN_RUNAWAY_LIMIT = 30;
const bool TURN_DEBUG = true;
// When true, rows 5-6 of the time report show the last driveStraight() call
// instead of the turn details (see showTimeReport).
const bool STRAIGHT_DEBUG = true;

enum RunState {
  STATE_CALIBRATING,
  STATE_READY,
  STATE_RUNNING,
  STATE_STOPPING,
  STATE_STOPPED
};

// These variables are owned by main(), except where explicitly noted.
RunState state = STATE_CALIBRATING;
timer sinceStateChange;
bool lastTouchPressed = false;
bool showHeading = false;
bool leftManualActive = false;
bool rightManualActive = false;
bool stopWasRequested = false;
double manualStopTime = 0;
int loops = 0;

// The worker writes the report fields. main() reads them ONLY after workerDone
// has been published under runMutex, so it never reads a partial report.
double splitTimes[3] = {0, 0, 0};
double runEndTime = 0;
int turnCount = 0;
int glitchCount = 0;
int bailCount = 0;
int timeoutCount = 0;
int driveMissCount = 0; // drives that ended short of their distance
int liftMissCount = 0;  // lift moves that ended away from their target
// The last driveStraight() call (STRAIGHT_DEBUG). Offsets are the heading
// minus the heading it held, + = turned right.
double sdHold = 0;                  // heading it held
double sdMinOff = 0, sdMaxOff = 0;  // lowest / highest offset while driving
double sdEndOff = 0;                // offset when it stopped
double sdEndSteer = 0;              // steering when it stopped (+ = right)
double sdEndSum = 0;                // integral (degree-seconds) when it stopped
double sdLeftMm = 0, sdRightMm = 0; // how far each wheel rolled
double dbgMin = 0, dbgMax = 0;
int dbgFlips = 0, dbgMs = 0;
double targetHeading = 0;

// All access to these handshake flags MUST be protected by runMutex.
// The same mutex also serializes cancellation with every worker motor START.
mutex runMutex;
bool runRequested = false;
bool cancelRequested = false;
bool workerDone = false;

void setState(RunState s) {
  state = s;
  sinceStateChange.clear();
}

bool isCanceled() {
  runMutex.lock();
  bool canceled = cancelRequested;
  runMutex.unlock();
  return canceled;
}

bool isWorkerDone() {
  runMutex.lock();
  bool done = workerDone;
  runMutex.unlock();
  return done;
}

// CALL ONLY WHILE HOLDING runMutex.
void stopAllMotorsLocked() {
  Drivetrain.stop(brake);
  // Brake avoids indefinite powered holding if the lift is against a hard stop.
  // Use hold instead if the physical lift needs active holding against gravity.
  Lift.stop(brake);
  Intake.stop(coast);
  Ratchet.stop(coast);
}

// Main uses this to request an immediate stop. A worker cannot submit a later
// motor command: every motor command START is serialized with this lock.
void cancelRun() {
  runMutex.lock();
  cancelRequested = true;
  stopAllMotorsLocked();
  runMutex.unlock();
}

// Worker side of that rule: locks runMutex and returns true, unless the run
// has been cancelled, in which case it leaves the mutex unlocked and returns
// false. Every worker motor command goes through this; unlock after issuing.
bool lockUnlessCanceled() {
  runMutex.lock();
  if (cancelRequested) {
    runMutex.unlock();
    return false;
  }
  return true;
}

bool waitCancelable(int milliseconds) {
  timer t;
  t.clear();
  while (t.time(msec) < milliseconds) {
    if (isCanceled()) return false;
    wait(10, msec);
  }
  return !isCanceled();
}

// Step helpers (liftTo, scoreBeanbag, turnLeft/turnRight, driveDistance,
// startIntake/stopIntake): each does its best and returns, so the route
// always carries on. Once the run is stopped with the TouchLED, each returns
// at once without moving anything.

// Moves the lift and waits for it. A lift that ends more than
// LIFT_POS_TOLERANCE from its target (jammed, or resting on something) is
// stopped and counted in liftMissCount.
void liftTo(double positionDeg) {
  if (!lockUnlessCanceled()) return;
  Lift.setTimeout(LIFT_TIMEOUT_MS, msec);
  Lift.spinToPosition(positionDeg, degrees, false);
  runMutex.unlock();

  timer t;
  t.clear();
  if (!waitCancelable(MOTION_START_MS)) return;
  while (!Lift.isDone() && t.time(msec) < LIFT_TIMEOUT_MS + 150) {
    if (isCanceled()) return;
    wait(10, msec);
  }
  if (isCanceled()) return;

  if (fabs(Lift.position(degrees) - positionDeg) > LIFT_POS_TOLERANCE) {
    liftMissCount++;
    if (!lockUnlessCanceled()) return;
    Lift.stop(brake);
    runMutex.unlock();
  }
}

// Raises the lift to score, waits, and lowers it again. The lift is always
// lowered, even if the raise missed.
void scoreBeanbag() {
  liftTo(LIFT_SCORE_POS);
  waitCancelable(500);
  liftTo(0);
}

// Called only when the robot is stopped, from main().
bool zeroHeading() {
  BrainInertial.setRotation(0, degrees);
  wait(100, msec);
  int tries = 0;
  while (tries < 40 && fabs(BrainInertial.rotation(degrees)) > 1.0) {
    wait(25, msec);
    tries++;
  }
  return !BrainInertial.isCalibrating() &&
         fabs(BrainInertial.rotation(degrees)) <= 1.0;
}

// One rotation reading, signed so that a right turn is positive.
double rawHeading() {
  return (HEADING_REVERSED ? -1.0 : 1.0) * BrainInertial.rotation(degrees);
}

// The middle of three readings 5 ms apart, so a single glitched reading can't
// become the reference that a turn is measured from.
double steadyHeading() {
  double a = rawHeading();
  wait(5, msec);
  double b = rawHeading();
  wait(5, msec);
  double c = rawHeading();
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

// Tolerance for a turn of 'deg' degrees: TURN_TOLERANCE normally, but half
// the turn size for very small turns (never below TURN_FINE_TOLERANCE).
double turnTolerance(double deg) {
  double tolerance = fabs(deg) / 2;
  if (tolerance > TURN_TOLERANCE) tolerance = TURN_TOLERANCE;
  if (tolerance < TURN_FINE_TOLERANCE) tolerance = TURN_FINE_TOLERANCE;
  return tolerance;
}

// Turns to targetHeading, slowing as it gets close. A turn that runs out of
// time is counted in timeoutCount; one that runs away (the error grows
// TURN_RUNAWAY_LIMIT past where it started) is stopped and counted in
// bailCount. Either way the route carries on from wherever the robot ended.
void turnToTarget(double tolerance) {
  if (isCanceled()) return;
  bool logThis = (turnCount == 0);
  turnCount++;
  timer t;
  t.clear();
  int settled = 0;
  int lastDir = 0;
  int badCount = 0;
  int cycles = 0;
  bool bailed = false;
  double lastGood = steadyHeading();
  double startError = fabs(targetHeading - lastGood);
  double error = targetHeading - lastGood;
  if (logThis) {
    dbgMin = dbgMax = lastGood;
    dbgFlips = 0;
  }

  while (t.time(msec) < TURN_TIMEOUT_MS && settled < 5) {
    double raw = rawHeading();
    double rot;
    if (fabs(raw - lastGood) > TURN_MAX_JUMP && badCount < TURN_GLITCH_ACCEPT) {
      badCount++;
      glitchCount++;
      rot = lastGood;
    } else {
      badCount = 0;
      rot = raw;
      lastGood = raw;
    }

    error = targetHeading - rot;
    if (logThis) {
      if (rot < dbgMin) dbgMin = rot;
      if (rot > dbgMax) dbgMax = rot;
    }
    if (fabs(error) > startError + TURN_RUNAWAY_LIMIT) {
      bailCount++;
      bailed = true;
      break;
    }

    if (!lockUnlessCanceled()) return;
    if (fabs(error) <= tolerance) {
      Drivetrain.stop(brake);
      settled++;
    } else {
      settled = 0;
      int dir = (error > 0) ? 1 : -1;
      if (logThis && lastDir != 0 && dir != lastDir) dbgFlips++;
      lastDir = dir;
      double speed = fabs(error) * TURN_KP;
      if (speed < TURN_MIN_SPEED) speed = TURN_MIN_SPEED;
      if (speed > TURN_MAX_SPEED) speed = TURN_MAX_SPEED;
      if (cycles < TURN_KICK_CYCLES &&
          fabs(error) > TURN_KICK_MIN_ERROR && speed < TURN_KICK_SPEED) {
        speed = TURN_KICK_SPEED;
      }
      Drivetrain.setTurnVelocity(speed, percent);
      Drivetrain.turn(dir > 0 ? right : left);
    }
    runMutex.unlock();
    cycles++;
    wait(10, msec);
  }

  if (logThis) dbgMs = (int)t.time(msec);
  if (!lockUnlessCanceled()) return;
  Drivetrain.stop(brake);
  runMutex.unlock();
  if (settled < 5 && !bailed) timeoutCount++;
}

// Makes the robot's current real heading the new reference, after it rams a
// post and slides.
void rebaseline() {
  targetHeading = steadyHeading();
}

void turnLeft(double deg) {
  targetHeading -= deg;
  turnToTarget(turnTolerance(deg));
}

void turnRight(double deg) {
  targetHeading += deg;
  turnToTarget(turnTolerance(deg));
}

double clampValue(double v, double lo, double hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

// Moves 'current' toward 'target' by at most maxStep.
double slewToward(double target, double current, double maxStep) {
  return current + clampValue(target - current, -maxStep, maxStep);
}

// How far (mm) a drive wheel has rolled since its motor read startDeg.
double wheelTravelMm(motor& m, double startDeg) {
  return fabs(m.position(degrees) - startDeg) * DRIVE_WHEEL_TRAVEL_MM / 360.0;
}

// Counts a drive in driveMissCount if either wheel ended further than
// DRIVE_DISTANCE_TOLERANCE_MM short of distMm (each wheel is checked, since
// the average could hide a stuck motor).
void countDriveMiss(double distMm, double startL, double startR) {
  double shortest = fmin(wheelTravelMm(LeftDriveSmart, startL),
                         wheelTravelMm(RightDriveSmart, startR));
  if (shortest < distMm - DRIVE_DISTANCE_TOLERANCE_MM) driveMissCount++;
}

// Drives a distance and waits for it, using the non-blocking driveFor() and
// polling isDone(); the drive gives up after timeoutMs. 'allowContact' is for
// timed pushes into a post: ending at the timeout is expected there, so the
// distance isn't checked. Otherwise a drive that ends short is counted (see
// countDriveMiss). A call with an impossible distance, speed or timeout is
// skipped and counted the same way.
void driveDistance(directionType dir, double distMm,
                   int timeoutMs = DRIVE_DEFAULT_TIMEOUT_MS,
                   double velocityPct = DRIVE_VELOCITY,
                   bool allowContact = false) {
  if (timeoutMs <= 0 || distMm <= 0 || velocityPct <= 0 || velocityPct > 100) {
    driveMissCount++;
    return;
  }

  if (!lockUnlessCanceled()) return;
  double startL = LeftDriveSmart.position(degrees);
  double startR = RightDriveSmart.position(degrees);
  Drivetrain.setDriveVelocity(velocityPct, percent);
  Drivetrain.setTimeout(timeoutMs, msec); // documented positive timeout
  Drivetrain.driveFor(dir, distMm, mm, false);
  runMutex.unlock();

  timer t;
  t.clear();
  if (!waitCancelable(MOTION_START_MS)) return;
  while (!Drivetrain.isDone() && t.time(msec) < timeoutMs + 150) {
    if (isCanceled()) return;
    wait(10, msec);
  }
  if (isCanceled()) return;

  // Past the time limit and still moving: don't leave the motors running.
  if (!Drivetrain.isDone()) {
    if (!lockUnlessCanceled()) return;
    Drivetrain.stop(brake);
    runMutex.unlock();
  }
  if (allowContact) return;
  countDriveMiss(distMm, startL, startR);
}

// Waits until the robot has stopped turning (see STILL_DEG), at most
// STILL_MAX_MS. Returns at once after a TouchLED stop.
void waitUntilStill() {
  timer t;
  t.clear();
  double last = rawHeading();
  int stillCount = 0;
  while (stillCount < 5 && t.time(msec) < STILL_MAX_MS) {
    if (isCanceled()) return;
    wait(10, msec);
    double now = rawHeading();
    if (fabs(now - last) < STILL_DEG) stillCount++;
    else stillCount = 0;
    last = now;
  }
}

// Turns the robot back toward 'heading' if it is more than
// STRAIGHT_SQUARE_DEG off it: a steady SQUARE_SPEED turn that stops
// SQUARE_LEAD_DEG early with the motors holding, then lets the robot settle.
// Doesn't touch the route's targetHeading.
void squareUpTo(double heading) {
  double offset = steadyHeading() - heading;  // + = right of the heading
  if (fabs(offset) <= STRAIGHT_SQUARE_DEG) return;
  double side = (offset > 0) ? 1.0 : -1.0;
  if (!lockUnlessCanceled()) return;
  Drivetrain.setTurnVelocity(SQUARE_SPEED, percent);
  Drivetrain.turn(offset > 0 ? left : right);
  runMutex.unlock();

  timer t;
  t.clear();
  while (t.time(msec) < SQUARE_TIMEOUT_MS) {
    double toGo = (rawHeading() - heading) * side;  // degrees still to turn
    if (toGo <= SQUARE_LEAD_DEG) break;
    if (isCanceled()) return;
    wait(10, msec);
  }
  if (!lockUnlessCanceled()) return;
  Drivetrain.stop(hold);
  runMutex.unlock();
  waitCancelable(SQUARE_SETTLE_MS);
}

// Drives a distance in a straight line, holding the heading the robot had
// when it started. A PID loop on the inertial sensor speeds up one wheel and
// slows the other to steer back onto that heading. The speed ramps up at the
// start and slows over the last few cm. Same arguments and miss counting as
// driveDistance(): it gives up after timeoutMs, and 'allowContact' is for
// timed pushes into a post (distance isn't checked). Except after a push,
// it then squares up: if the robot ended more than STRAIGHT_SQUARE_DEG off
// its starting heading (the right side of this robot drags), it turns back.
// After a push it doesn't, since turning against the post would twist the
// robot on it. Returns at once after a TouchLED stop.
void driveStraight(directionType dir, double distMm,
                   int timeoutMs = DRIVE_DEFAULT_TIMEOUT_MS,
                   double velocityPct = DRIVE_VELOCITY,
                   bool allowContact = false) {
  if (timeoutMs <= 0 || distMm <= 0 || velocityPct <= 0 || velocityPct > 100) {
    driveMissCount++;
    return;
  }
  if (isCanceled()) return;

  waitUntilStill();  // e.g. a turn just before may still be sliding
  if (isCanceled()) return;
  const double holdHeading = steadyHeading();
  const double startL = LeftDriveSmart.position(degrees);
  const double startR = RightDriveSmart.position(degrees);
  // Backing up, the same steering has to go to the other wheel.
  const double steerSign = (dir == forward) ? 1.0 : -1.0;
  const double minSpeed = fmin(STRAIGHT_MIN_SPEED, velocityPct);
  double speed = 0;
  double steer = 0;
  double lastError = 0;
  double errorRate = 0;  // filtered, degrees/second
  double errorSum = 0;   // degree-seconds, capped so KI alone can't exceed max
  const double maxErrorSum = STRAIGHT_MAX_STEER / STRAIGHT_KI;
  sdHold = holdHeading;
  sdMinOff = sdMaxOff = sdEndOff = sdEndSteer = sdEndSum = 0;
  sdLeftMm = sdRightMm = 0;
  timer t;
  t.clear();

  while (t.time(msec) < timeoutMs) {
    double travelled = (wheelTravelMm(LeftDriveSmart, startL) +
                        wheelTravelMm(RightDriveSmart, startR)) / 2;
    double remaining = distMm - travelled;
    if (remaining <= STRAIGHT_STOP_MM) break;

    // Speed: velocityPct, slowing over the last few cm, changed gradually.
    double targetSpeed =
        clampValue(remaining * STRAIGHT_SLOW_KP, minSpeed, velocityPct);
    speed = slewToward(targetSpeed, speed, STRAIGHT_SPEED_SLEW);

    // Steering: error > 0 means the robot has turned left of the heading.
    double offset = rawHeading() - holdHeading;  // + = turned right
    if (offset < sdMinOff) sdMinOff = offset;
    if (offset > sdMaxOff) sdMaxOff = offset;
    double error = -offset;
    if (fabs(error) < STRAIGHT_DEADBAND_DEG) error = 0;
    errorRate = 0.75 * errorRate + 0.25 * (error - lastError) / 0.010;
    lastError = error;
    errorSum = clampValue(errorSum + error * 0.010, -maxErrorSum, maxErrorSum);
    double wanted = (STRAIGHT_KP * error + STRAIGHT_KI * errorSum +
                     STRAIGHT_KD * errorRate) * steerSign;
    steer = slewToward(
        clampValue(wanted, -STRAIGHT_MAX_STEER, STRAIGHT_MAX_STEER), steer,
        STRAIGHT_STEER_SLEW);

    if (!lockUnlessCanceled()) return;
    LeftDriveSmart.spin(dir, speed * (1 + steer), percent);
    RightDriveSmart.spin(dir, speed * (1 - steer), percent);
    runMutex.unlock();
    wait(10, msec);
  }

  sdEndOff = rawHeading() - holdHeading;
  sdEndSteer = steer;
  sdEndSum = errorSum;
  if (!lockUnlessCanceled()) return;
  Drivetrain.stop(brake);
  runMutex.unlock();
  sdLeftMm = wheelTravelMm(LeftDriveSmart, startL);
  sdRightMm = wheelTravelMm(RightDriveSmart, startR);
  if (allowContact) return;
  countDriveMiss(distMm, startL, startR);

}

// Intakes are issued under the same cancellation/motor-command mutex.
void startIntake() {
  if (!lockUnlessCanceled()) return;
  Intake.spin(forward);
  runMutex.unlock();
}

void stopIntake() {
  if (!lockUnlessCanceled()) return;
  Intake.stop(coast);
  runMutex.unlock();
}

// The route: same distances, speeds, waits and commented-out third scoring
// steps as the original. Every step always carries on to the next. After a
// TouchLED stop the remaining steps return at once, so the split times are
// only recorded if the run is still going.
void autonomousSequence() {
  // BEANBAG 1
  turnLeft(15.35);
  driveDistance(forward, 95, 2000, DRIVE_VELOCITY, true);  // push into post
  scoreBeanbag();
  if (isCanceled()) return;
  splitTimes[0] = Brain.Timer.time(seconds);

  // BEANBAG 2
  driveDistance(reverse, 40);
  rebaseline();  // robot slid on the post
  turnRight(17);
  startIntake();
  driveDistance(forward, 50, 2000, DRIVE_VELOCITY, true);  // pick up beanbag
  driveDistance(reverse, 75);
  turnLeft(1);
  waitCancelable(1250);
  stopIntake();
  driveDistance(forward, 90, 2000, 15, true);  // push into post
  scoreBeanbag();
  if (isCanceled()) return;
  splitTimes[1] = Brain.Timer.time(seconds);

  // BEANBAG 3 - left intentionally unchanged / incomplete as requested.
  driveDistance(reverse, 50);
  rebaseline();  // robot slid on the post
  turnRight(30);
  startIntake();
  driveDistance(forward, 110, 4000, DRIVE_VELOCITY, true);  // pick up beanbag
  driveDistance(reverse, 80, 4000);
  turnLeft(30);
  wait(0.5,seconds);
  Intake.stop(coast);
  // driveDistance(forward, 85, 2500);
  // scoreBeanbag();
  if (isCanceled()) return;
  splitTimes[2] = Brain.Timer.time(seconds);
  runEndTime = splitTimes[2];
}


void test_autonomousSequence() {
  // BEANBAG 1
  turnLeft(15.35);
  // wait(2,msec);
  // // Open-floor test, so not a push (false): it squares up at the end.
  driveStraight(forward, 95, 2000, DRIVE_VELOCITY, false);
  // wait(2,msec);
  // scoreBeanbag();
  if (isCanceled()) return;
  splitTimes[0] = Brain.Timer.time(seconds);
}

// Created ONCE from main(). Never forcibly kill a task while it holds a mutex.
// Instead cancel cooperatively and stop the motors immediately in main().
int autonomousWorker() {
  while (true) {
    runMutex.lock();
    bool start = runRequested;
    if (start) runRequested = false;
    runMutex.unlock();

    if (!start) {
      wait(10, msec);
      continue;
    }

    // autonomousSequence();
    test_autonomousSequence();
    runMutex.lock();
    stopAllMotorsLocked();
    workerDone = true; // publish all completed worker-written report fields
    runMutex.unlock();
  }
  return 0;
}

void printSplit(int row, const char* label, double t) {
  Brain.Screen.setCursor(row, 1);
  if (t > 0) Brain.Screen.print("%s %.2f s", label, t);
  else Brain.Screen.print("%s --", label);
}

void showTimeReport(double total, bool manualStop) {
  Brain.Screen.setFont(mono15);
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.print("Total: %.2f s", total);
  printSplit(2, "BB1:", splitTimes[0]);
  printSplit(3, "BB2:", splitTimes[1]);
  printSplit(4, "BB3:", splitTimes[2]);
  if (STRAIGHT_DEBUG) {
    // Last driveStraight(), degrees, + = turned right of the held heading:
    //   row 5: lowest..highest while driving, e = when it stopped
    //   row 6: n = now (robot at rest, so n - e = what the stop itself did),
    //          s = steering at the stop (+ = right), i = integral (deg-s)
    //   row 7: after DONE / CANCELLED, left / right wheel travel in mm
    Brain.Screen.setCursor(5, 1);
    Brain.Screen.print("%.1f..%.1f e%+.1f", sdMinOff, sdMaxOff, sdEndOff);
    Brain.Screen.setCursor(6, 1);
    Brain.Screen.print("n%+.1f s%+.2f i%+.1f", rawHeading() - sdHold,
                       sdEndSteer, sdEndSum);
  } else if (TURN_DEBUG) {
    Brain.Screen.setCursor(5, 1);
    Brain.Screen.print("T1:%.0f/%.0f %d", dbgMin, dbgMax, dbgMs);
    // f = direction flips in turn 1, g = sensor glitches ignored,
    // b = runaway turns, t = turn timeouts, d = short drives, l = lift misses
    Brain.Screen.setCursor(6, 1);
    Brain.Screen.print("f%d g%d b%d t%d d%d l%d", dbgFlips, glitchCount,
                       bailCount, timeoutCount, driveMissCount, liftMissCount);
  }
  Brain.Screen.setCursor(7, 1);
  Brain.Screen.print(manualStop ? "CANCELLED" : "DONE");
  if (STRAIGHT_DEBUG) Brain.Screen.print(" %.0f/%.0f", sdLeftMm, sdRightMm);
}

void showReadyScreen() {
  Brain.Screen.setFont(mono20);
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.print("Batt: %d%%", (int)Brain.Battery.capacity(percent));
}

// Lets the drive wheels turn freely (coast), so the robot can be pushed by
// hand between runs. Runs and the TouchLED stop still brake, to stop quickly.
void releaseDrive() {
  Drivetrain.stop(coast);
}

void becomeReady() {
  releaseDrive();
  showReadyScreen();
  showHeading = true;
  leftManualActive = rightManualActive = false;
  TouchLED.setColor(green);
  setState(STATE_READY);
  // Ignore any touch held through the blocking calibration procedure.
  lastTouchPressed = TouchLED.pressing();
}

void showCalibrationFailure() {
  releaseDrive();
  showHeading = false;
  Brain.Screen.setFont(mono20);
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.print("Inertial error");
  Brain.Screen.setCursor(2, 1);
  Brain.Screen.print("Press to retry");
  TouchLED.setColor(red);
  setState(STATE_STOPPED);
  lastTouchPressed = TouchLED.pressing();
}

// This is called from main only when no autonomous run is in flight.
void recalibrate() {
  setState(STATE_CALIBRATING);
  leftManualActive = rightManualActive = false;
  Drivetrain.stop(brake);
  showHeading = false;
  TouchLED.setColor(blue);
  // A cancelled run leaves the lift braked wherever it stopped. Lower it now,
  // before the robot has to stay still for calibration. The lift's timeout
  // (LIFT_TIMEOUT_MS) stops this if the lift is jammed.
  if (Lift.position(degrees) > LIFT_POS_TOLERANCE) {
    Lift.spinToPosition(0, degrees, true);
  }
  wait(200, msec);
  BrainInertial.calibrate();
  while (BrainInertial.isCalibrating()) wait(25, msec);
  if (!zeroHeading()) {
    showCalibrationFailure();
    return;
  }
  becomeReady();
}

// The joystick drives ONLY from main, in STATE_READY or STATE_STOPPED. The
// generated joystick task is switched off at startup, so nothing can drive
// the motors during a run.
void manualMotor(motor& m, double speed, bool& previouslyActive) {
  if (fabs(speed) < JOYSTICK_DEADBAND) {
    if (previouslyActive) m.stop(coast);  // free to push by hand afterwards
    previouslyActive = false;
  } else {
    m.spin(speed >= 0 ? forward : reverse, fabs(speed), percent);
    previouslyActive = true;
  }
}

void updateManualDrive() {
  double l = Controller.AxisA.position() + Controller.AxisC.position();
  double r = Controller.AxisA.position() - Controller.AxisC.position();
  double maximum = fmax(fabs(l), fabs(r));
  if (maximum > 100.0) {
    l *= 100.0 / maximum;
    r *= 100.0 / maximum;
  }
  manualMotor(LeftDriveSmart, l, leftManualActive);
  manualMotor(RightDriveSmart, r, rightManualActive);
}

void startRun() {
  // main is the only thread that can operate the joystick; it stops here.
  Drivetrain.stop(brake);
  leftManualActive = rightManualActive = false;
  showHeading = false;
  TouchLED.setColor(orange);

  // This occurs BEFORE the worker starts, so resets do not race its writes.
  splitTimes[0] = splitTimes[1] = splitTimes[2] = 0;
  turnCount = glitchCount = bailCount = timeoutCount = 0;
  driveMissCount = liftMissCount = 0;
  sdHold = sdMinOff = sdMaxOff = sdEndOff = sdEndSteer = sdEndSum = 0;
  sdLeftMm = sdRightMm = 0;
  dbgMin = dbgMax = 0;
  dbgFlips = dbgMs = 0;
  runEndTime = 0;
  stopWasRequested = false;
  manualStopTime = 0;

  // Start even if zeroing didn't fully take: turns are measured from wherever
  // the sensor really is, so the run doesn't depend on it reading exactly 0.
  zeroHeading();
  targetHeading = steadyHeading();
  Brain.Timer.clear();
  setState(STATE_RUNNING);
  lastTouchPressed = TouchLED.pressing();

  runMutex.lock();
  cancelRequested = false;
  workerDone = false;
  runRequested = true;
  runMutex.unlock();
}

void requestStop() {
  if (state != STATE_RUNNING) return;
  manualStopTime = Brain.Timer.time(seconds);
  stopWasRequested = true;
  setState(STATE_STOPPING);
  cancelRun(); // stops motors now, even if worker is inside a drive/lift command
}

void finishRun() {
  // Must only be called after isWorkerDone(); all worker data is now stable.
  showHeading = false;
  double total = stopWasRequested ? manualStopTime : runEndTime;
  showTimeReport(total, stopWasRequested);
  TouchLED.setColor(red);
  leftManualActive = rightManualActive = false;
  // The worker braked the drive when the run ended; give it a moment to come
  // to a full stop (it may have been moving fast on a TouchLED stop), then
  // let the wheels turn freely.
  wait(250, msec);
  releaseDrive();
  // A finished run can be restarted straight away (after the lockout). A run
  // stopped with the TouchLED must be recalibrated first.
  setState(stopWasRequested ? STATE_STOPPED : STATE_READY);
}

void configureRobot() {
  LeftDriveSmart.setMaxTorque(100, percent);
  RightDriveSmart.setMaxTorque(100, percent);
  Drivetrain.setStopping(brake);
  Lift.setStopping(brake);
  Intake.setStopping(coast);
  Ratchet.setStopping(coast);
  Drivetrain.setDriveVelocity(DRIVE_VELOCITY, percent);
  Drivetrain.setTurnVelocity(50, percent);
  Ratchet.setVelocity(100, percent);
  Ratchet.setMaxTorque(100, percent);
  Lift.setVelocity(100, percent);
  Lift.setMaxTorque(100, percent);
  Lift.setPosition(0, degrees); // assumes the physical lift starts at zero
  Lift.setTimeout(LIFT_TIMEOUT_MS, msec);
  Intake.setVelocity(100, percent);
  Intake.setMaxTorque(100, percent);
}

int main() {
  // Switch off the generated joystick task first: main() reads the joystick
  // itself, and only while no run is in flight.
  RemoteControlCodeEnabled = false;
  vexcodeInit();
  configureRobot();
  // Create the worker after hardware configuration (not during globals init).
  task worker(autonomousWorker);
  recalibrate();

  while (true) {
    if ((state == STATE_RUNNING || state == STATE_STOPPING) &&
        isWorkerDone()) {
      finishRun();
    }

    // Poll instead of a concurrent TouchLED callback: there is no shared
    // pressPending flag and no read/clear race. Detect one event per press.
    bool pressedNow = TouchLED.pressing();
    bool newPress = pressedNow && !lastTouchPressed;
    lastTouchPressed = pressedNow;
    if (newPress) {
      if (state == STATE_RUNNING) {
        requestStop(); // No lockout: emergency stop always takes priority.
      } else if (sinceStateChange.time(msec) >= PRESS_LOCKOUT_MS) {
        if (state == STATE_READY) startRun();
        else if (state == STATE_STOPPED) recalibrate();
      }
    }

    // STOPPED is after the worker has finished, so the driver can bring the
    // robot back after a TouchLED stop (or a sensor error) before recalibrating.
    if (state == STATE_READY || state == STATE_STOPPED) updateManualDrive();

    if (showHeading && (loops % 5 == 0)) {
      Brain.Screen.setCursor(2, 1);
      Brain.Screen.print("Rot: %.1f   ", BrainInertial.rotation(degrees));
    }
    loops++;
    wait(20, msec);
  }
}
