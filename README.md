# Space Duel 24

**[Siqi Chen](https://github.com/StevenChen2027) · Display driver and graphics rendering**  
University of Minnesota · EE 2361 · Four-person embedded systems project

**[Renderer source](code/display/renderer.c#L196-L242) · [Measured results](#what-does-one-move-cost) · [Test code](display_benchmark.c) · [Team contribution record](docs/contributions.md#L20)**

Two players face each other across one LCD. Each steers with a joystick and presses the shaft to fire. Four hits end a match. If both ships survive for 30 seconds, the screen fills with fireworks.

[My display contribution](https://github.com/humgzan/SpaceDuel24/pull/10) · [Integrated firmware](code) · [Hardware testing](docs/validation/tex/Validation.pdf)

![Two players using the joystick controls on our breadboard prototype](docs/play.jpg)

## My display work in three commits

| Engineering problem | Evidence in this repository |
| --- | --- |
| A 300 KiB framebuffer would exceed the PIC24’s 8 KiB RAM. | [Display integration](https://github.com/StevenChen2027/SpaceDuel24/commit/a588825ac5059a8377c0d7517a18309c1bfc7953) · [Compare and write changed pixels](code/display/renderer.c#L196-L242) |
| A live shot could occupy slot eight while earlier slots were empty. | [Eight-slot fix and tests](https://github.com/StevenChen2027/SpaceDuel24/commit/010ff0f5a9a1ecca1c3333e8e39076a79e25bebf) · [Regression test](tests/display/renderer_slots.c#L65-L90) |
| The A and C in PEACE touched, and fireworks could overwrite the letters. | [Rotation and spacing fix](https://github.com/StevenChen2027/SpaceDuel24/commit/f7b7c5520120677d4f0e4cb0c2a4e28254ffe88c) · [Ten animation updates checked](tests/display/renderer_slots.c#L91-L116) |

## What does one move cost?

Moving the bottom ship one pixel right and one pixel up changed **386 pixels**. The renderer requested **772 bytes** of RGB565 pixel data across 209 rectangles. A complete 320 × 480 screen would require 307,200 pixel bytes. The 209 windows also carry command overhead, so the byte comparison alone cannot predict frame rate.

| Controlled update | Pixel bytes | LCD rectangles |
| --- | ---: | ---: |
| Repeat the identical frame | 0 | 0 |
| Move one ship from (130, 340) to (131, 339) | 772 | 209 |
| Add eight shots per player at once | 2,048 | 128 |

The [host benchmark](display_benchmark.c) runs the game renderer with a simulated LCD. The background stays fixed during each update. Both reversing the move and removing all shots restored all 153,600 pixels without clearing the screen. The test passed with three backgrounds and both health displays.

<details>
<summary>Reproduce the measurements with a C99 compiler</summary>

```sh
git clone --branch portfolio https://github.com/StevenChen2027/SpaceDuel24.git
cd SpaceDuel24
cc -std=c99 -Wall -Wextra -Werror code/display/renderer.c display_benchmark.c -o display_bench
./display_bench
```

The default build uses clouds and hearts. Add `-DRENDERER_ENABLE_CLOUDS=0` for solid sky or `-DRENDERER_WHITE_BACKGROUND=1` for white. Add `-DRENDERER_HP_BAR=1` to test a bar with any background. This AI-assisted benchmark was added after the course. Its screen arrays live on the host computer. For the team’s physical board checks, see the [validation report](docs/validation/tex/Validation.pdf).

</details>

## How I fit a 320 × 480 game into 8 KiB of RAM

A full RGB565 frame takes **300 KiB** (320 × 480 × 2 bytes), or 37.5 times the RAM on our PIC24FJ64GA002. I used the ST7796S controller’s own display memory to keep the image on screen. The PIC24 tracks the previous and current scene.

Consider a ship flying across a cloud. Painting the old ship’s rectangle blue would erase part of the cloud and could wipe out a nearby shot. My renderer rebuilds the affected area from the objects in each scene, one short row at a time.

- **Compare.** Two 48-pixel RGB565 buffers use **192 bytes** together. They hold the old and new colors for a section of a row.
- **Transfer.** The renderer skips identical pixels and groups adjacent changes of the same color into one SPI write window.
- **Restore.** As the ship moves, the cloud reappears and any active shot stays visible. The renderer tracks eight shot slots per player, including gaps in the slot list.

The tradeoff is CPU time. Comparing pixels costs work on the PIC24, and large changes still take time to transmit over synchronous SPI.

| Live match | Timeout |
| :---: | :---: |
| ![Shots crossing a scrolling sky on the ST7796S display](docs/battle.jpg) | ![PEACE with fireworks on the physical display](docs/draw.jpg) |

## Designing for opposite seats

I rotated the upper player’s result by 180° so each player reads their own outcome upright. For a draw, I turned PEACE sideways and moved the fireworks away from the letters so each animation update leaves the word intact. [See the rotation and spacing fix](https://github.com/humgzan/SpaceDuel24/commit/f7b7c5520120677d4f0e4cb0c2a4e28254ffe88c).

<p align="center">
  <img src="docs/p1.jpg" width="31%" alt="Bottom player wins, upper player loses">
  <img src="docs/p2.jpg" width="31%" alt="Upper player wins, bottom player loses">
</p>

## Code walkthrough

| Implementation | What to look for |
| --- | --- |
| [Renderer](code/display/renderer.c) | How `commit_scene()` merges affected regions and compares the old and new pixels. |
| [Game-facing API](code/display/renderer.h) | How `Renderer_DrawFrame()` accepts a snapshot of both players and their shots. |
| [LCD driver](code/display/st7796.c) | How `Siqi_ST7796_FillRect()` writes a rectangular region. Another project can reuse it for a battery gauge without bringing in the game. |
| [Hardware guide](docs/hardware/tex/Hardware.pdf) | Board connections, LCD wiring and the assembled prototype. |

## What we verified

Our team recorded **10 passing board checks**, including simultaneous movement and firing, shot cancellation, both winners, timeout and restart. The XC16 v2.10 production build used **18,642 bytes of program memory** and **1,516 bytes of static data** for the integrated game. The 192-byte figure above covers only the two temporary comparison buffers.

[Validation report](docs/validation/tex/Validation.pdf) · [Build and test instructions](docs/testing.md) · [Team README](TEAM_README.md) · [Integrated release review](https://github.com/humgzan/SpaceDuel24/pull/14)

## Team and references

I led the display work. Jason handled game logic and the application, Puze handled joystick input, and Justin handled audio and initial integration. The [team repository](https://github.com/humgzan/SpaceDuel24) records our collaboration and [AI-assisted implementation](docs/contributions.md).

I used this hardware reference for the display interface. [4.0-inch SPI Module MSP4020 & MSP4021 User Manual, pp. 4–5](https://www.lcdwiki.com/res/MSP4021/4.0inch_SPI_Module_MSP4020%26MSP4021_User_Manual_EN.pdf).
