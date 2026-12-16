/* Convert one game state to a stable frame before starting any SPI writes.
 * The foreground service hook may advance the live match while we draw. */
#include "view.h"
#include "../display/renderer.h"

#define FRAME_MS 40u
#define DESTRUCTION_MS 60u
#if SHIP != 48 || SIZE != 8 || SHOTS != RENDERER_SHOTS
#error Keep the game and renderer dimensions in sync.
#endif

static RendererFrame frame;
static RendererResult winner;
static uint16_t last_frame;
static uint32_t elapsed;
static uint8_t phase;
static bool painted;
static enum { ARENA, DESTRUCTION, CELEBRATION } scene;

void view_begin(void)
{
    Renderer_ResetRound();
    painted = false;
    scene = ARENA;
}

static void snapshot(const Game *game)
{
    unsigned i, j;
    frame.use_hp = 1;
    frame.seconds = (uint8_t)game->seconds;
    for (i=0; i<2; ++i) {
        RendererPlayer *p = &frame.players[i];
        p->x = game->p[i].x;
        p->y = game->p[i].y;
        p->hp = (uint8_t)game->p[i].hp;
        p->energy = (uint8_t)game->p[i].energy;
        for (j=0; j<SHOTS; ++j) {
            const Bullet *b = &game->b[i][j];
            p->shots[j].x = b->x;
            p->shots[j].y = b->y;
            p->shots[j].active = game->result == PLAY && b->active;
        }
    }
    for (j=0; j<SHOTS; ++j) {
        const Spark *s = &game->spark[j];
        frame.sparks[j].x = s->x;
        frame.sparks[j].y = s->y;
        frame.sparks[j].frames = game->result == PLAY ? s->frames : 0;
    }
}

/* A timeout with two survivors goes directly to the result screen. */
static void finish_frame(void)
{
    unsigned i;
    for (i=0; i<2; ++i) {
        const RendererPlayer *p = &frame.players[i];
        if (!p->hp) Renderer_Destroy(p->x, p->y, phase);
    }
    if (phase < 5u) {
        ++phase;
        return;
    }
    Renderer_ShowResult(winner);
    elapsed = 0;
    scene = CELEBRATION;
}

bool view_tick(const Game *live, uint16_t now)
{
    uint16_t age = (uint16_t)(now - last_frame);
    if (scene == ARENA) {
        Result result = live->result;
        if (painted && age < FRAME_MS && result == PLAY) return false;
        last_frame = now;
        snapshot(live);
        Renderer_DrawFrame(&frame);
        painted = true;
        if (result == PLAY) return false;
        winner = result == P1_WIN ? RENDERER_P1_WIN :
                 result == P2_WIN ? RENDERER_P2_WIN : RENDERER_DRAW;
        scene = DESTRUCTION;
        phase = (frame.players[0].hp && frame.players[1].hp) ? 5u : 0u;
        finish_frame();
    } else if (scene == DESTRUCTION && age >= DESTRUCTION_MS) {
        last_frame = now;
        finish_frame();
    } else if (scene == CELEBRATION && age >= FRAME_MS) {
        /* Accumulate wrapping 16-bit deltas for the renderer's 32-bit clock. */
        last_frame = now;
        elapsed += age;
        Renderer_UpdateResult(elapsed);
    }
    return scene == CELEBRATION;
}
