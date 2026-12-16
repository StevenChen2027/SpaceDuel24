#ifndef SPACE_DUEL_RENDERER_H
#define SPACE_DUEL_RENDERER_H
#include <stdint.h>
/* This API owns graphics ONLY; Jason owns game state, damage and timing. */
#define RENDERER_PLAYER1 1u
#define RENDERER_PLAYER2 2u
#define RENDERER_MAX_HEARTS 3u
/* Screen is 320x480 portrait; P2 top, P1 bottom. */
void Renderer_Init(void);
void Renderer_SetHearts(uint8_t player, uint8_t remaining); /* 0..3 */
void Renderer_SetEnergy(uint8_t player, uint8_t energy);  /* 0..100 */
void Renderer_SetTimer(uint8_t seconds); /* 0..99; P2 rotated 180 */
void Renderer_DrawShip(uint8_t player,uint16_t x,uint16_t y);
void Renderer_DrawBullet(uint8_t player,uint16_t x,uint16_t y);
void Renderer_ClearBullet(uint16_t x,uint16_t y);

/* Direct mode: blank background, no overlapping objects. Top-left pixels. */
void Renderer_ClearShip(uint16_t x, uint16_t y);
void Renderer_MoveShip(uint8_t player, uint16_t old_x, uint16_t old_y,
                       uint16_t new_x, uint16_t new_y);

#define RENDERER_SHOTS 4u
typedef struct {
    int16_t x, y;
    uint8_t active;
} RendererShot;

typedef struct {
    int16_t x, y;
    uint8_t hearts, energy;
    RendererShot shots[RENDERER_SHOTS];
} RendererPlayer;

typedef struct {
    RendererPlayer players[2]; /* index 0 = P1, index 1 = P2 */
    uint8_t seconds;
} RendererFrame;

/* Frame mode: call Init once per round, then submit complete frames.
 * Do not mix direct object drawing with frame mode. Shots must fit
 * x=14..294, y=20..452. Ships x=14..254, P1 y=240..412,
 * P2 y=20..192. Out-of-field objects are hidden. Zero hearts hides a ship.
 * Use stable shot indices. No LCD calls in interrupts. */
void Renderer_DrawFrame(const RendererFrame *frame);

typedef enum {
    RENDERER_DRAW = 0, RENDERER_P1_WIN = 1, RENDERER_P2_WIN = 2
} RendererResult;
/* Draw once after the final frame. Call Init before the next match. */
void Renderer_ShowResult(RendererResult result);
/* Optional: elapsed milliseconds since result. Call from main loop. */
void Renderer_UpdateResult(uint32_t elapsed_ms);
#endif
