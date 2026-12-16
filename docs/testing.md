# Testing

> Current input validation: [2026-12-01 record](test-results/input-alignment-2026-12-01.md).
> Software/mock results and physical checks are recorded separately. Standalone test programs are excluded from the game target.

Use this document to define repeatable tests and record their results.

Run module tests first, then test the modules together. Use the same test ID when repeating a test after a fix.

The test list below describes planned coverage. Recorded results follow the checklist.

## 1. Test rules

- Test the commit or working revision described in the record.
- Record the compiler, device pack, clock, and relevant wiring.
- Separate a successful build from a successful hardware test.
- Compare actual behavior with the expected result.
- Keep failed results and add a retest record after the fix.
- Link screenshots, videos, logs, or measurements when they help verify the result.
- State which tests were run in the PR.

For code that changes pins, clocks, timers, or shared interfaces, repeat tests for every affected module.

## 2. Status values

| Status | Meaning |
| --- | --- |
| Not run | The test has not been executed |
| Pass | The observed result meets the expected result |
| Fail | The observed result does not meet the expected result |
| Blocked | Missing hardware, code, or another issue prevents execution |

Write the blocking reason for a `Blocked` result.

## 3. Test record template

Copy this section for each test run.

### TEST-ID — Short test name

| Item | Value |
| --- | --- |
| Date | YYYY-MM-DD |
| Branch | Branch name |
| Commit | Commit hash, with local changes noted if present |
| MPLAB X | Version |
| XC16 | Version |
| Device pack | Name and version |
| Hardware | Board, display, and relevant connections |
| Clock | Confirmed or assumed FCY |
| Status | Not run |

#### Purpose

Describe the behavior being checked.

#### Setup

List the starting state, wiring, and test inputs.

#### Steps

1. Describe an action.
2. Describe the next action.
3. Describe what to measure or observe.

#### Expected result

State the required behavior and any numerical tolerance.

#### Actual result

Not run.

#### Evidence

Add a repository-relative link to the log, image, video, or measurement.

#### Follow-up

Record the issue, fix, and retest reference if needed.

## 4. Build and board tests

| ID | Test | Expected result |
| --- | --- | --- |
| BUILD-01 | Clone into a new directory and open `SpaceDuel24.X/` | Sources and logical folders resolve through relative paths |
| BUILD-02 | Clean and Build with the agreed tool versions | Build completes and warnings are reviewed |
| BOARD-01 | Check clock and shared time base | Measured timing agrees with the configured values within the agreed tolerance |
| BOARD-02 | Check pin modes and PPS | Analog inputs and peripheral routes match `resources.md` |
| BOARD-03 | Initialize the display after ADC setup | Joystick channels remain configured as analog inputs |

## 5. Joystick tests

| ID | Test | Expected result |
| --- | --- | --- |
| JOY-01 | Start with both joysticks released | Each axis calibrates to its own center |
| JOY-02 | Leave both joysticks released | Processed movement remains zero within the dead zone |
| JOY-03 | Move each axis in both directions | Output sign and range match the header agreement |
| JOY-04 | Compare small and large deflections | Sensitivity follows the selected curve |
| JOY-05 | Move both players simultaneously | Both input states update independently |
| JOY-06 | Press, hold, release, and press a fire button again | One event per debounced press, with the next press detected after release |
| JOY-07 | Repeat JOY-06 for both players | Each button keeps independent debounce state |

Use injected samples for repeatable logic tests when possible. Repeat the relevant checks with physical joysticks.

## 6. Game tests

| ID | Test | Expected result |
| --- | --- | --- |
| GAME-01 | Start or reset a match | Positions, health, projectiles, timer, and result state reset |
| GAME-02 | Move players toward all boundaries | Players stay within their allowed area |
| GAME-03 | Fire with a free projectile slot | A projectile appears with the correct position and direction |
| GAME-04 | Fill the projectile pool and fire again | The documented full-pool behavior occurs without writing outside the pool |
| GAME-05 | Move a projectile into and past a target | Hits and misses follow the collision rule |
| GAME-06 | Remove a player's remaining health | The correct win/loss result occurs and the match ends once |
| GAME-07 | Let the 30-second countdown finish | The documented timeout result occurs |
| GAME-08 | Restart after a finished match | No stale bullets, results, or input events carry into the new match |

