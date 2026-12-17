# Audio integration

[Public functions](../api.md#audio) · [Compilable examples](examples.md) · [Contributions and sources](../api.md#implementation-and-sources)

## Startup and timing

[Board startup](../../code/board/board.c) establishes a nominal 16 MHz instruction clock and starts the 1 ms Timer1 tick. After display initialization, [the application](../../code/app/main.c) calls `board_audio_pin_init()` to map OC1 to RB7/RP7 and then calls `audio_init(BOARD_FCY_HZ)`. If either call fails, the game continues silently. The driver checks the supplied clock value and cannot measure the physical clock.

| Resource | Setting | Role |
| --- | --- | --- |
| Timer1 | Priority 4 | Board time base for input, game and display scheduling |
| Timer2 and OC1 | 1:1, `PR2 = 255` | 62.5 kHz PWM on pin 16. Duty code 128 gives 50% duty at silence. |
| Timer3 | 1:1, `PR3 = 1279`, priority 3 | Computes one sample and writes `OC1RS` every 80 µs, or five PWM periods |

Call the [public API](../../code/audio/audio.h) from the foreground after successful initialization. Playback requests return immediately. Timer3 advances playback independently of display refresh and joystick polling.

## Game events

| Event | Action |
| --- | --- |
| Round start or rematch | Reset all voices and start `AUDIO_TRACK_BATTLE`. Both effect slots remain available for opening shots. |
| Accepted shot | Request `AUDIO_SHOT_P1` or `AUDIO_SHOT_P2` when the corresponding shot counter increases. |
| Hit or projectile collision | Request one `AUDIO_HIT` for the update, even if several impacts occur. |
| Clock changes to 3, 2 or 1 | Request `AUDIO_COUNTDOWN` once per change. |
| Round ends | Clear all voices first. Play `AUDIO_TIMEOUT` at zero seconds, `AUDIO_EXPLOSION` for simultaneous elimination or `AUDIO_VICTORY` for a win. Skip other cues for that update. |

The [mixer](../../code/audio/audio.c) fills free effect slots first. When both are busy, an incoming sound may replace the lowest-priority effect if its priority is at least as high. Equal slot priorities select the first slot. Rejected requests expire immediately.

| Priority | Sounds |
| --- | --- |
| 4 | Victory, timeout, test tone |
| 3 | Explosion, start cue |
| 2 | Hit, countdown |
| 1 | Player shots |

At the default 100/100/50 settings, the music trim falls from 250/128 to 104/128 in about 3 ms when an effect starts. It recovers in about 12 ms after the last effect. A soft limiter compresses excursions beyond 100 counts from the midpoint. Playback advances while muted. Reset preserves volume and mute settings.

## Amplifier and speakers

See the [system wiring diagrams](../resources.md#wiring-diagrams) for the signal path and physical pin numbers.

The tuned build uses a 3.3 V PIC24 and a 5 V LM386 with common ground. The [LTspice model](../../hardware/audio/ltspice/Audio_Simulation.cir) uses the same parallel pairs as the board. Reported power covers both loads together. The PWM source and `RLEAK` exist only in the simulation.

| Node | Tuned wiring |
| --- | --- |
| RB7 to LM386 pin 3 | 5.1 kΩ series resistor, 10 nF to ground, then 1 µF in series. Two parallel 100 kΩ resistors provide 50 kΩ in series with the input. Connect 2.2 kΩ from pin 3 to ground. |
| LM386 supply | Connect pins 2 and 4 to ground and pin 6 to 5 V. Bypass pin 6 with 100 nF and 10 µF in parallel to ground. Leave pins 1, 7 and 8 open. |
| Pin 5 to speakers | Connect the positive terminal of the 220 µF capacitor to pin 5. Its negative terminal feeds both 8 Ω speakers in parallel, with both returns grounded. The nominal combined load is 4 Ω. |
| Pin 5 to ground | Connect 10 Ω and two 100 nF capacitors in series. |

## Bench checks

- **AUDIO-01** Check the carrier at pin 16. Use `audio_play_tone(440, 500)` and inspect the filtered waveform. The API accepts 100–3000 Hz and 1–5000 ms.
- **AUDIO-02** Measure the worst Timer3 interrupt duration with all voices active during LCD transfers. Check for missed 80 µs deadlines and verify the Timer1 tick.
- **AUDIO-03/04** Fire both players, check the result cue and start a rematch. Verify that previous sounds end and the music restarts.
- **MEM-01 / INT-01** Check the integrated XC16 memory map and stack margin. Measure amplifier clipping and supply current with the actual speakers.

See [host tests and examples](README.md) and the [project test record](../testing.md). Host tests exercise mixer logic. Timing and amplifier behavior require measurements on the board.
