# Space Duel 24 audio

The game mixes a looping melody and bass with up to two simultaneous effects. Timer3 computes one sample every 80 µs. Timer2 and OC1 drive a 62.5 kHz PWM signal on RB7/RP7 (pin 16). The [game driver](../../code/audio/audio.h) starts at **100% master, 100% music and 50% effects**.

The [game loop](../../code/app/main.c) starts music at the beginning of each round and requests effects for accepted shots, impacts, the countdown and the result. See [Audio integration](integration.md) for pin assignments, mixing rules and bench checks.

[Function reference](../api.md#audio) · [Basic and advanced examples](examples.md) · [Implementation and sources](../api.md#implementation-and-sources)

## Examples and recordings

| Asset | What it demonstrates |
| --- | --- |
| [Standalone demo](../../examples/audio/audio_demo.c) | An 8.35 s loop with test tones and effects. The checked-in copy uses the earlier 90/90/50 mix and has its own clock, pin setup and `main`. Build it alone. |
| [Digital WAV](media/Digital_Demo.wav) and [analog WAV](media/Analog_Demo.wav) | The same 9.5 s reference sequence rendered by the earlier mixer and simulated through an LM386 model with one 8 Ω load. Compare the [waveforms](media/01_showcase_comparison.png) for timing. |
| [LTspice source](../../hardware/audio/ltspice/Audio_Simulation.asc) and [circuit preview](media/circuit-schematic.png) | The reference circuit uses one 100 kΩ input resistor and one 8 Ω speaker equivalent. The [tuned circuit](integration.md#amplifier-and-speakers) uses two parallel pairs. |

The recordings use different playback scales. Use them for timing comparisons only. Acoustic output requires a board measurement.

## Test the current mixer

Run from the repository root in PowerShell with GCC on the path.

```powershell
$test = Join-Path $env:TEMP 'sd24-audio-test.exe'
gcc -std=c99 -O2 -Wall -Wextra -Werror -DAUDIO_HOST_TEST code/audio/audio.c tests/audio/test.c -o $test
if ($LASTEXITCODE -eq 0) { & $test }
```

To build a standalone source file with the current driver, run `python tests/audio/generate_demo.py --output ../audio_demo.c`. Compile that file alone in an XC16 project for the PIC24FJ64GA002. Keep it outside `SpaceDuel24.X`.

For a new 9.5 s comparison, install Python, GCC and LTspice, then run the following commands from the repository root. The workflow combines the current mixer with the checked-in reference circuit. It writes results to `../local-audio` and `../Report`.

```powershell
python -m venv ../local-audio/.venv
../local-audio/.venv/Scripts/python.exe -m pip install -r tools/audio/requirements.txt
./tools/audio/Run_Audio.ps1
```
