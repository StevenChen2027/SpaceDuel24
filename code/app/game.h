/* SpaceDuel24 | game.h | AI-assisted. See docs/contributions.md. */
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

/* PEACE includes both timeout and simultaneous elimination. */
typedef enum
{
    PLAY,
    P1_WIN,
    P2_WIN,
    PEACE
} Result;
/* Ship origin in pixels. Health and energy range from 0 to 100. */
typedef struct
{
    int x, y, hp, energy;
} Player;
/* Inactive slots are reusable. Never assume the active shots are contiguous. */
typedef struct
{
    int x, y;
    bool active;
} Bullet;
/* Impact center. Only the renderer owns animation time. */
typedef struct
{
    int x, y;
} Spark;

/* Latch a press until the next game step. Axes use signed percentages. */
typedef struct
{
    int x, y;
    bool fire;
} Input;

/* Event totals allow audio and video to observe the same event independently. */
typedef struct
{
    Player p[2];
    Bullet b[2][SHOTS];
    /* Ring of the most recent clashes, indexed by clashes modulo SHOTS. */
    Spark spark[SHOTS];
    Result result;
    uint16_t start, last, seconds;
    unsigned accepted[2], hits[2], clashes;
} Game;
/* P1 = 0 (bottom), P2 = 1 (top). Coordinates are top-left pixels.
 * Start a fresh round using the board's wrapping millisecond clock. */
void game_init(Game *g, uint16_t now);
/* Axes range from -100 to 100. Each step clears the fire request,
 * even when energy or projectile space is unavailable. Call in foreground. */
void game_update(Game *g, uint16_t now, Input in[2]);
#endif
