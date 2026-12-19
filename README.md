# Space Duel 24

**[Siqi Chen](https://github.com/StevenChen2027) · Display driver and graphics rendering**  
University of Minnesota · EE 2361 · Four-person embedded systems project

Two players face each other across one LCD. Each steers with a joystick and presses the shaft to fire. Four hits end a match. If both ships survive for 30 seconds, the screen fills with fireworks.

[My display contribution](https://github.com/humgzan/SpaceDuel24/pull/10) · [Integrated firmware](code) · [Hardware testing](docs/validation/tex/Validation.pdf)

![Two players using the joystick controls on our breadboard prototype](docs/play.jpg)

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
