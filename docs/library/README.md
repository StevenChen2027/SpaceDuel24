# SpaceDuel24 library

[Library.pdf](tex/Library.pdf) | [LaTeX](tex/Library.tex) | [HTML-friendly reference](../api.md) | [Hardware](../hardware/README.md) | [Test record](../validation/README.md)

Pages 2–7 cover startup, the foreground loop, basic checks and the complete game. Pages 8–18 give 63 signatures with inputs, outputs and call sites. The game uses the public frame interface. Lower-level calls are illustrated separately so the production target stays unchanged.

## Basic examples

See [Library.pdf, pages 4-5](tex/Library.pdf) for the exact MPLAB X file sets and [Hardware.pdf, page 3](../hardware/tex/Hardware.pdf) for the pin map. Press down on the joystick itself to close its built-in SW contact. Each joystick has its own digital input. No separate fire buttons are used.

| Entry point | What to observe | Host test |
|---|---|---|
| [Panel](../../examples/display/panel_check.c) | Red 48 by 48 square at (136, 216) on white. Check panel_fault. | RGB565 bytes, window limits, injected SPI error |
| [Joysticks](../../examples/joystick/main.c) | Center both sticks, inspect each axis, press and hold SW, consume, release and press again. | Both Watch snapshots and independent debounced events |
| [Tone](../../examples/audio/tone_check.c) | One 440 Hz tone for one second, then silence. | Mixer midpoint crossings, idle duty code and routing failure |

### Reproduce the checks

From the repository root with Python 3 and GCC on PATH, run `python tests/basic/run.py`. Each case checks the original entry point with host headers, then links and runs a test harness with the actual peripheral software and mocked hardware. Keep tests/basic/mock, BASIC_HOST_TEST and AUDIO_HOST_TEST out of all target projects.

To compile and link all three PIC24 examples from PowerShell with XC16 2.10, choose a new output directory and run the following command. This uses the compiler's bundled device support. Use the MPLAB X instructions for the project device pack.

```powershell
python tests/basic/run.py --xc16 "C:\Program Files\Microchip\xc16\v2.10\bin" --out ..\BasicXC16
```

Expect three PASS XC16 link messages and panel.elf, sticks.elf and tone.elf. The script does not program a board. On this Windows host XC16 stopped before compilation with DLL relocation error 623. The automated host checks passed. Standalone PIC24 linking and physical observations remain unverified. Use [Validation.pdf, page 7](../validation/tex/Validation.pdf) to plan a bench run.

## Advanced examples

- [Production main](../../code/app/main.c) polls controls during LCD transfers, dispatches audio and starts rounds. [View](../../code/app/view.c) takes snapshots and manages effects and results.
- [Peripheral diagnostics](../../examples/advanced/diagnostics.c) uses the panel-check source list in [interfaces](../interfaces.md) plus code/display/renderer.c. Replace the example main. Do not include the game entry point. Hold sticks centered and watch diagnostic_stage for the SPI probe, calibration, drawing and completion.
- [Input replay](../../examples/advanced/input_trace.c) runs with assertions enabled. From the repository root run `gcc -std=c99 -Wall -Wextra -Werror examples/advanced/input_trace.c code/joystick/joystick.c -o trace` and execute the resulting program.
- [Mixer tests](../../tests/audio/test.c) include sound controls and the host-only sample path. Run `python tests/app/run.py` for all host configurations.

## Rebuild the manuals

Keep the repository layout for the two PNG wiring figures. In each tex directory run pdflatex twice on the local .tex file. Use the generated PDF alongside its source. The validation report includes the integrated board results on page 3 and the standalone checks on page 7.
