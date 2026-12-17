/* SpaceDuel24 | view.h | AI-assisted. See docs/contributions.md. */
#ifndef SPACE_DUEL_VIEW_H
#define SPACE_DUEL_VIEW_H
#include "game.h"

/* Foreground presentation. Game state is copied before drawing because
 * the renderer may interleave input servicing between SPI transactions. */

/* Call after renderer initialization and before starting the match clock.
 * A rematch may clear the entire panel before this call returns. */
void view_begin(void);

/* Pass the live match and the wrapping board tick in milliseconds. Returns
 * true only after the result is visible, including any deferred animation. */
bool view_tick(const Game *live, uint16_t now);
#endif
