# Plan: "Make It Move!" — Intro to VEX IQ C++ slides for 7th graders

## Audience and goal

- 7th graders (age 12–13) who have **never programmed**.
- Robot: VEX IQ **2nd generation** brain, programmed in **VEXcode IQ** (C++).
- Goal of the session: every student goes from "plug in the brain" to writing a
  small program that spins a motor, reacts to a button, and repeats actions.
- Something physical must happen early: **a motor spins by slide ~12**.

## Deliverable

One self-contained HTML file: `teaching/vex_iq_cpp_intro.html`.

- No internet or build step needed (inline CSS/JS, no CDN). Works when opened
  from a USB stick on a classroom projector.
- Slide behaviour: one slide on screen at a time, 16:9, scales to the window.
  Arrow keys / Space / PageUp/PageDown / click buttons to move; `Home`/`End`;
  progress bar; slide number; URL hash (`#12`) so the teacher can jump back.
  `N` toggles speaker notes for the teacher; `F` toggles fullscreen.
- Big fonts (projector-readable from the back of a room), high contrast, fun
  but not babyish colour palette.
- Code blocks are syntax-highlighted by hand (spans), large, and short
  (≤ 12 lines). New lines in a step are highlighted so students see what
  changed.
- **"Pretend robot" widgets** on example slides: a fake brain screen and an
  animated motor wheel (with a coloured flag so rotation is easy to see).
  Clicking "▶ Run" plays what the code would do (text appears, wheel spins
  for the right time / right number of turns, direction, speed). This makes
  the slides exciting even before students touch the robot, and shows cause
  → effect between code and motion.

## Teaching approach

- Each new idea: **one concept → one tiny example → "your turn" challenge**.
- Plain-language analogies: program = recipe; brain = robot's brain; port =
  plug; semicolon = period at end of a sentence; `{ }` = a box holding steps;
  loop = "do it again"; variable = labelled box holding a number; `if` = a
  fork in the road.
- Repeat a consistent build: **one motor in port 1 named `Motor1` with a
  paper/tape flag on it** so rotation is visible, a **Touch LED** on port 2,
  and later the **Controller**. Drive-train slides use two motors.
- Mistakes are normal: a "Bug Hunt" slide with the 3 most common errors.

## Slide outline (complexity goes up)

### Part 0 — Hook (slides 1–3)
1. Title: "Make It Move! Programming VEX IQ robots with C++" (animated gear).
2. What is a program? Robots follow instructions *exactly* — "robot, make a
   sandwich" game (teacher does it literally).
3. Today's mission: by the end you'll make a motor spin, a light change colour,
   and a robot that listens to you. Show the roadmap (levels 1–6 like a game).

### Part 1 — Meet the hardware (slides 4–6)
4. Meet the Brain: screen, buttons (check ✓, left, right, power), 12 smart
   ports, battery, USB-C port, radio.
5. Smart devices: motor, Touch LED, bumper, distance sensor, controller.
   Each plugs into a numbered port — **the number matters**.
6. Build check: Motor in port 1 with a flag, Touch LED in port 2, battery
   charged.

### Part 2 — Connect the brain to the computer (slides 7–9)
7. Step-by-step: charge battery → plug battery in → USB-C cable brain ↔
   computer → turn brain on (✓ button).
8. Open VEXcode IQ → File → New Text Project → **C++** → choose **IQ (2nd
   generation)**. Brain icon in the toolbar turns **green** when connected.
   If asked to update firmware, say yes and wait.
9. Tour of VEXcode: code editor, Devices button, Slot number, Download, Run,
   Stop. (Labelled mock screenshot drawn with HTML/CSS.)

### Part 3 — Level 1: Hello, Robot! (slides 10–13)
10. Your first program: `Brain.Screen.print("Hello, Robot!");` inside
    `int main() { ... }`. Pretend-robot widget shows text on the fake screen.
11. Reading code like a sentence: `Brain` (who) `.Screen` (which part)
    `.print` (what to do) `("...")` (details) `;` (end of sentence).
12. Download & Run: click Download, then Run (or pick program on brain + ✓).
13. Your turn: print your name; use `Brain.Screen.newLine();` for a second line.
    Bug Hunt mini-box: missing `;`, missing `"`, `brain` vs `Brain`.

