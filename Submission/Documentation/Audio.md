# Space Duel 24 Audio Library

The PIC24FJ64GA002 mixes a looping melody, bass and two effects on one PWM output. Playback runs in the background. The game can poll the joysticks and refresh the display while the music plays.

[Audio subsystem overview (PDF)](Appendices/Audio-Subsystem.pdf) — Signal flow, memory usage, synthesis, PWM timing and the speaker circuit.

## Hardware

[System schematic](Schematics/System-Schematic.png) · [Wiring diagram](Schematics/System-Wiring.png)

The [PIC24FJ64GA002](https://ww1.microchip.com/downloads/en/DeviceDoc/39881e.pdf) runs at a 16 MHz instruction clock. Route OC1 to RB7/RP7, pin 16 on the 28-pin package. Timer2 generates 62.5 kHz PWM. Timer3 updates the duty cycle every 80 µs at interrupt priority 3.

The filter and input divider feed a 5 V [LM386N](https://www.ti.com/lit/ds/symlink/lm386.pdf) amplifier. A 220 µF capacitor couples the output to two 23 mm PCB-pin speakers (EE 2361 lab kit part number `ELSPKR80HM23MMPCPIN01`). Each speaker is rated at 8 Ω. Wiring them in parallel gives a nominal 4 Ω load. The amplifier and controller share ground.

## Run the examples

Create a PIC24FJ64GA002 project in MPLAB X with XC16 2.10 and optimization level `-O1`. Keep the supplied folder layout. Compile [audio.c](../Source/code/audio/audio.c) with **one** example at a time. Both examples use [audio_example.h](../Source/examples/audio_example.h) for clock setup, pin routing and configuration bits.

| Example | Expected result |
| --- | --- |
| [Basic tone](../Source/examples/basic/audio_tone.c) | A 440 Hz tone lasts one second. Inspect `tone_started` if the speaker stays silent. Reset to repeat. |
| [Advanced demo](../Source/examples/advanced/audio_demo.c) | Two tones play together, followed by the start cue, music, shots, a hit, an explosion, a brief mute, a countdown tick, timeout and victory. The mixer then returns to silence. |

After the advanced sequence, inspect `demo_status`. A value of 0 means success, 1 indicates setup failure and 2 indicates an unexpected playback result. Only the demo waits between cues.

## Reuse the driver

Add [audio.c](../Source/code/audio/audio.c) and [audio.h](../Source/code/audio/audio.h) to the application. Configure the clock and OC1 pin once in the board startup code. Allow priority 3 interrupts. Call the functions from foreground code. Reserve Timer2, Timer3 and OC1 for audio.

| Function and input | Return value or effect |
| --- | --- |
| `audio_init(instruction_hz)` | Returns true at 16000000 Hz and restores defaults. Other inputs return false without changing playback. |
| `audio_start_music(track)` | Starts or restarts `AUDIO_TRACK_BATTLE`. Unknown tracks have no effect. |
| `audio_stop_music()` | Stops both music voices. Effects continue. |
| `audio_play_effect(effect)` | Returns true if the sound starts. Invalid IDs, uninitialized playback and requests below both active priorities return false. |
| `audio_play_tone(hz, duration_ms)` | Plays a priority 4 sine tone. Returns false before initialization or outside 100–3000 Hz and 1–5000 ms. Otherwise returns true. |
| `audio_set_master_volume(percent)` | Scales both groups. Default 100%. |
| `audio_set_music_volume(percent)` | Scales melody and bass. Default 100%. |
| `audio_set_effect_volume(percent)` | Scales effects and tones. Default 50%. |
| `audio_set_mute(mute)` | True silences output while time advances. False restores the current levels. |
| `audio_is_playing()` | Returns true while any voice is active, including during mute. |
| `audio_reset()` | Stops all voices and preserves volume and mute settings. |

All volume inputs are unsigned bytes. Values above 100 are capped at 100. Send one effect request per event. The mixer takes a free slot first. If both are busy, a request can replace a sound of equal or lower priority. The lowest priority loses, with slot A first on ties.

## Optional host check

From `Source/`, compile and run the advanced sequence with GCC. In this build, `audio_test_sample()` advances the mixer by one sample and returns an unsigned duty code. Silence is 128. The process exit code matches `demo_status`.

```sh
gcc -std=c99 -O2 -DAUDIO_HOST_TEST code/audio/audio.c examples/advanced/audio_demo.c -o audio_demo
./audio_demo
```

The host check exercises the mixer and event sequence. Checking the physical output requires the assembled circuit.
