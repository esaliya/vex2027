# sling_auto design (short)

## Intent

The sling robot is new, so nothing from the lift robot's routes carries over.
We want an autonomous program skeleton the user fills in themselves: a
`route()` function where they write the steps (drive, turn, intake, lift,
slingshot), with proven driving code underneath and tools to measure the
real robot while working the route out.

## Goals

- `sling_auto/sling_auto.iqcpp`: devices from `sling_drive/sling_drive.iqcpp`,
  structure from `lift_auto/lift_auto_comp.iqcpp` (approach A, chosen by the
  user): route in a worker task, `main` watches buttons, cooperative cancel
  under `runMutex`, per-run time report, recalibration after a stopped run.
- Start with the bumper switch on port 2. After the press, wait 1 s (so the
  presser's hand is clear) before moving.
- Keep a TouchLED on port 3 as an option: if plugged in, it also starts and
  stops runs and shows the state colours; if not, nothing breaks.
- Reuse `driveStraight` (heading PID), `turnLeft/turnRight` (turn controller),
  `waitUntilStill`, `rebaseline` from `lift_auto_comp` (`squareUpTo` is not
  ported: nothing in `lift_auto_comp` calls it).
- Tools to work the route out: two tuning tests (drive 500 mm, turn right
  90 degrees) and a ready screen that shows the heading and how far each wheel
  has rolled while the robot is pushed by hand (wheels coast).
- No joystick driving in the auto program (user decision).

## Non-goals

- No route steps. `route()` is empty apart from a commented example.
- No tuned numbers. PID gains and speeds start from the lift robot's values.
- No change to `sling_drive`.

## Constraints

- No Drivetrain device on this robot: separate `Left_Drivetrain` (port 12) and
  `Right_Drivetrain` (port 7, reversed) motors. Every `Drivetrain.*` call in
  the lift code becomes calls on the two motors (turn = left forward, right
  reverse).
- The generated configuration section must stay as VEXcode writes it, so the
  bumper and TouchLED are declared in our code below it, not in Devices.
- The `.iqcpp` is the source of truth; only `textContent` (and `slot`) change.

## Approaches

- **A. Adapt `lift_auto_comp` (chosen).** Worker task + main loop, immediate
  stop on a press, report, quick re-runs. About 900 lines, mostly known code.
- B. Single loop in `main`, stop only with the Brain's X (ends the program).
  Simpler, but no report and no quick re-runs, which matter most while tuning.

## Design

Run control (bumper or TouchLED press; LED colours only when a TouchLED is
plugged in; the screen always shows the state):

| State | LED | Press |
| --- | --- | --- |
| Calibrating (~2 s, keep still) | blue | ignored |
| Ready | green | arms the run |
| Arming (1 s countdown) | yellow | cancels back to Ready |
| Running | orange | stops at once (motors stop) |
| Done | red | arms the next run |
| Stopped by press | red | recalibrates |

- Presses within 0.5 s of a state change are ignored except when stopping a
  run or cancelling the countdown.
- What a run does is picked by `RUN_MODE` at the top: `MODE_ROUTE`,
  `MODE_TEST_DRIVE`, `MODE_TEST_TURN`. The ready screen shows the mode.
- Ready screen: battery, mode, heading, left/right wheel mm since the last
  reset. The Brain's check button zeroes the wheel counters and heading.
- Route helpers: `driveStraight`, `turnLeft`, `turnRight`, `rebaseline`,
  `liftUp` / `liftDown` (lift to -680 / 0 degrees, as L-Up / L-Down),
  `startIntake` / `reverseIntake` / `stopIntake`, `slingshotDown()` (R-Down:
  forward until it stalls) and `slingshotUp()` (R-Up: reverse 1 s, then
  forward until it stalls), `pause(ms)`, `markSplit()` (up to 4 split times
  on the report).
- Stop on cancel/finish: drive brake, lift brake, intake coast, slingshot
  brake (sling_drive brakes it).

## Calls made by Claude (check these)

- Wheel travel starts at 200 mm per motor turn (lift robot value); the
  drive test measures the real one.
- Slingshot helpers are named after the driver buttons because what R-Down
  and R-Up physically do (cock / fire) isn't recorded anywhere.
- A bumper press during a run stops it, like the TouchLED does on the lift
  robot. If the bumper can get hit during a run, that would stop it too.
- Program slot 2 (sling_drive is in slot 1).
- README gets the two sling rows and a short sling_auto run section.
- After building, a review by Fable (requested by the user).
- Drive sides (after Fable's review): sling_drive steers with
  right = A + 0.8 C, so the motor named `Right_Drivetrain` (port 7) must be on
  the robot's left for the drivers' stick to turn right. The code uses
  `DriveLeft` / `DriveRight` aliases with `DRIVE_SIDES_SWAPPED = true`, and the
  first tuning step checks it by pushing the robot by hand.
- The run no longer zeroes the heading at the start (it blocked main for
  ~100 ms, long enough to miss a cancel tap); turns are relative anyway.
