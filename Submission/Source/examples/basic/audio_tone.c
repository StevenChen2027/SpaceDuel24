/**
 * @file audio_tone.c
 * @brief Play 440 Hz for one second, then leave the output silent.
 * @author Justin Xu
 * @date 2026-12-18
 *
 * EE 2361, Fall 2026, Final Project
 * OpenAI Codex assisted with the example and comments.
 */

#include "../audio_example.h"


/* Inspect this flag in the debugger if the speaker stays silent. */
volatile bool tone_started;


/* Reset the board to repeat the tone. Timer3 handles playback. */
int main(void)
{
    tone_started = audio_example_init() && audio_play_tone(440u, 1000u);

    for (;;) {
        /* Keep the timers running after the request returns. */
    }
}
