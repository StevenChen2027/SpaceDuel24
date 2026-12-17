# Hardware validation, 17 December 2026

[Printable and fillable record](tex/Validation.pdf) | [LaTeX source](tex/Validation.tex)

## Production build 628f40f

| Check | Result | Evidence |
|---|---|---|
| Tracked production sources in two local builds | Match | No diff under code/ against 628f40f. MPLAB generated project settings differed. |
| Image integrity | Pass | Both production HEX files were identical. All 1,894 Intel HEX record checksums and EOF checked. |
| Program bytes | 18,642 / 65,274 (28.56%) | MPLAB memoryfile.xml |
| Static data bytes | 1,516 / 8,192 (18.51%) | MPLAB memoryfile.xml. Remaining 6,676 bytes are not a measured stack margin. |
| Programmer | Detected | Windows enumerated MPLAB Snap. No target readback. |
| Flash and startup | Pass, reported by Jason Zhang | The original project was programmed and entered two-player gameplay. |
| Extended board checks | Open | Record each observation on page 3. Preserve the elapsed time, tester, failures and retests. |

Build paths in the linker map identify XC16 2.10, MPLAB X 6.35 and PIC24F-GA-GB DFP 1.11.479. The image hash establishes file identity only. No new compilation in the automation environment was possible because Windows returned error 623 before XC16 started. Do not reuse these measurements for a changed firmware image.

Run `python docs/validation/check_build.py` from the root of a built checkout containing the baseline commit. This checks the tracked production code, Intel HEX checksums, expected hash and memory totals. It never opens the programmer.

## Additional software checks

The 14 host cases in tests/app/run.py and the supplemental input trace passed. The new peripheral diagnostic linked with mock XC registers and has no physical pass claim. These examples are outside the firmware target.

For the demo, record a short assembly overview, a view from each seat and an uninterrupted round with sound. Include a stopwatch during the draw and show the release and joint restart. A team photo or wiring illustration cannot demonstrate timing.
