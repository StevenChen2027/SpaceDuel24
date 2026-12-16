/* SpaceDuel24 foreground loop. Input and match logic only.
 * Requires FRCPLL configuration. Display and audio integration is pending.
 * Developed with OpenAI Codex assistance. */
#include "game.h"
#include "../board/board.h"

static JoystickState sticks;
static JoystickConfig config;
static JoystickPlayerInput sample[2];
static Input input[2];
Game match;

int main(void)
{
    uint16_t now, lastPoll, i;
    bool initialized = false;
    bool playing = false;

    board_clock_init();
    joystick_default_config(&config);
    lastPoll = board_millis();

    while (1) {
        now = board_millis();
        if ((uint16_t)(now - lastPoll) < BOARD_INPUT_POLL_MS)
            continue;
        lastPoll = now;

        if (playing && match.result != PLAY) continue;
        if (!initialized) {
            initialized = board_inputs_init(&sticks, &config, BOARD_FCY_HZ, now);
            if (playing) game_update(&match, now, input);
            continue;
        }

        if (!board_inputs_poll(&sticks, now) ||
            !joystick_get_player(&sticks, 0, &sample[0]) ||
            !joystick_get_player(&sticks, 1, &sample[1])) {
            /* An ADC failure must not keep the previous direction active. */
            initialized = false;
            for (i = 0; i < 2; i++) {
                input[i].x = input[i].y = 0;
                input[i].fire = false;
            }
        } else if (sample[0].calibrationFailed || sample[1].calibrationFailed) {
            initialized = false;
        } else if (sample[0].ready && sample[1].ready) {
            if (!playing) {
                joystick_reset_fire(&sticks, 0);
                joystick_reset_fire(&sticks, 1);
                game_init(&match, now);
                playing = true;
                continue;
            }

            for (i = 0; i < 2; i++) {
                input[i].x = sample[i].moveX;
                input[i].y = sample[i].moveY;
                if (!input[i].fire)
                    input[i].fire = joystick_take_fire(&sticks, i);
            }
        }

        if (playing)
            game_update(&match, now, input);
    }
}
