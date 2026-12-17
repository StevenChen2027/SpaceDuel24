/**
 * @file game.h
 * @brief Hardware-independent rules and state for one SpaceDuel24 match.
 *
 * @details Defines player commands, object pools and the public match API.
 * P1 uses index 0 at the bottom and P2 uses index 1 at the top.
 * Screen coordinates increase to the right and down from the top left.
 *
 * @note AI-assisted. See docs/contributions.md.
 */
#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <stdbool.h>

/** @name Round timing and combat rules
 *  @{
 */
#define ROUND_MS 30000u /**< Round duration in ms. Keep below the 65536 ms tick period. */
#define STEP_MS 20u     /**< Minimum interval between game steps in ms. */
#define COST 25         /**< Energy spent per accepted shot. Rejected shots cost nothing. */
#define DAMAGE 25       /**< HP lost per hit. The HUD maps each hit to one of four hearts. */
#define REGEN 1         /**< Energy restored per executed step after firing, capped at 100. */
/** @} */

/** @name Object capacity and geometry
 *  @{
 */
#define SHOTS 8 /**< Shot slots per player and capacity of the shared impact ring. */
#define SHIP 48 /**< Side length of the square ship hitbox in pixels. */
#define SIZE 8  /**< Side length of the square projectile in pixels. */
#define SPEED 6 /**< Projectile travel in pixels per step, checked one pixel at a time. */
/** @} */

/** @brief Outcome of the current round. */
typedef enum
{
    PLAY,   /**< The match accepts updates. */
    P1_WIN, /**< Only the bottom ship survived. */
    P2_WIN, /**< Only the top ship survived. */
    PEACE   /**< Time expired or both ships were destroyed together. */
} Result;

/**
 * @brief Stores the current state of one player.
 *
 * The position identifies the top-left corner of the ship.
 */
typedef struct
{
    int x;      /**< Horizontal position in pixels. */
    int y;      /**< Vertical position in pixels. */

    int hp;     /**< Remaining health, 0 to 100. */
    int energy; /**< Available firing energy, 0 to 100. */
} Player;

/** @brief One reusable projectile slot. Ignore coordinates when inactive. */
typedef struct
{
    int x;       /**< Left edge in pixels. */
    int y;       /**< Top edge in pixels. */
    bool active; /**< True while the shot participates in collision checks. */
} Bullet;

/** @brief Impact center. The renderer controls animation duration. */
typedef struct
{
    int x; /**< Horizontal center in pixels. */
    int y; /**< Vertical center in pixels. */
} Spark;

/** @brief Commands for one player, retained until the next game step. */
typedef struct
{
    int x;     /**< Horizontal command, -100 left to +100 right. */
    int y;     /**< Vertical command, -100 up to +100 down. */
    bool fire; /**< One pending request, independent of the held button level. */
} Input;

/**
 * @brief Caller-owned state and cumulative event counts for one round.
 *
 * Audio and display consumers track the counters independently.
 * Reading an event in one module does not remove it from the other.
 */
typedef struct
{
    Player p[2];          /**< Bottom and top ships in player-index order. */
    Bullet b[2][SHOTS];   /**< Per-player pools. Active slots can have gaps. */
    Spark spark[SHOTS];   /**< Latest impacts. Next write uses clashes modulo SHOTS. */
    Result result;        /**< Current match outcome. */

    uint16_t start;       /**< Round start tick in ms. */
    uint16_t last;        /**< Most recent step tick in ms, initially equal to start. */
    uint16_t seconds;     /**< Remaining whole seconds rounded up for the HUD. */

    unsigned accepted[2]; /**< Successful shots by each player. */
    unsigned hits[2];     /**< Hits inflicted by each player. */
    unsigned clashes;     /**< Number of opposing shot pairs canceled. */
} Game;

/**
 * @brief Start a round or reset an existing one.
 * @param[out] g Writable match storage. All previous state is discarded.
 * @param[in] now Current wrapping 16-bit board tick in milliseconds.
 */
void game_init(Game *g, uint16_t now);

/**
 * @brief Check the deadline and advance at most one game step.
 * @param[in,out] g Match previously initialized by game_init().
 * @param[in] now Current tick in ms from the same clock used at initialization.
 * @param[in,out] in Two writable commands in P1, P2 order.
 *
 * @details Call from the foreground. Timeout takes precedence over movement.
 * A step clears both fire flags even when energy or shot capacity is insufficient.
 * Calls before the next step leave the flags pending. Late calls skip missed steps.
 * A finished round remains unchanged until game_init() is called.
 */
void game_update(Game *g, uint16_t now, Input in[2]);

#endif