### Part 4 — Level 2: Make it MOVE (slides 14–19)
14. Add a device: Devices → Add a device → Motor → Port 1 → Done. VEXcode
    writes `motor Motor1 = motor(PORT1, false);` for you (don't edit it).
15. **Spin!** `Motor1.spin(forward); wait(3, seconds); Motor1.stop();`
    Widget: wheel spins 3 s then stops. (Big moment.)
16. Why `wait`? Without it the program ends instantly / motor keeps spinning.
    Code runs top to bottom, one line at a time, super fast.
17. Direction & speed: `reverse`, `Motor1.setVelocity(25, percent);`
    Widget with slow vs fast.
18. Exact moves: `Motor1.spinFor(forward, 1, turns);` and `90, degrees`.
    Widget: flag ends exactly where it started after 1 turn; quarter turn.
19. Your turn — Motor Dance: forward 1 turn, back 2 turns, fast quarter
    turn, print "Ta-da!".

### Part 5 — Level 3: Loops — do it again (slides 20–22)
20. `repeat(4) { ... }` (VEXcode IQ helper) — tick-tock motor 4 times.
21. `while (true) { ... }` — forever loop (Stop button to end).
22. Your turn: a "windshield wiper" that wipes 5 times and counts on screen.

### Part 6 — Level 4: Variables — boxes that remember (slides 23–25)
23. `int speed = 20;` → `Motor1.setVelocity(speed, percent);`
24. Speed staircase: in a `repeat(5)` loop, `speed = speed + 20;` and print
    the speed. Widget: wheel speeds up step by step, screen shows numbers.
25. Your turn: make it slow down instead.

### Part 7 — Level 5: Decisions with sensors (slides 26–29)
26. Add Touch LED on port 2. `TouchLED2.setColor(green);`
27. `if (TouchLED2.pressing()) { ... } else { ... }` inside `while (true)`:
    press → motor spins and LED is red, release → stop and LED is green.
    Widget: clickable fake Touch LED.
28. Why the loop around the `if`? The robot has to keep checking.
29. Your turn: Stoplight — press once for yellow, motor slow… (choose-your-
    challenge list incl. bumper variant).

### Part 8 — Level 6: You're the driver (slides 30–32)
30. Controller: pair/link to brain; `Controller.ButtonLUp.pressing()` to spin
    forward, `ButtonLDown` reverse, else stop.
31. Two motors = a drive: left and right motors, forward / turn in place.
32. Final challenge: build a mini robot that drives forward, spins around,
    and comes back — or a "spinning fan" with speed buttons.

### Wrap-up (slides 33–35)
33. Bug Hunt big slide: common errors and how to read the red squiggles.
34. Cheat sheet: every command used today on one slide (printable).
35. You're a programmer now! What's next (distance sensor, autonomous
    routines, competitions).

## Accuracy requirements (VEXcode IQ 2nd gen C++)

Verify before shipping (reviewer to check):
- Project template has `int main() { vexcodeInit(); ... }` (current
  template) — the example code should show only the part students type.
- `Brain.Screen.print`, `Brain.Screen.newLine`, `Brain.Screen.clearScreen`,
  `Brain.Screen.setCursor(row, col)`.
- `Motor1.spin(forward)`, `stop()`, `spinFor(forward, 1, turns)`,
  `spinFor(forward, 90, degrees)`, `setVelocity(50, percent)`,
  `wait(3, seconds)`.
- `repeat(n)` macro exists in VEXcode IQ C++ projects (it does — it's in the
  generated config of this repo's projects).
- Touch LED: type `touchled`, default name `TouchLED2`? (VEXcode names by
  type+port, e.g. `TouchLED2`), `setColor(red)`, `pressing()`.
- Controller: `Controller.ButtonLUp.pressing()`, `ButtonLDown`, `AxisA`.
- Device default names, e.g. a motor on port 1 = `Motor1`.

## Review process

1. Fable reviews this plan (pedagogy, pacing, accuracy, missing pieces).
2. Revise plan, build HTML.
3. Fable reviews the built HTML (accuracy, kid-friendliness, bugs in the
   slide engine/widgets).
4. Fix, verify in a headless browser (no JS errors, every slide renders,
   navigation works).

## Revisions after Fable's plan review (applied)

- **Order changed** to Loops → Decisions (Touch LED) → Controller + driving →
  Variables (most abstract, now the capstone). Level map updated.
- **Three sessions**, with "Welcome back — predict!" recap slides at each
  break: S1 = setup → Motor Dance, S2 = loops + decisions, S3 = controller,
  driving, variables, final challenge.
- **API fixes**: numbers are printed with a format string
  (`Brain.Screen.print("Speed: %d", speed);`, "%d is a blank the number drops
  into"); every polling `while (true)` loop has `wait(20, msec);`; the
  Controller must be added in Devices; `else if` explained.
- **Brain screen is 16 characters × 5 rows**; the pretend screen truncates
  the same way and every example fits.
- **Setup fixes**: File → New Text Project → C++; the 1st/2nd gen choice is in
  Devices. Brain icon: white = not connected, orange = firmware update
  needed, green = ready. Firmware updates, charging and controller pairing
  moved to a teacher-prep checklist (speaker notes, slide 1).
- **Pairing**: brain Settings → Link; on the controller hold L▲ + L▼ and press
  Power twice.
- **Template**: the Hello slide shows the real `main` with the
  `// Initializing Robot Configuration. DO NOT REMOVE!` / `vexcodeInit();`
  lines, plus a warning not to delete the generated config region.
- **Save → slot → Download → Run** order; X on the brain stops a program.
- Removed the "press once to toggle" challenge (needs edge detection);
  the press counter moved to Variables as a super-bonus with `waitUntil`.
- Driving uses `spin` on both motors (non-blocking), so the two start together;
  reverse one motor in Devices.
- Added: safety + pair roles slide, "not green?" checklist, a "nothing
  changed?" bug guide (old program still on the brain after a compile error),
  a motor playground with sliders that rewrite the code, ↑/↓ keys driving the
  controller widget, and running-line highlighting in every widget.