Test the game with known inputs and time values before depending on the screen.

## 7. Display and audio tests

| ID | Test | Expected result |
| --- | --- | --- |
| DISP-01 | Initialize and draw basic colors | Orientation, color order, and dimensions are correct |
| DISP-02 | Draw sprites and rectangles near edges | Clipping or rejection matches the function contract |
| DISP-03 | Move both ships and several bullets | Moving objects leave no unwanted trails or erased neighboring objects |
| DISP-04 | Update timer, health, and result banners | Both player views show the game state correctly |
| DISP-05 | Request a zero-sized rectangle or invalid scale | The operation follows the documented input handling |
| AUDIO-01 | Play a known note | Frequency and duration agree with the configured values |
| AUDIO-02 | Play music while moving and firing | Input and game updates continue |
| AUDIO-03 | Request overlapping sound events | Playback follows the agreed sound priority |
| AUDIO-04 | End and restart a match | Music and effects return to the correct state |

## 8. Integration and performance tests

| ID | Test | Expected result |
| --- | --- | --- |
| INT-01 | Move and fire with both players while music plays | Inputs, graphics, collisions, and audio work together |
| INT-02 | Run a full 30-second match | Countdown follows elapsed time despite changing rendering load |
| INT-03 | Run at maximum projectile count with effects | Timing stays within the agreed budget, or missed targets are recorded |
| INT-04 | Run at least ten consecutive matches | No unexpected reset, stuck input, or stale game state |
| MEM-01 | Inspect the build output and map file | Static memory usage fits the budget |
| MEM-02 | Check stack demand under the heaviest tested load | Stack use fits the allowance with margin |
| PERF-01 | Measure input, game, and display update intervals | Results meet the targets in `resources.md` or document required changes |

Measure performance on the full integrated build. Record typical and worst observed intervals and the measurement method.

## 9. Result summary

Add a row after each recorded test run.

| Date | Test ID | Commit | Status | Evidence or record |
| --- | --- | --- | --- | --- |
| — | — | — | Not run | — |

Keep evidence under `docs/test-results/` when needed. Use filenames that include the test ID and date.

A hardware test marked `Not run` or `Blocked` remains pending. Include that status in the PR so the team can decide what is ready to merge.

## Input alignment results - 2026-12-01

Revision: e9685af plus uncommitted local input alignment edits. Records and
evidence follow the template above; host/mock passes do not establish physical
passes. Existing main, timer ISR, chip config and local project settings were
preserved. New regression mains are host-only and are not firmware sources.

