# vex2027

VEX IQ (2nd gen) robot code, written in VEXcode IQ.

## Projects

| File | What it is | Brain slot |
| --- | --- | --- |
| `lift_auto/lift_auto.iqcpp` | Lift robot autonomous (C++) | 2 |
| `lift_auto/lift_auto_comp.iqcpp` | Lift robot autonomous, competition copy (C++) | 8 |
| `lift_drive/current_lift.iqcpp` | Lift robot driver control (C++) | 2 |
| `lift_drive/original_lift.iqblocks` | Original lift driver control (Blocks) | 2 |
| `pneu_drive/current_pneu.iqblocks` | Pneumatic robot driver control (Blocks) | 1 |
| `pneu_drive/original_penumatric.iqblocks` | Original pneumatic driver control (Blocks) | 1 |
| `sling_auto/sling_auto.iqcpp` | Sling robot autonomous (C++) | 8 |
| `sling_auto/sling_auto_neat.iqcpp` | Tidier `sling_auto` without the time reporting (no report screen, times, counters or test modes); the one to run (C++) | 8 |
| `sling_auto/3Y_sling_auto_neat.iqcpp` | Copy of `sling_auto_neat` being tuned: L4 with three bags, sensor turns, one-speed `driveStraight` that stops when stuck, lift that eases into the top and holds (C++) | 8 |
| `sling_auto_kids/sling_auto_l3.iqcpp` | Practice copy of `sling_auto`: blank L3 route to fill in with simple motor functions (C++) | 6 |
| `sling_auto_kids/sling_auto_l4.iqcpp` | Practice copy of `sling_auto`: blank L4 route to fill in with simple motor functions (C++) | 7 |
| `sling_auto_kids/sling_auto_l3_basic.iqcpp` | Same blank L3 route, to fill in with VEX motor commands directly (`spinFor`, `spin`, ...), to compare with the helpers (C++) | 3 |
| `sling_auto_kids/sling_auto_l4_basic.iqcpp` | Same blank L4 route, to fill in with VEX motor commands directly, to compare with the helpers (C++) | 4 |
| `sling_drive/sling_drive.iqcpp` | Sling robot driver control (C++) | 1 |
| `teaching/basics.iqcpp` | Starter project for the C++ intro slides: just the brain and `Motor1` on port 1, empty `main()` (C++) | 5 |
| `sling_drive/sling_drive.iqblocks` | Sling robot driver control (Blocks) | 1 |

Slots are numbered as VEXcode shows them (1 to 8). The project file stores one
less: its `"slot"` field is 0 for slot 1 and 7 for slot 8.

Projects that share a slot overwrite each other on the brain. Check the slot in
VEXcode before downloading.

## Rules for editing

A `.iqcpp` file is not plain C++: it is one line of JSON that holds the code
(in its `textContent` field) plus the robot's device setup.

- **Edit code in VEXcode IQ, or in VS Code with the viewer installed** (setup
  step 3). Never paste plain C++ into a `.iqcpp` file in any other editor
  (including GitHub's web editor): VEXcode then says the project file is
  corrupt.
- **Don't have a project open in VEXcode while editing it in VS Code.** Close
  it in VEXcode first and reopen it after saving in VS Code. Otherwise VEXcode
  can save its older copy over your changes.
- **Change devices and ports in VEXcode only.** VEXcode rewrites the
  `VEXcode Generated Robot Configuration` section at the top of the code from
  its device setup, so edits there are lost.
- **Close the project in VEXcode before `git pull` or switching branches**, and
  reopen it afterwards, for the same reason.

## One-time setup (each computer)

### 1. Install jq

`jq` reads the code out of the JSON.

- macOS: `brew install jq` (many Macs already have it at `/usr/bin/jq`)
- Windows: `winget install jqlang.jq`

### 2. Make git show code changes in `.iqcpp` files

Run this once in your clone of the repo:

```bash
git config diff.iqcpp.textconv 'sh -c '\''out=$(jq -r .textContent "$0" 2>/dev/null) && printf "%s\n" "$out" || cat "$0"'\'''
```

`.gitattributes` (already in the repo) marks `.iqcpp` files; this command tells
your git how to read them. Without it, `git diff` shows each `.iqcpp` file as
one long changed line. Older commits stored some files as plain C++, and the
command shows those as they are.

### 3. Install the VS Code viewer (needed to read or edit code in VS Code)

```bash
tools/vscode-iqcpp-viewer/install.sh
```

This needs `bash`, `jq`, `zip` and VS Code. Then run **Developer: Reload
Window** in every open VS Code window; until you do, VS Code keeps running the
version it already had. Run the script (and reload) again whenever
`tools/vscode-iqcpp-viewer` changes.

## Editing code and seeing changes

- **VS Code:** opening a `.iqcpp` file shows its code as C++. Edit it and save
  as usual; saving puts the code back into the `.iqcpp` file and leaves the
  device setup, slot and version info as they were. The `{}` button in the
  tab's title bar shows the raw JSON (don't edit that). To turn the viewer off,
  set `iqcppViewer.openAsCode` to `false` in VS Code settings.
