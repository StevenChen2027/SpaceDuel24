#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#include <stdbool.h>
#define ROUND_MS 30000u
#define STEP_MS 20u
#define COST 25
#define DAMAGE 25
#define REGEN 1
#define SHOTS 8
#define SHIP 48
#define SIZE 8
#define SPEED 6
/* PEACE covers a timeout and a double knockout, regardless of remaining HP. */
typedef enum { PLAY, P1_WIN, P2_WIN, PEACE } Result;
typedef struct { int x,y,hp,energy; } Player;
typedef struct { int x,y; bool active; } Bullet;
typedef struct { int x,y; uint8_t frames; } Spark;
/* The caller holds a press until a game step consumes it. A single press
 * can request at most one shot, even when rendering delays the next step. */
typedef struct { int x,y; bool fire; } Input;
typedef struct {
    Player p[2];
    Bullet b[2][SHOTS];
    Spark spark[SHOTS];
    Result result;
    uint16_t start, last, seconds;
    /* Per-round counters let audio and the renderer detect new events
     * independently. Neither consumer removes events from the other. */
    unsigned accepted[2], hits[2], clashes;
} Game;
/* P1 = 0 (bottom), P2 = 1 (top). Coordinates are top-left pixels.
 * Start a fresh round using the board's wrapping millisecond clock. */
void game_init(Game *g, uint16_t now);
/* Axes range from -100 to 100. Each step clears the fire request,
 * even when energy or projectile space is unavailable. Call in foreground. */
void game_update(Game *g, uint16_t now, Input in[2]);
#endif