| Date | Test ID | Commit | Status | Evidence or record |
| --- | --- | --- | --- | --- |
| 2026-12-01 | BUILD-02, local test image and example | e9685af + local edits | Pass, build only | [Record](test-results/input-alignment-2026-12-01.md) |
| 2026-12-01 | JOY-01 through JOY-07 | e9685af + local edits | Pass, injected samples only | [Results](test-results/software-validation-2026-12-01.txt) |
| 2026-12-01 | BOARD-02/03, GAME-08 input boundary | e9685af + local edits | Pass, mocked hardware only | [Record](test-results/input-alignment-2026-12-01.md) |
| 2026-12-01 | BOARD-01/02/03, JOY-01 through JOY-07 physical | e9685af + local edits | Not run | [Hardware checklist](test-results/input-alignment-2026-12-01.md#physical-acceptance-remaining) |
| 2026-12-01 | GAME-08, INT-01, AUDIO-02, PERF-01 physical | e9685af + local edits | Not run | [Hardware checklist](test-results/input-alignment-2026-12-01.md#physical-acceptance-remaining) |

## Fire-reset review regression - 2026-12-01

Review [4762185405](https://github.com/humgzan/SpaceDuel24/pull/3#discussion_r4762185405)
identified a real GAME-08/JOY-06 edge case: a single high sample at reset could
replace a debounced held state and produce a stale shot after returning low.
The fix preserves debounce state, clears pending events and rearms only after
a confirmed release. Already-confirmed released keys remain armed.

| Date | Test ID | Revision tested | Status | Evidence |
| --- | --- | --- | --- | --- |
| 2026-12-01 | JOY-06 / GAME-08 bounce regression, original | 880f5b5 | Fail, host reproduction | [Record](test-results/fire-reset-review-2026-12-01.md) |
| 2026-12-01 | JOY-06/07 / GAME-08 bounce regression, fixed | 880f5b5 + main ae67c4d + review fix | Pass, host only | [Record](test-results/fire-reset-review-2026-12-01.md) |
| 2026-12-01 | BUILD-02, XC16 production/SNAP debug and demo | Same fixed revision | Pass, build only | [Results](test-results/fire-reset-review-2026-12-01.txt) |
| 2026-12-01 | Existing joystick/board wrappers and audio | Same fixed revision | Pass, host only | [Results](test-results/fire-reset-review-2026-12-01.txt) |
| 2026-12-01 | JOY-06/07 / GAME-08 physical reset bounce | Same fixed revision | Not run | Requires physical board and full game |
| 2026-12-01 | BOARD-01/03, AUDIO-02, INT-01, PERF-01 | Same fixed revision | Not run | Requires actual clock, display, audio and measured timing |

Run the committed regression from the repository root:

```bash
python3 -m unittest discover -s tests/joystick -p test_fire_reset.py -v
```

The C regression has no main. The Python runner creates a temporary host entry
and executable; none are added to the firmware. Timer1 remains the shared 1 ms
clock, joystick polling remains 5 ms, and main's Timer2/Timer3 audio allocation
is preserved. The team application main and both standalone demo files are
unchanged. Physical checks remain Not run, not inferred from software passes.

## App development check, 2026-12-16

- Host GCC C99 with warnings as errors, local test main. Passed four-shot energy limit, both winners (GAME-06), projectile cancellation, spark expiry and unequal-HP timeout across tick wrap (GAME-07). Partial coverage for GAME-02 and GAME-05.
- XC16 build blocked by Windows DLL relocation error. PIC24, joystick integration, actual time accuracy, rendering and sound: Not run.
- The original game-only branch ran one round per reset. The integrated build below adds a rematch gesture.

## Integrated game build 2026-12-16

The integration uses the game loop at `fdf5bee`, display at `f776c70` and audio based on `f82b5c2` with the 100/100/50 mix. The game branch already includes the joystick code from `main`.

| Check | Result |
| --- | --- |
| Firmware | XC16 2.10 and PIC24F-GA-GB_DFP 1.11.479 built all 12 C files at `-O1` and generated a HEX file. The link used 18,618 bytes of program memory and 1,546 bytes of static RAM. Stack peak remains unmeasured. |
| Game loop | Two simulated rounds covered simultaneous shots, timer wrap, timeout, restart and held-button suppression. The longest polling gap was 5 ms with a simulated cost of 4 µs per pixel, 32 µs per window and 15 µs per clock read. |
| Display | Host checks covered 1,000 ship moves, 314 reference frames, six scrolling clouds, four hearts, all 16 shot slots, 160 ms sparks and 360 ms explosions. Both wins, double knockout, timeout and restart passed. |
| Audio | The host run produced audio during play, reached silence after the timeout cue and restarted music on the next round. |
| Hardware | Pending. These checks do not measure the physical board, screen, controls or speakers. |

### Board acceptance

1. Center both sticks at startup. Check movement, firing, energy and the four hearts for each player. Verify that clouds reappear behind moving ships.
2. Run a round with movement and sound. Measure the 1 ms clock, polling gaps, frame time and Timer3 timing against the 80 µs sample interval. Follow the [audio bench checks](audio/integration.md#bench-checks).
3. Check a knockout and a timeout. Release both buttons, then press both after one second. Confirm that HP, energy, projectiles, countdown and music reset without a carried-over shot. Repeat for ten rounds.
