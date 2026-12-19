/* Host-only portfolio experiment, added after the course project with AI assistance.
 * Build from the portfolio root. Do not add this file to the MCU build.
 * The existing test supplies the simulated LCD, counters and regression suite. */
#include <stdio.h>
#define Siqi_ST7796_FillRect simulated_fill
#include "tests/display/renderer_slots.c"
#undef Siqi_ST7796_FillRect

static unsigned drawn;
void Siqi_ST7796_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    drawn += (unsigned)w * h;
    simulated_fill(x, y, w, h, color);
}

static void report(const char *label, unsigned calls)
{
    unsigned changed = 0;
    for (int y = 0; y < 480; ++y)
        for (int x = 0; x < 320; ++x)
            changed += pixels[y][x] != baseline[y][x];
    assert(drawn == changed);
    printf("%s: %u changed pixels, %u RGB565 bytes, %u rectangles\n",
           label, changed, 2u * drawn, calls);
}

int main(void)
{
    RendererFrame f = {0};
    f.seconds = 30;
    for (int i = 0; i < 2; ++i) {
        f.players[i].energy = 100;
        f.players[i].hearts = 4;
        f.players[i].x = 130;
        f.players[i].y = i ? 80 : 340;
    }
    Renderer_Init();
    check_frame(&f);
    memcpy(baseline, pixels, sizeof pixels);
    unsigned initial = clears;
    drawn = writes = 0;
    check_frame(&f);
    assert(!writes);
    report("Identical frame", writes);
    f.players[0].x++;
    f.players[0].y--;
    check_frame(&f);
    assert(writes);
    report("One ship moves (+1,-1)", writes);
    f.players[0].x--;
    f.players[0].y++;
    check_frame(&f);
    assert(!memcmp(baseline, pixels, sizeof pixels));
    drawn = writes = 0;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 8; ++j)
            f.players[i].shots[j] = (RendererShot){20 + 32*j, i ? 180 : 300, 1};
    check_frame(&f);
    report("16 shots appear", writes);
    for (int i = 0; i < 2; ++i)
        memset(f.players[i].shots, 0, sizeof f.players[i].shots);
    check_frame(&f);
    assert(!memcmp(baseline, pixels, sizeof pixels));
    assert(clears == initial);
    puts("Both round trips restored every pixel without a full clear.");
    return 0;
}
