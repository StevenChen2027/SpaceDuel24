# Code contributions and AI use

## Prior work and original contributions

The proposal compared two common game designs. In [two-player Arduino Pong](https://projecthub.arduino.cc/bruno_opaiva/pong-game-for-2-players-2e30f5), each paddle moves along one axis. [Rob Cai's Arduino shooter](https://blog.arduino.cc/2022/07/06/this-small-space-invaders-game-runs-on-an-arduino-nano-with-a-salvaged-crt-display/) uses separate buttons for movement and firing. Space Duel 24 gives each player a two-axis joystick with a built-in fire switch. Both ships can move and fire at the same time.

[Voja Antonic's PIC24 console](https://hackaday.io/project/5574-single-chip-game-console) mixes five audio channels with a resistor network. Space Duel 24 mixes four voices in software on the PIC24FJ64GA002 and drives one PWM pin. Two slots handle simultaneous effects while the melody and bass continue. The mixer lowers the music during effects and limits peaks.

## Audio — Justin Xu

### Independently written code

Justin Xu designed the audio architecture and wrote the original public API in `audio.h`. He defined the constants, enums and data structures used by the driver. His first implementation in `audio.c` handled initialization, start, stop, mute and separate volume controls for the master output, music and effects.

Xu configured GPIO, PPS, Timer2, Timer3, interrupts and OC1 PWM output. He connected game events to the audio API, assembled the speaker circuit and tuned the mix on the board.

### AI-assisted implementation and revisions

OpenAI Codex helped implement direct digital synthesis, four-voice mixing, amplitude envelopes and pitch sweeps. It also helped optimize fixed-point arithmetic in the sample interrupt and revise the game integration.

Codex assisted with the standalone examples, software tests, LTspice automation and waveform analysis.

### Mixer improvements

The first mixer used fixed gains and clipped peaks at the output limits. Codex helped add automatic music gain control and a soft limiter. Music fades down in about 3 ms when effects start and recovers in about 12 ms after they end. The limiter compresses only the part of each peak that exceeds 100 counts from the PWM midpoint.

### Final review

Codex checked formatting, clarified variable names and refined the English comments. It also split waveform generation and pitch updates into inline functions. The firmware image and all 223,125 samples from two demo sequences matched the version before this cleanup.

### Technical references

- [Microchip PIC24FJ64GA002 data sheet](https://ww1.microchip.com/downloads/en/DeviceDoc/39881e.pdf) for timer operation, peripheral pin selection and output compare.
- [Texas Instruments LM386 data sheet](https://www.ti.com/lit/ds/symlink/lm386.pdf) for amplifier wiring and power supply requirements.

## Circuit diagrams

OpenAI Codex generated the [system schematic](Schematics/System-Schematic.png) and [wiring diagram](Schematics/System-Wiring.png) using Fritzing. The team supplied the component values, pin assignments and wiring details. Team members assembled the circuit and tested it on the physical board.
