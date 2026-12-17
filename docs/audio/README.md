# Space Duel 24 audio

The game mixes a looping melody and bass with up to two simultaneous effects. Timer3 computes one sample every 80 µs. Timer2 and OC1 drive a 62.5 kHz PWM signal on RB7/RP7 (pin 16). The [game driver](../../code/audio/audio.h) starts at **100% master, 100% music and 50% effects**.

The [game loop](../../code/app/main.c) starts music at the beginning of each round and requests effects for accepted shots, impacts, the countdown and the result. See [Audio integration](integration.md) for pin assignments, mixing rules and bench checks.

[Function reference](../api.md#audio) · [Basic and advanced examples](examples.md) · [Implementation and sources](../api.md#implementation-and-sources)

## Examples and recordings

| Asset | What it demonstrates |
| --- | --- |
| [Standalone demo](../../examples/audio/audio_demo.c) | An 8.35 s loop with three test tones, music and effects at the game defaults. Build it separately because it defines its own clock, pins and `main`. |
| [Digital WAV](media/Digital_Demo.wav) and [analog WAV](media/Analog_Demo.wav) | The same 9.5 s sequence before and after the simulated filter and LM386. The [waveforms](media/01_showcase_comparison.png) show individual effects, music and overlapping sounds. |
| [LTspice source](../../hardware/audio/ltspice/Audio_Simulation.asc) and [circuit preview](media/circuit-schematic.png) | The [input network and speaker pair](integration.md#amplifier-and-speakers) use two 100 kΩ resistors in parallel (50 kΩ) and two 8 Ω loads in parallel (4 Ω). |

The digital WAV uses a gain of 0.70. The analog WAV uses 1.5 V per full scale. Compare event timing by ear. Use the [simulation results](../testing.md#integrated-game-validation) for electrical levels and measure loudness on the assembled board.

## Test the current mixer

Run from the repository root in PowerShell with GCC on the path.

```powershell
$test = Join-Path $env:TEMP 'sd24-audio-test.exe'
gcc -std=c99 -O2 -Wall -Wextra -Werror -DAUDIO_HOST_TEST code/audio/audio.c tests/audio/test.c -o $test
if ($LASTEXITCODE -eq 0) { & $test }
```

After a driver change, run `python tests/audio/generate_demo.py` to refresh the standalone source. Compile that file alone in a separate XC16 project for the PIC24FJ64GA002. Run `python tests/audio/render_wav.py` to save the loop as `../local-audio/audio_demo_8.35s.wav`.

For a new 9.5 s comparison, install Python, GCC and LTspice, then run the following commands from the repository root. The workflow uses averaged PWM for the full sequence and a separate switching test for the carrier. It writes results to `../local-audio` and `../Report`. The exported plots use Matplotlib and may differ in style from the published figures.

```powershell
python -m venv ../local-audio/.venv
../local-audio/.venv/Scripts/python.exe -m pip install -r tools/audio/requirements.txt
./tools/audio/Run_Audio.ps1
```