- **VS Code Source Control:** clicking a changed `.iqcpp` file shows a C++ diff.
  The compare button in the code view's title bar opens the same diff. You can
  edit the right-hand (current) side; the left-hand side is the older version
  from git and is read-only.
- **Terminal:** `git diff` and `git log -p` show C++ changes. `git diff --stat`
  still counts each `.iqcpp` file as one line.

## Running `lift_auto_comp` on the robot

The TouchLED shows what the robot is doing, and a press does the next step:

| LED | Meaning | Press |
| --- | --- | --- |
| Blue | Calibrating the inertial sensor (about 2 s); keep the robot still | Ignored |
| Green | Ready | Starts the run |
| Orange | Running | Stops the run |
| Red | Run finished; the screen shows the time report | Starts the next run |
| Red | Run stopped with the TouchLED; the screen shows the time report | Recalibrates (blue, then green) |

- The program calibrates the sensor when it starts (blue for about 2 s), so
  wait for green before the first run, and don't touch the robot meanwhile.
- Presses within 0.5 s of an LED change are ignored when starting a run or
  recalibrating, so a double tap can't start a run by accident. A press while
  the robot is running always stops it at once.
- The joystick drives the robot when the LED is green or red, but not while it
  is blue or orange.

## Running `sling_auto` on the robot

A TouchLED on port 2 starts and stops runs, and its colour shows the state.
The screen shows it too.

| Screen | TouchLED | Press |
| --- | --- | --- |
| CALIBRATING (about 2 s); keep the robot still | Red | Ignored |
| READY, next route L4; one long note after calibrating | Green | Starts L4 at once |
| Report after L4, two beeps: put the robot in place for L3 | Purple, blinking | Starts L3 at once |
| RUNNING (L4 or L3) | White | Stops the run at once |
| Report after the match (L3 done or time up) | Green | Starts a new match (L4) |
| Inertial error | Red, blinking | Recalibrates |

- The routes run in order, one per press: L4 (`routeL4()`), then L3
  (`routeL3()`), then L4 again. When a run ends, finished or stopped, the
  robot beeps twice: put it in place for the next route and press. The report
  shows which route is next. To practise L3 on its own, set `FIRST_ROUTE` to 1.
- Match clock: the first press of a match starts a clock, shown on the
  screen. The match ends when L3 (the last route) ends, or when the clock
  reaches `MATCH_TIME_LIMIT_S` (59.5 s): then everything stops at once, even
  mid-route. L3 keeps fetching bags from the loader until then. At the end of
  a match every motor goes loose (coast), the report shows `MATCH` or `TIME
  UP` with the time, and the next press starts a new match from L4.
- Whenever a run ends (finished, stopped with a touch, or out of time), every
  motor goes loose: the robot rolls to a stop and the lift drops.
- The lift position is counted from where the lift was when the program
  started, so start the program with the lift all the way down.
- `RUN_MODE` at the top of the code picks what a run does: the routes,
  a 500 mm drive test, or a 90 degree turn test. Use the tests
  first to tune the robot (see the notes at the top of the code).
- On the READY screen, the Brain's check button zeroes the readings. Then
  push the robot through a route step by hand (the wheels turn freely): the
  screen shows the heading change and how far each wheel rolled, in mm. On the
  report screen, the check button goes back to READY.
- There is no joystick driving in `sling_auto`.
