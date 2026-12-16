#define FCY 16000000UL
#pragma config POSCMOD = NONE, OSCIOFNC = OFF, FCKSM = CSDCMD, FNOSC = FRCPLL
#pragma config FWDTEN = OFF, ICS = PGx1, JTAGEN = OFF

#include <xc.h>
#include <stdint.h>
#include <libpic30.h>
#include "../../code/board/siqi_pins.h"
#include "../../code/drivers/siqi_spi.h"
#include "../../code/display/siqi_st7796.h"
#include "../../code/display/renderer.h"
#define SHIP_SIZE 48
#define BULLET_SIZE 8
#define MAX_BULLETS RENDERER_SHOTS
#define ROUND_SECONDS 30u
#define FINAL_SHOT_TICK 221u /* Last hit at tick 250: timer reads 20. */
#define TICKS_PER_SECOND 25u
#define ROUND_TICKS (ROUND_SECONDS * TICKS_PER_SECOND)
#define SHOT_COST 25u
#define BULLET_SPEED 8

typedef struct {
    int16_t x, y, vx, vy;
    uint8_t hp, energy;
} Plane;

typedef RendererShot Bullet;

static Plane p[2];
static Bullet b[2][MAX_BULLETS];
static volatile uint16_t clock_ticks;

void __attribute__((interrupt, no_auto_psv)) _T1Interrupt(void)
{
    IFS0bits.T1IF = 0;
    if (clock_ticks < ROUND_TICKS) ++clock_ticks;
}

static void Timer1_Start(void)
{
    T1CON = 0;
    TMR1 = 0;
    T1CONbits.TCKPS = 3;
    PR1 = 2500u - 1u; // 40 ms at FCY = 16 MHz, prescale 256
    clock_ticks = 0u;
    IFS0bits.T1IF = 0;
    IPC0bits.T1IP = 4;
    IEC0bits.T1IE = 1;
    T1CONbits.TON = 1;
}

static void Timer1_Stop(void)
{
    T1CONbits.TON = 0;
    IEC0bits.T1IE = 0;
    IFS0bits.T1IF = 0;
}

static int16_t Bounce(int16_t pos, int16_t *v, int16_t lo, int16_t hi)
{
    pos += *v;
    if (pos <= lo) { pos = lo; *v = -(*v); }
    if (pos >= hi) { pos = hi; *v = -(*v); }
    return pos;
}

static void MovePlanes(uint16_t tick)
{
    uint8_t i;
    for (i = 0u; i < 2u; ++i) {
        if (tick <= 20u) {
            // Approach firing lanes from opposite sides.
            p[i].x += (i == 0u) ? 3 : -3;
        } else {
            p[i].x = Bounce(p[i].x, &p[i].vx, 112, 136);
        }
        if (i == 0u)
            p[i].y = Bounce(p[i].y, &p[i].vy, 300, 385);
        else
            p[i].y = Bounce(p[i].y, &p[i].vy, 45, 135);
    }
}

static void Fire(uint8_t i)
{
    uint8_t j;
    if (p[i].energy < SHOT_COST || p[i].hp == 0u) return;
    for (j = 0u; j < MAX_BULLETS; ++j) {
        if (!b[i][j].active) {
            b[i][j].x = p[i].x + (SHIP_SIZE - BULLET_SIZE)/2;
            b[i][j].y = (i == 0u) ? p[i].y - BULLET_SIZE : p[i].y + SHIP_SIZE;
            b[i][j].active = 1u;
            p[i].energy -= SHOT_COST;
            return;
        }
    }
}

static uint8_t HitsPlane(const Bullet *s, int16_t old_y, const Plane *target)
{
    int16_t top = (old_y < s->y) ? old_y : s->y;
    int16_t bottom = ((old_y > s->y) ? old_y : s->y) + BULLET_SIZE;
    // Swept rectangle prevents fast bullets from skipping through a ship.
    return (s->x < target->x + SHIP_SIZE &&
            s->x + BULLET_SIZE > target->x &&
            top < target->y + SHIP_SIZE && bottom > target->y);
}

static void AdvanceBullets(void)
{
    uint8_t i, j, target;
    int16_t old_y;
    for (i = 0u; i < 2u; ++i) {
        target = 1u - i;
        for (j = 0u; j < MAX_BULLETS; ++j) {
            if (!b[i][j].active) continue;
            old_y = b[i][j].y;
            b[i][j].y += (i == 0u) ? -BULLET_SPEED : BULLET_SPEED;
            if (p[target].hp > 0u && HitsPlane(&b[i][j], old_y, &p[target])) {
                --p[target].hp; // The only place where health is reduced.
                b[i][j].active = 0u;
            } else if (b[i][j].y < 25 || b[i][j].y > 450) {
                b[i][j].active = 0u;
            }
        }
    }
}

static void Step(uint16_t tick)
{
    uint8_t i;
    MovePlanes(tick);
    AdvanceBullets();
    if (p[0].hp == 0u || p[1].hp == 0u) return;
    // Scripted trigger inputs, not scripted damage.
    if (tick == 30u || tick == 95u || tick == FINAL_SHOT_TICK) Fire(0u);
    if (tick == 55u) Fire(1u);
    if (tick % 5u != 0u) /* 20 energy per 25 ticks */ {
        for (i = 0u; i < 2u; ++i)
            if (p[i].energy < 100u) ++p[i].energy;
    }
}


static void SubmitFrame(uint16_t tick)
{
    RendererFrame f = {0};
    unsigned i, j;
    for (i=0; i<2; ++i) {
        f.players[i].x = p[i].x;
        f.players[i].y = p[i].y;
        f.players[i].hearts = p[i].hp;
        f.players[i].energy = p[i].energy;
        for (j=0; j<MAX_BULLETS; ++j) f.players[i].shots[j] = b[i][j];
    }
    f.seconds = ROUND_SECONDS - tick/TICKS_PER_SECOND;
    Renderer_DrawFrame(&f);
}

static void RunRound(void)
{
    unsigned i, j;
    uint16_t tick = 0, target;
    RendererResult result = RENDERER_DRAW;
    p[0] = (Plane){64,350,2,-2,3u,100u};
    p[1] = (Plane){184,70,-2,2,3u,100u};
    for (i=0; i<2; ++i)
        for (j=0; j<MAX_BULLETS; ++j) b[i][j].active = 0;
    Renderer_Init();
    SubmitFrame(0);
    Timer1_Start();
    while (tick < ROUND_TICKS && p[0].hp && p[1].hp) {
        target = clock_ticks;
        if (target == tick) continue;
        while (tick < target && p[0].hp && p[1].hp) Step(++tick);
        SubmitFrame(tick);
    }
    Timer1_Stop();
    if (!p[1].hp && p[0].hp) result = RENDERER_P1_WIN;
    if (!p[0].hp && p[1].hp) result = RENDERER_P2_WIN;
    Renderer_ShowResult(result);
    /* Test-only pause. Production passes elapsed time from its own clock. */
    for (i=0; i<3000; i+=20) {
        Renderer_UpdateResult(i);
        __delay_ms(20);
    }
}

int main(void)
{
    Siqi_PinsInit();
    Siqi_SPI_Init();
    Siqi_ST7796_Init();
    while (1) RunRound();
    return 0;
}
