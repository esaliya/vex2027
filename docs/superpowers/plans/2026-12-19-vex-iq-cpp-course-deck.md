# Plan: "VEX IQ C++ — From Zero to Autonomous" (deck 2)

## Why a second deck

User feedback on deck 1 (`teaching/vex_iq_cpp_intro.html`, kept as is):
- needs a **table of contents**;
- needs **real VEX IQ images** of the parts (and the real VEXcode screens);
- it is **too low-level / too basic** for these students — give **more detail**
  and go further.

Same audience (7th graders, no programming yet, VEX IQ 2nd gen, VEXcode IQ C++),
but treat them as capable: explain *how things work*, use correct vocabulary
(compile, statement, function, parameter, boolean, encoder…), and reach real
robot programming (sensors, functions, driver control, autonomous).

## Deliverable

- `teaching/vex_iq_cpp_course.html` + images in `teaching/img/` (real images
  from the VEX Knowledge Base, resized; sources listed in
  `teaching/img/SOURCES.md`). Copy the whole `teaching/` folder to use offline.
- Same slide engine as deck 1 (keyboard/clicker, notes on N, fullscreen,
  hash links, step reveals, pretend-robot widgets with line highlighting),
  plus:
  - **Table of contents** slide: clickable module cards → jump to the module.
    Every slide shows a small module label; `T` key / HUD button returns to TOC.
  - Module divider slides with "you will learn" bullets.
- Text density: more than deck 1 (students read along), but code blocks stay
  ≤ 14 lines and font ≥ 19 px.

## Modules (TOC) and slides (~60)

0. **Start** — title; TOC; how the course works (levels, pairs, safety).
1. **How robots run code** — what a program is; what C++ is and where it is
   used; the path *edit → build (compile) → download → run*; what the brain
   does when it runs a program (top to bottom, very fast).
2. **Meet the hardware** (real images) — Brain (ports 1–6 / 7–12, buttons,
   status light, screen, built-in inertial sensor), Battery (charging, lights),
   Smart Motor (encoder inside, ~120 rpm, why ports matter), Touch LED, Bumper,
   Distance sensor, Optical sensor, Controller (button/axis names image),
   BaseBot.
3. **Setup** (real screenshots) — battery in, USB-C, power on; VEXcode IQ;
   File → New Text Project → C++; Devices → 2nd gen; brain icon colours;
   slot, Download, Run; running from the brain's menu.
4. **Anatomy of a C++ program** — the template line by line (`#include`,
   `using namespace vex;`, `int main()`, `vexcodeInit();`), statements and
   `;`, blocks `{ }`, comments, case sensitivity, objects and the dot,
   functions with parameters, autocomplete. First program + compile errors.
5. **Brain screen** — `print`, `newLine`, `setCursor(row, col)`,
   `clearScreen`, 5 rows × 16 columns, format codes `%d` and `%.1f`.
6. **Motors I** — add a motor in Devices (screenshots); `spin`/`wait`/`stop`;
   `spinFor` with `degrees`/`turns`; velocity `percent`; **waiting vs
   non-waiting** commands (`spinFor(..., false)`); motor dashboard on the brain.
7. **Motors II: the encoder** — `position(degrees)`, `setPosition(0, degrees)`,
   `spinToPosition`, stopping modes `coast`/`brake`/`hold` (`setStopping`),
   playground widget.
8. **Variables & types** — `int`, `double`, `bool`; `=` vs `==`; arithmetic;
   `+=`; printing variables; speed staircase.
9. **Loops** — `repeat(n)` (VEXcode macro), `for` (standard C++),
   `while (condition)`, forever loops with `wait(20, msec)`.
10. **Decisions & sensors** — comparisons, `if / else if / else`, `&&` `||` `!`;
    Touch LED, Bumper, Distance sensor `objectDistance(mm)`; Optical sensor
    colour; `waitUntil(...)`.
11. **Functions** — write your own `void` function, parameters, return value;
    why (reuse, names, fewer bugs).
12. **Driver control** — pair controller; buttons; joysticks
    (`Controller.AxisA.position()` −100…100); tank drive.
13. **Autonomous with a Drivetrain** — Drivetrain device; `driveFor`,
    `turnFor`, `setDriveVelocity`; the inertial sensor and `heading`;
    drive-until-close with the Distance sensor; a full routine.
14. **Debugging like an engineer** — compile vs logic errors; print values;
    the brain's device dashboards; change one thing at a time.
15. **Projects + cheat sheet + what's next** (VIQRC competition).

## Accuracy

All new APIs (Motor position/stopping, Distance, Optical, Drivetrain, inertial,
controller axes, format codes) must be checked against api.vex.com/iq2 before
they go on a slide. Any uncertain item → teacher note "verify in VEXcode".

## Review

Fable reviews this plan, then the built deck (accuracy, depth for 7th graders,
engine bugs). Headless Chrome test: no JS errors, no overflow, every widget runs.

## Revisions after Fable's plan review (applied in the built deck)

Final structure: 94 slides, 16 modules, 8 sessions (TOC colours group them).

1 How robots run code · 2 Meet the hardware (+ standard port map) ·
3 Set up VEXcode IQ · 4 Anatomy · 5 Brain screen · 6 Motors I ·
7 Variables & math · 8 Motors II: encoder · 9 Loops · 10 Decisions & buttons ·
11 Drivetrain · 12 Distance & color sensors · 13 Functions · 14 Driver control ·
15 Autonomous routines · 16 Debugging, projects, cheat sheets.

- Variables moved **before** the encoder (reading it needs `double` + `%.1f`);
  the Drivetrain moved earlier (session 5) so students drive sooner.
- **Port map**: Motor1/left drive 1, TouchLED2 2, Bumper3 3, Distance4 4,
  Optical5 5, right drive 6, ArmMotor 10. Test-rig project for modules 5–10,
  separate BaseBot project from module 11.
- `%d` only for whole numbers; sensor/encoder values are `double` → `%.1f`.
  Ghost-digit slide teaches `clearLine` + `setCursor`.
- Distance sensor = 2nd gen (`objectDistance(mm)`, `isObjectDetected()`),
  with a teacher note about 1st-gen kits.
- Drivetrain is configured with the **Brain Inertial** gyro (smartdrive) so
  `turnToHeading` exists and calibration happens at start (keep still ~2 s).
- Controller added in Devices with drive/buttons **unassigned** (or
  `RemoteControlCodeEnabled = false;`); tank/arcade code drives
  `LeftDriveSmart` / `RightDriveSmart` with `spin(forward, v, percent)`.
- Non-waiting `spinFor(..., false)`, `setTimeout`, `spinToPosition` vs
  `spinFor`, `setStopping(coast|brake|hold)` with a "push the wheel" demo.
- Optical sensor slide marked optional; teacher note to fall back to `hue()`.
- Every "your turn" has an answer in the speaker notes.
