#ifndef SPACE_DUEL_RENDERER_H
#define SPACE_DUEL_RENDERER_H
#include <stdint.h>
/* This API owns graphics ONLY; Jason owns game state, damage and timing. */
#define RENDERER_PLAYER1 1u
#define RENDERER_PLAYER2 2u
#define RENDERER_MAX_HEARTS 3u
/* Screen is 320x480 portrait; P2 top, P1 bottom. */
void Renderer_Init(void);
void Renderer_SetHP(uint8_t player, uint8_t percent);
void Renderer_Destroy(uint16_t x, uint16_t y, uint8_t phase); /* 0..5 */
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

#define RENDERER_SHOTS 8u
typedef struct {
    int16_t x, y;
    uint8_t active;
} RendererShot;

typedef struct {
    int16_t x, y;
    uint8_t hearts, energy;
    RendererShot shots[RENDERER_SHOTS];
    uint8_t hp;
} RendererPlayer;

typedef struct {
    int16_t x, y; /* Center of the flash, in pixels. */
    uint8_t frames;
} RendererSpark;

typedef struct {
    RendererPlayer players[2]; /* index 0 = P1, index 1 = P2 */
    uint8_t seconds;
    uint8_t use_hp; /* 1 for percentages, 0 for the three-heart demo. */
    RendererSpark sparks[RENDERER_SHOTS];
} RendererFrame;

/* Frame mode: zero-initialize frames, then submit complete snapshots.
 * Do not mix direct object drawing with frame mode. Shots must fit
 * x=14..294, y=20..452. Ships x=14..254, P1 y=240..412,
 * P2 y=20..192. Out-of-field objects are hidden. Zero HP or hearts hides a ship.
 * Use stable shot indices. No LCD calls in interrupts. */
void Renderer_DrawFrame(const RendererFrame *frame);

typedef enum {
    RENDERER_DRAW = 0, RENDERER_P1_WIN = 1, RENDERER_P2_WIN = 2
} RendererResult;
/* Clear a finished match before the first frame of the next one. */
void Renderer_ResetRound(void);
/* Draw once after the final frame. */
void Renderer_ShowResult(RendererResult result);
/* Optional: elapsed milliseconds since result. Call from main loop. */
void Renderer_UpdateResult(uint32_t elapsed_ms);
#endif
