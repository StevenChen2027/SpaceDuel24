# Space Duel 24 audio

The PIC24 plays melody, bass and two sound effects through one PWM output. The game requests a sound once per event and continues immediately. Timer3 advances all four voices every 80 µs.

[Integration and wiring](integration.md) · [Public API](../../code/audio/audio.h) · [Mixer](../../code/audio/audio.c)

## Signal path

![Foreground calls feed the four-voice mixer, Timer2 and OC1, then the filter and amplifier.](media/00_audio_flow.png)

The defaults are **100% master, 100% music and 50% effects**. While an effect plays, the music gain falls from 1.95× to 0.81× in about 3 ms. It recovers over about 12 ms after the last effect ends. A soft limiter compresses peaks beyond 100 counts on either side of the PWM midpoint.

## Circuit

Two 100 kΩ resistors in parallel give 50 kΩ. The two identical 8 Ω speakers in parallel present a nominal 4 Ω load. Follow the [wiring guide](integration.md#physical-wiring) for the ground connections and parts used only in the model.

![LM386 circuit with pins 2 and 4 grounded, a 50 kΩ input resistance and two parallel 8 Ω loads.](media/circuit-schematic.png)

The [audio development branch](https://github.com/humgzan/SpaceDuel24/tree/xu/audio) contains the standalone demo, tests, LTspice files and audio samples. Check its volume settings before comparing it with the game.
