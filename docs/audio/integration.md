# Space Duel 24 audio integration

[Audio overview](README.md) · [Public API](../../code/audio/audio.h)

## Board setup

Compile [audio.c](../../code/audio/audio.c) once and include [audio.h](../../code/audio/audio.h). The board sets the instruction clock to 16 MHz, configures RB7 as a digital output and maps OC1 to RP7 before calling `audio_init(16000000UL)`. Continue silently if initialization fails.

| Resource | Role |
| --- | --- |
| Timer2 and OC1 | 62.5 kHz PWM on RB7, pin 16. Prescaler 1:1, PR2 = 255. |
| Timer3 | 12.5 kHz sample interrupt, priority 3. Prescaler 1:1, PR3 = 1279. |
| Timer1, ADC1 and SPI1 | Reserved for the board clock, controls and display. |

The integrated game calls `board_audio_pin_init()` before `audio_init(BOARD_FCY_HZ)`. The standalone driver leaves the clock and pin mapping to its caller. A successful call checks the supplied clock value. The driver cannot measure the actual clock.

## Game events

Use the public API from the foreground. Each call returns immediately. Timer3 writes one duty value to OC1RS every 80 µs. Silence is 128. The two effect slots use priority replacement. A rejected request can be dropped.

| Event | Audio action |
| --- | --- |
| Round begins | Call `audio_reset()`, then `audio_start_music(AUDIO_TRACK_BATTLE)`. Leave both effect slots free for opening shots. |
| Accepted shot | Play `AUDIO_SHOT_P1` or `AUDIO_SHOT_P2` once. |
| Hit or projectile clash | Play one `AUDIO_HIT` per update. |
| Timer reaches 3, 2 or 1 | Play `AUDIO_COUNTDOWN`. |
| Round ends | Reset playback. Play `AUDIO_TIMEOUT`, `AUDIO_EXPLOSION` for a double knockout, or `AUDIO_VICTORY` for a winner. |

Pass effect IDs to `audio_play_effect()` once per event. A round-ending cue takes precedence over hits, countdown ticks and shots. The game checks the accepted shot counters so that holding a button cannot retrigger a sound on every poll.

When both effect slots are busy, an equal or higher priority request replaces the lowest priority effect. A tie between slots selects the first. The API returns `false` for a rejected request. Drop it without retrying.

| Priority | Effects |
| ---: | --- |
| 4 | Timeout, victory, test tone |
| 3 | Explosion, start |
| 2 | Hit, countdown |
| 1 | Player 1 and player 2 shots |

## Playback levels

Initialization sets master and music to 100% and effects to 50%. Reset preserves these settings and the mute state. Muting leaves the playback clocks running.

When both players fire together, music gain falls from 250/128 to 104/128 over 37 sample periods (2.96 ms). It returns over 146 periods (11.68 ms) once the second shot ends. The limiter compresses only the part of a peak beyond ±100 signed counts. Silence stays at code 128.

## Physical wiring

| Connection | Components |
| --- | --- |
| RB7 to LM386 pin 3 | 5.1 kΩ series, 10 nF to ground, 1 µF series, then two 100 kΩ resistors in parallel. Connect 2.2 kΩ from pin 3 to ground. |
| Supply | Connect pin 6 to 5 V. Bypass to ground with 100 nF and 10 µF in parallel. Keep the PIC24 on 3.3 V. |
| Ground and gain | Connect pins 2 and 4 to common ground. Leave pins 1, 7 and 8 open. |
| Output | Connect pin 5 to the positive lead of 220 µF. Connect the other lead to both speaker positives. Ground both speaker negatives. |
| Output network | From pin 5, connect 10 Ω and two 100 nF capacitors in series to ground. |

See the [schematic](media/circuit-schematic.png) for the modeled connections. The two identical 8 Ω speakers give a nominal 4 Ω load. The model uses a 1 GΩ resistor at the capacitor midpoint for a DC reference. Omit this resistor and the simulated PWM source on the board.

## Bench checks

The following checks are pending on the integrated board.

1. Confirm a 62.5 kHz carrier on RB7 and 50% duty at idle.
2. Play both shots during music. Check that the melody continues and recovers after the second shot.
3. Measure Timer3 execution with input and display updates active. The 80 µs interval is the available time per sample.
4. Check the 5 V rail, speaker waveform, distortion and amplifier temperature during the loudest passage. The simplified LM386 model cannot establish acoustic loudness or thermal margin.
