# Reusing the audio library

These two programs use the current driver. Each has its own `main`. Build one at a time in a separate PIC24FJ64GA002 project. Keep the game project unchanged.

## Hardware and build

- Use a [PIC24FJ64GA002](https://ww1.microchip.com/downloads/en/DeviceDoc/39881e.pdf) with a 16 MHz instruction clock. Connect pin 16 through the filter to a [TI LM386](https://www.ti.com/lit/ds/symlink/lm386.pdf) as shown in the [wiring diagrams](../resources.md#wiring-diagrams). The display and joystick modules are optional for both programs.
- Add `code` to the compiler include path. Compile the example with `audio/audio.c`, `board/board.c`, `board/config_bits.c`, `drivers/adc.c` and `joystick/joystick.c` from that directory. The latter two satisfy the shared board adapter's link dependencies.
- For another board, replace the clock and pin setup with your own. Compile `audio/audio.c` once and include `audio/audio.h`. Reserve Timer2, Timer3 and OC1. The advanced example also needs a wrapping millisecond counter. Keep interrupts enabled.

## Basic example

This speaker check requests a one-second 440 Hz tone. The CPU stays available while Timer3 advances playback. A zero return from the initialization or tone call indicates a setup failure. Check for a 62.5 kHz carrier at pin 16 and the tone after the filter.

```c
#include "board/board.h"
#include "audio/audio.h"

int main(void)
{
    board_clock_init();
    if (!board_audio_pin_init() || !audio_init(BOARD_FCY_HZ))
        return 1;
    if (!audio_play_tone(440, 1000))
        return 2;

    for (;;) { /* Leave interrupts enabled after the tone ends. */ }
}
```

## Advanced example

This sequence exercises all 11 device functions and all eight effects. Each step runs once. Two shots share a step, then the music briefly mutes and resumes. The last cue runs alone. A debugger can distinguish initialization failure (1) from a rejected request (2).

```c
#include "board/board.h"
#include "audio/audio.h"

static bool cue(unsigned step)
{
    switch (step) {
    case 0: return audio_play_tone(440, 250);
    case 1: return audio_play_effect(AUDIO_START);
    case 2: audio_start_music(AUDIO_TRACK_BATTLE); break;
    case 3: return audio_play_effect(AUDIO_SHOT_P1) &&
                   audio_play_effect(AUDIO_SHOT_P2);
    case 4: return audio_play_effect(AUDIO_HIT);
    case 5: return audio_play_effect(AUDIO_EXPLOSION);
    case 6: audio_set_mute(true); break;
    case 7: audio_set_mute(false); break;
    case 8: return audio_play_effect(AUDIO_COUNTDOWN);
    case 9: return audio_play_effect(AUDIO_TIMEOUT);
    case 10:
        audio_stop_music();
        return audio_play_effect(AUDIO_VICTORY);
    }
    return true;
}

int main(void)
{
    uint16_t last;
    unsigned step = 0;

    board_clock_init();
    if (!board_audio_pin_init() || !audio_init(BOARD_FCY_HZ))
        return 1;
    audio_set_master_volume(100);
    audio_set_music_volume(100);
    audio_set_effect_volume(50);
    last = board_millis();

    for (;;) {
        uint16_t now = board_millis();
        /* Unsigned elapsed time tolerates a 16-bit timer rollover. */
        if (step < 11 && (uint16_t)(now - last) >= 750u) {
            last = now;
            if (!cue(step++))
                return 2;
        }
        if (step == 11 && !audio_is_playing()) {
            audio_reset();
            step = 12;  /* End once and stay idle. */
        }
    }
}
```

## Effect selection

| Priority | Effect identifiers |
| --- | --- |
| 4 | `AUDIO_VICTORY`, `AUDIO_TIMEOUT` and the test tone |
| 3 | `AUDIO_START` and `AUDIO_EXPLOSION` |
| 2 | `AUDIO_HIT` and `AUDIO_COUNTDOWN` |
| 1 | `AUDIO_SHOT_P1` and `AUDIO_SHOT_P2` |

The driver tries a free slot first. An incoming effect can replace a busy slot if its priority is at least that of the lower-priority occupant. The first slot wins a tie between occupants. To test rejection, request two priority-4 tones and immediately request a shot. The shot should return false.

In an event-driven application, replace the 750 ms schedule with one call per accepted event. Use [the match loop](../../code/app/main.c) as an example. The [API reference](../api.md#audio) lists argument limits, state changes and return values.
