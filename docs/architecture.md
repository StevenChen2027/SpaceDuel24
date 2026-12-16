# Software Architecture

The paths below are relative to the repository root. This page describes the target layout. The interface names and data types should be agreed in the corresponding headers as each module is implemented.

## 1. Application

| File | What goes here | Interface |
| --- | --- | --- |
| `code/app/main.c` | Program entry point, startup order, and main loop. Read input, update the game, pass events to audio, and pass the current state to the renderer. | Entry point and module calls |
| `code/app/view.c` and `view.h` | Map HP to four hearts and copy up to eight shots per player. Pass each clash and knockout to the renderer once. | `view_begin`, `view_tick` |
| `code/app/game.c` | Match state, player and projectile movement, half-field limits, collisions, countdown, and win or draw rules. Keep rule constants here. | Implements game initialization and updates |
| `code/app/game.h` | Types for player commands, game state used by other modules, and game events. | Initialize or reset a match, update from input and time, and read state and events |

The game advances in 20 ms steps. The foreground loop polls inputs every 5 ms and targets one display frame every 40 ms. The view takes a snapshot before drawing. The renderer services input while comparing 48-pixel chunks, even when no pixels change. The ST7796 driver also services input after each group of up to 192 fill pixels or each sprite scanline. The service can update input, game state and audio while the LCD is selected. It must leave SPI and the LCD pins untouched.

Accepted shots, hits, clashes and countdown changes trigger [audio effects](audio/integration.md). Terminal cues take priority. The one-second restart delay starts when the result becomes visible. A failed input read supplies neutral commands during recalibration. The timer and active projectiles continue to advance.

## 2. Input and output

| File | What goes here | Interface |
| --- | --- | --- |
| `code/joystick/joystick.c` | Startup center calibration, dead zone, sensitivity curve, and button debounce. Keep separate state for each player. | Converts raw ADC values and button samples into player input |
| `code/joystick/joystick.h` | Raw sample and processed input types. | Initialize or calibrate a controller, update from a sample, and return X/Y direction and a fire event |
| `code/display/renderer.c` | Map game coordinates to screen pixels. Draw the sky, scrolling clouds, ships, shots, timer, hearts and energy bars. Finish sparks and explosions before showing the result. | Implements drawing from the current game state |
| `code/display/renderer.h` | Renderer entry points and any data needed by its caller. | Initialize the view and render a game update |
| `code/display/siqi_st7796.c` and `siqi_st7796.h` | Set panel windows, send pixel data and service input during long transfers. | Initialize the panel, fill rectangles and draw sprites |
| `code/display/graphics_assets.h` | Display assets such as sprite bitmaps, character shapes, and color definitions. | Asset data for display code |
| `code/audio/audio.c` | Note sequences, sound selection, playback timing, and OC/PWM control while audio is its only user. | Implements background music and sound effects |
| `code/audio/audio.h` | Audio event types and public functions. | Initialize audio and request cues in foreground. Timer3 advances playback. |

## 3. PIC24 drivers

| File | What goes here | Interface |
| --- | --- | --- |
| `code/drivers/adc.c` and `adc.h` | ADC peripheral setup, channel selection, and sample reads. | Initialize the ADC and return raw readings for a requested channel |
| `code/drivers/siqi_spi.c` and `siqi_spi.h` | SPI peripheral setup and transfers. | Initialize the bus and send bytes or a block of data |

### Driver Layer Design Rules & Contracts

1. **Strict Hardware Abstraction (Zero Game Logic)**:
   - Drivers must remain 100% reusable and decoupled from game mechanics.
   - `adc.c` strictly samples analog channels and returns raw 10-bit integer readings (`0` to `1023`). Do not place joystick deadzone filters, sensitivity scaling, or center calibration logic here (handled exclusively by `code/joystick/joystick.c`).
   - `siqi_spi.c` strictly manages the SPI bus state, clock timing, and byte/buffer transmissions. Do not embed display-specific command sequences, font data, or framebuffer logic here.

2. **Downstream-Only Dependency**:
   - Driver implementations (`.c`) may only `#include` their matching public header (`adc.h`, `siqi_spi.h`), `"board/pinmap.h"`, toolchain headers (`<xc.h>`), and standard C library headers (`<stdint.h>`, `<stdbool.h>`).
   - Drivers must **never** `#include` subsystem headers (`joystick.h`, `renderer.h`, `audio.h`) or application headers (`game.h`).

3. **Subsystem Ownership**:
   - **`code/drivers/adc.*`**: Owned and consumed by the **Joystick Subsystem** (`code/joystick/joystick.c`) for polling analog joystick axes.
   - **`code/drivers/siqi_spi.*`**: Owned and consumed by the **Display Subsystem** (`code/display/siqi_st7796.c`) for driving the ST7796 SPI graphics panel.
   - *Note on Audio*: Audio tone generation utilizes the PIC24 Output Compare peripheral (OC1 via Timer2 PWM per `docs/resources.md`) and is encapsulated directly within `code/audio/audio.c` without requiring a standalone driver file.

## 4. Board setup

| File | What goes here | Interface |
| --- | --- | --- |
| `code/board/pinmap.h` | Named pins, ADC channels, and peripheral assignments for this board. | Shared pin and channel definitions |
| `code/board/board.c` and `board.h` | Startup clock, GPIO directions, analog and digital pin modes, PPS setup, and the shared time base. | Board initialization and a way to read elapsed time |
| `code/board/config_bits.c` | PIC24 configuration pragmas, defined in one place. | Build-time chip settings |

Keep the shared pin, timer, and interrupt assignments in [Hardware Resources](resources.md).

## Interface agreements

| Connection | Agree on before connecting the modules |
| --- | --- |
| Joystick → game | X/Y range, center value, positive directions, and player numbering. A fire event should represent one debounced press. |
| Game → renderer | Logical field size, coordinate origin, player numbering, and which state fields the renderer reads. |
| Game → audio | Event meanings, including shot, hit, and timeout. Decide how audio handles simultaneous requests. |
| Board time → game and audio | Timer1 supplies gameplay milliseconds. Timer3 renders each audio sample independently. |

Put public declarations in the module header and keep internal helpers in the source file. Write the agreed ranges, units, and event behavior next to the declarations so callers can use them directly.

## Development guides

See the [SpaceDuel24 Wiki](https://github.com/humgzan/SpaceDuel24/wiki) for setup, team workflow, and MPLAB X instructions. Keep module responsibilities and interface agreements in this document.
