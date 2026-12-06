# sling_auto Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** A `sling_auto/sling_auto.iqcpp` autonomous skeleton for the sling robot: empty `route()`, ported drive/turn PID, bumper-started runs, tuning tests.

**Architecture:** One VEXcode IQ C++ project. Code is written as plain C++ in the scratchpad, syntax-checked against a stub `vex.h`, then injected into the `textContent` of a copy of `sling_drive/sling_drive.iqcpp` with `jq -c`. Structure is ported from `lift_auto/lift_auto_comp.iqcpp` (worker task + main loop + `runMutex` cancel).

**Tech Stack:** VEXcode IQ C++ (2nd gen brain, sdk 20230818), jq, clang++ `-fsyntax-only` with a stub header.

**Spec:** `docs/superpowers/specs/2026-12-06-sling-auto-design.md`

## Global Constraints

- Generated config section copied byte-for-byte from `sling_drive.iqcpp`; bumper and TouchLED declared below `#pragma endregion`: `bumper StartBumper = bumper(PORT2);`, `touchled StatusLED = touchled(PORT3);`.
- Only `textContent` and `slot` (= 1, i.e. slot 2) differ from `sling_drive.iqcpp`'s JSON; written with `jq -c`.
- Start delay after a press: 1000 ms (`ARM_DELAY_MS`). Press lockout 500 ms except stop.
- Lift up = -680 degrees, down = 0. Wheel travel 200 mm per motor turn (`DRIVE_WHEEL_TRAVEL_MM`).
- No joystick driving in the auto program (user decision, after the plan was written).
- Stop: drive brake, lift brake, intake coast, slingshot brake.

## Review Focus

- Press held across states (held bumper at power-on, held through arming): must not start or stop twice; edge-detect only.
- Press during arming: cancels, robot never moves.
- TouchLED not plugged in: no crash, no hang; colour calls harmless, `pressing()` false.
- Slingshot that never stalls or never starts (velocity read < 10 rpm before it spins up): bounded by a timeout, cancelable.
- Stop press mid-turn/mid-drive: every motor command goes through `lockUnlessCanceled()`, so nothing restarts after the stop.

---

### Task 1: Motion layer and route helpers

**Files:**
- Create: `/private/tmp/claude-502/s/589179519401/scratchpad/sling_auto.cpp` (working copy), `/private/tmp/claude-502/s/589179519401/scratchpad/stub/vex.h`

**Interfaces:**
- Produces: `driveStraight(directionType dir, double distMm, int timeoutMs = 3000, double velocityPct = DRIVE_VELOCITY, bool allowContact = false)`, `turnLeft(double deg)`, `turnRight(double deg)`, `rebaseline()`, `liftUp()`, `liftDown()`, `startIntake()`, `reverseIntake()`, `stopIntake()`, `slingshotDown()`, `slingshotUp()`, `pause(int ms)`, `markSplit()`, `driveStop(brakeType)`, `driveTurn(int dir, double speedPct)`, `stopAllMotorsLocked()`.

- [ ] Step 1: Write the stub `vex.h` declaring only the API the lift code and sling code use (motor, motor_group, inertial, bumper, touchled, controller, brain, timer, mutex, task, enums, `wait`).
- [ ] Step 2: Port `lift_auto_comp` helpers; replace every `Drivetrain.*` with `driveStop`/`driveTurn` on `Left_Drivetrain`/`Right_Drivetrain`. Slingshot helpers: spin, wait 1 s (R-Up: reverse 1 s first), then wait until `velocity(rpm) < 10` with `SLING_TIMEOUT_MS` = 3000, all cancelable.
- [ ] Step 3: `clang++ -std=c++11 -fsyntax-only -I stub sling_auto.cpp` → no errors.

### Task 2: Run control, screens, modes

**Interfaces:**
- Consumes: Task 1 helpers. Produces: `route()`, `testDrive()` (driveStraight forward 500), `testTurn()` (turnRight 90), `RUN_MODE`.

- [ ] Step 1: States CALIBRATING / READY / ARMING / RUNNING / STOPPING / STOPPED per spec table; `anyPress()` = bumper or TouchLED, edge-detected in main; arming cancel; LED colours via `StatusLED` (blue/green/yellow/orange/red).
- [ ] Step 2: Ready screen (battery, mode, Rot, L/R mm, refreshed every 100 ms); `Brain.buttonCheck` zeroes heading and wheel counters. Report screen: total, 4 splits, counts (t/b/d/l), last drive debug.
- [ ] Step 3: Syntax check as Task 1 Step 3; then build `sling_auto/sling_auto.iqcpp` with jq (`.textContent = $code | .slot = 1`) and verify `jq -r .textContent` round-trips to the working copy (`diff` empty).

### Task 3: README, review, commit

- [ ] Step 1: README: add `sling_auto/sling_auto.iqcpp` (slot 2) and `sling_drive/*` (slot 1) rows; short "Running sling_auto" section.
- [ ] Step 2: Fable review of the code against the spec and Review Focus; fix confirmed findings; re-run Task 2 Step 3.
- [ ] Step 3: Commit `sling_auto/`, `sling_drive/`, README, docs.
