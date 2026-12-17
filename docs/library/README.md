# SpaceDuel24 library

[Library.pdf](tex/Library.pdf) | [LaTeX](tex/Library.tex) | [HTML-friendly reference](../api.md) | [Hardware](../hardware/README.md) | [Test record](../validation/README.md)

Pages 2–6 cover startup, the foreground loop, basic checks and the complete game. Pages 7–17 give 63 signatures with inputs, outputs and call sites. The game uses the public frame interface. Lower-level calls are illustrated separately so the production target stays unchanged.

## Advanced examples

- [Production main](../../code/app/main.c) polls controls during LCD transfers, dispatches audio and starts rounds. [View](../../code/app/view.c) takes snapshots and manages effects and results.
- [Peripheral diagnostics](../../examples/advanced/diagnostics.c) uses the panel-check source list in [interfaces](../interfaces.md) plus code/display/renderer.c. Replace the example main. Do not include the game entry point. Hold sticks centered and watch diagnostic_stage for the SPI probe, calibration, drawing and completion.
- [Input replay](../../examples/advanced/input_trace.c) runs with assertions enabled. From the repository root run `gcc -std=c99 -Wall -Wextra -Werror examples/advanced/input_trace.c code/joystick/joystick.c -o trace` and execute the resulting program.
- [Mixer tests](../../tests/audio/test.c) include sound controls and the host-only sample path. Run `python tests/app/run.py` for all host configurations.

## Rebuild the manuals

Keep the repository layout for the two PNG wiring figures. In each tex directory run pdflatex twice on the local .tex file. Use the generated PDF alongside its source. The validation sheet has interactive fields. Save completed copies separately so the original stays reusable.
