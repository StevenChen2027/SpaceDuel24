#ifndef SPACE_DUEL_VIEW_H
#define SPACE_DUEL_VIEW_H
#include "game.h"

/* Foreground presentation. Game state is copied before drawing because
 * the renderer may interleave input servicing between SPI transactions. */
void view_begin(void);
bool view_tick(const Game *live, uint16_t now);
#endif
