/**
 * @file game.c
 * @brief Match rules, movement and collision detection.
 *
 * @details Implements a 30-second match without direct peripheral access.
 * Resolve projectile collisions before damage and evaluate both players
 * before choosing a winner.
 *
 * @note Developed with OpenAI Codex assistance. See docs/contributions.md.
 */
#include "game.h"
#include <string.h>

void game_init(Game *g, uint16_t now)
{
    int i;
    memset(g, 0, sizeof(*g));
    g->start = g->last = now;
    g->seconds = ROUND_MS / 1000u;
    for (i = 0; i < 2; i++)
    {
        g->p[i].x = 136;
        g->p[i].y = i == 0 ? 380 : 52;
        g->p[i].hp = g->p[i].energy = 100;
    }
}

/**
 * @brief Clamp an integer to inclusive bounds.
 * @param n Candidate value.
 * @param low Minimum allowed value.
 * @param high Maximum allowed value.
 * @return The bounded value.
 */
static int limit(int n, int low, int high)
{
    if (n < low)
        return low;
    if (n > high)
        return high;
    return n;
}

/**
 * @brief Try to allocate a projectile at the ship nose.
 * @param[in,out] g Active match. Charge energy only after a slot is found.
 * @param[in] i Shooter index, 0 or 1.
 */
static void fire(Game *g, int i)
{
    Player *p = &g->p[i];
    int k;
    if (p->energy < COST)
        return;
    for (k = 0; k < SHOTS; k++)
    {
        Bullet *b = &g->b[i][k];
        if (b->active)
            continue;
        b->x = p->x + (SHIP - SIZE) / 2;
        b->y = i == 0 ? p->y - SIZE : p->y + SHIP;
        b->active = true;
        p->energy -= COST;
        g->accepted[i]++;
        return;
    }
}

/**
 * @brief Resolve projectile pairs before checking hits on ships.
 * @param[in,out] g Match containing the current projectile positions.
 * @details Check both ships before declaring a winner so simultaneous lethal
 * hits produce a draw.
 */
static void collide(Game *g)
{
    int i, j;
    for (i = 0; i < SHOTS; i++)
    {
        Bullet *a = &g->b[0][i];
        if (!a->active)
            continue;
        for (j = 0; j < SHOTS; j++)
        {
            Bullet *b = &g->b[1][j];
            if (!b->active)
                continue;
            if (a->x < b->x + SIZE && b->x < a->x + SIZE && a->y < b->y + SIZE &&
                b->y < a->y + SIZE)
            {
                Spark *s = &g->spark[g->clashes % SHOTS];
                s->x = (a->x + b->x + SIZE) / 2;
                s->y = (a->y + b->y + SIZE) / 2;
                g->clashes++;
                a->active = b->active = false;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++)
    {
        Player *target = &g->p[1 - i];
        for (j = 0; j < SHOTS; j++)
        {
            Bullet *b = &g->b[i][j];
            if (!b->active)
                continue;
            if (b->x < target->x + SHIP && target->x < b->x + SIZE && b->y < target->y + SHIP &&
                target->y < b->y + SIZE)
            {
                b->active = false;
                target->hp = limit(target->hp - DAMAGE, 0, 100);
                g->hits[i]++;
            }
        }
    }
    /* Both ships may have received lethal hits on this same substep. */
    if (!g->p[0].hp && !g->p[1].hp)
        g->result = PEACE;
    else if (!g->p[0].hp)
        g->result = P2_WIN;
    else if (!g->p[1].hp)
        g->result = P1_WIN;
}

/**
 * @brief Apply one movement, firing and regeneration step.
 * @param[in,out] g Active match.
 * @param[in,out] in Two player commands. Each fire request is consumed once.
 * @details Check collisions at spawn and after every pixel of projectile travel.
 */
static void step(Game *g, Input in[2])
{
    int i, k, d;
    for (i = 0; i < 2; i++)
    {
        Player *p = &g->p[i];
        int top = i == 0 ? 240 : 28;
        int bottom = i == 0 ? 452 : 240;
        p->x = limit(p->x + in[i].x * 4 / 100, 24, 296 - SHIP);
        p->y = limit(p->y + in[i].y * 4 / 100, top, bottom - SHIP);
        if (in[i].fire)
            fire(g, i);
        in[i].fire = false;
        p->energy = limit(p->energy + REGEN, 0, 100);
    }
    collide(g);
    for (d = 0; d < SPEED && g->result == PLAY; d++)
    {
        for (i = 0; i < 2; i++)
        {
            for (k = 0; k < SHOTS; k++)
            {
                Bullet *b = &g->b[i][k];
                if (!b->active)
                    continue;
                b->y += i == 0 ? -1 : 1;
                if (b->y < 28 || b->y + SIZE > 452)
                    b->active = false;
            }
        }
        collide(g);
    }
}

void game_update(Game *g, uint16_t now, Input in[2])
{
    uint16_t elapsed = (uint16_t)(now - g->start);
    if (g->result != PLAY)
        return;
    if (elapsed >= ROUND_MS)
    {
        g->seconds = 0;
        g->result = PEACE;
        return;
    }
    /* Round up so the last fraction of a second still displays 01. */
    g->seconds = (ROUND_MS - elapsed + 999u) / 1000u;
    /* Advance at most once per call. Late frames skip missed movement. The clock never depends
     * on frame count. */
    if ((uint16_t)(now - g->last) >= STEP_MS)
    {
        g->last = now;
        step(g, in);
    }
}
