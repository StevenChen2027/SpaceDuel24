#ifndef SPACE_DUEL_RENDERER_H
#define SPACE_DUEL_RENDERER_H
#include <stdint.h>

#define RENDERER_SKY_RGB565 0xAEDFu /* light blue */
#define RENDERER_PLAYER1 1u
#define RENDERER_PLAYER2 2u
#define RENDERER_MAX_HEARTS 4u
#define RENDERER_SHOTS 8u /* Copy every app slot, including inactive gaps. */

/* Set consistently for all translation units. White overrides clouds. */
#ifndef RENDERER_ENABLE_CLOUDS
#define RENDERER_ENABLE_CLOUDS 1
#endif
#ifndef RENDERER_WHITE_BACKGROUND
#define RENDERER_WHITE_BACKGROUND 0
#endif
#ifndef RENDERER_HP_BAR
#define RENDERER_HP_BAR 0   /* 0: four hearts, 1: 8x190 red bar */
#endif

/* All calls from main, never an ISR. SPI transfers are synchronous.
 * Origin top left, x right, y down. Objects use their top-left pixel.
 * Playfield x=14..301, y=20..459. 48x48 ships: x=14..254,
 * P1 bottom y=240..412, P2 top y=20..192. 8x8 shots: x=14..294,
 * y=20..452. Out-of-bounds frame objects are hidden.
 * Direct API player IDs are 1/2. Frame indices are 0/1 like joystick.
 * Convert index once in app: index == 0 ? RENDERER_PLAYER1 : RENDERER_PLAYER2.
 */
typedef struct { int16_t x, y; uint8_t active; } RendererShot;
typedef struct {
    int16_t x, y;
    uint8_t hearts, energy;  /* 4/3/2/1/0 hearts = 100/75/50/25/0 HP */
    RendererShot shots[RENDERER_SHOTS];
} RendererPlayer;
typedef struct {
    RendererPlayer players[2];
    uint8_t seconds;
} RendererFrame;
typedef enum {
    RENDERER_DRAW=0, RENDERER_P1_WIN=1, RENDERER_P2_WIN=2
} RendererResult;

void Renderer_Init(void); /* after LCD init, once per match */
/* Call in main loop during play with milliseconds since start of round.
 * The background starts at t=0 in Init and stops on ShowResult. */
void Renderer_UpdateBackground(uint32_t round_ms);
void Renderer_SetHP(uint8_t player, uint8_t percent); /* HUD only, 0..100 */
void Renderer_SetHearts(uint8_t player, uint8_t remaining);
void Renderer_SetEnergy(uint8_t player, uint8_t energy);
void Renderer_SetTimer(uint8_t seconds);
void Renderer_DrawFrame(const RendererFrame *frame); /* complete state, zero hearts hides ship */
void Renderer_DrawShip(uint8_t player, uint16_t x, uint16_t y);
void Renderer_ClearShip(uint16_t x, uint16_t y);
void Renderer_MoveShip(uint8_t player, uint16_t old_x, uint16_t old_y,
                       uint16_t new_x, uint16_t new_y);
void Renderer_DrawBullet(uint8_t player, uint16_t x, uint16_t y);
void Renderer_ClearBullet(uint16_t x, uint16_t y); /* removes shots at this origin */

/* Use one monotonic millisecond clock, including across uint32_t wrap.
 * Submit the hit frame first. SpawnSpark takes center; DestroyShip takes
 * last ship top-left. Keep the destroyed player at zero hearts in frames.
 * Call UpdateEffects every loop. Effects expire in 160/360 ms.
 * ShowResult waits for active effects while UpdateEffects continues. */
void Renderer_SpawnSpark(int16_t cx, int16_t cy, uint32_t now_ms);
void Renderer_DestroyShip(uint8_t player, uint16_t x, uint16_t y, uint32_t now_ms);
void Renderer_UpdateEffects(uint32_t now_ms);
void Renderer_ShowResult(RendererResult result);
uint8_t Renderer_ResultVisible(void);
void Renderer_UpdateResult(uint32_t elapsed_ms); /* since result request */
#endif
