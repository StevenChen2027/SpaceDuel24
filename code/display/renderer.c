#include <stdint.h>
#include "renderer.h"
#include "siqi_st7796.h"
#include "graphics_assets.h"

#define HUD_ENERGY_X 6u
#define HUD_ENERGY_W 8u
#define HUD_ENERGY_H 190u
#define HUD_P2_BAR_Y 25u
#define HUD_P1_BAR_Y 265u
#define HUD_HEART_X 302u
#define HUD_HEART_STEP 60u
#define HUD_P2_HEART_Y 44u
#define HUD_P1_HEART_Y 284u
#define COLOR_DEAD_HEART COLOR_LIGHTGRAY

static uint8_t hearts_prev[2]={255u,255u};
static uint8_t energy_prev[2]={255u,255u};
static uint8_t seconds_prev=255u;
static const uint8_t hearts_bitmap[8]={0x66u,0xFFu,0xFFu,0x7Eu,0x3Cu,0x18u,0x00u,0x00u};
static const uint8_t digit_bitmap[10][7]={
  {0x1C,0x22,0x22,0x22,0x22,0x22,0x1C},
  {0x08,0x18,0x08,0x08,0x08,0x08,0x1C},
  {0x1C,0x22,0x02,0x0C,0x10,0x20,0x3E},
  {0x1C,0x22,0x02,0x1C,0x02,0x22,0x1C},
  {0x04,0x0C,0x14,0x24,0x3E,0x04,0x04},
  {0x3E,0x20,0x3C,0x02,0x02,0x22,0x1C},
  {0x1C,0x22,0x20,0x3C,0x22,0x22,0x1C},
  {0x3E,0x02,0x04,0x08,0x10,0x10,0x10},
  {0x1C,0x22,0x22,0x1C,0x22,0x22,0x1C},
  {0x1C,0x22,0x22,0x1E,0x02,0x22,0x1C}
};
static uint8_t reverse8(uint8_t value)
{
    uint8_t i,r=0u;
    for(i=0;i<8u;++i) {r=(uint8_t)(r<<1);r|=(uint8_t)(value&1u);value>>=1;}
    return r;
}
static void draw_heart(uint16_t x,uint16_t y,uint16_t color,uint8_t rot180)
{
    uint8_t r,c,mask,first,ink;
    for(r=0;r<8u;++r) {
        mask=hearts_bitmap[rot180 ? (uint8_t)(7u-r) : r];
        if(rot180) mask=reverse8(mask);
        c=0u;
        while(c<8u) {
            ink=(uint8_t)((mask>>(7u-c))&1u);first=c;
            while(c<8u && (((mask>>(7u-c))&1u)==ink)) ++c;
            Siqi_ST7796_FillRect((uint16_t)(x+2u*first),(uint16_t)(y+2u*r),
                                  (uint16_t)(2u*(c-first)),2u,
                                  ink ? color : COLOR_WHITE);
        }
    }
}
static void draw_digit(uint16_t x,uint16_t y,uint8_t digit,uint8_t rot180)
{
    uint8_t r,c,rr,cc,bits;
    if(digit>9u) return;
    for(r=0;r<7u;++r){
        bits=digit_bitmap[digit][rot180 ? (uint8_t)(6u-r):r];
        for(c=0;c<6u;++c){
            cc=rot180 ? (uint8_t)(5u-c):c;
            rr=(uint8_t)((bits>>(5u-cc))&1u);
            Siqi_ST7796_FillRect((uint16_t)(x+2u*c),(uint16_t)(y+2u*r),
                                  2u,2u,rr ? COLOR_BLACK : COLOR_WHITE);
        }
    }
}
static RendererFrame previous;
static int result_mode = -1;
static uint8_t fire_phase;

void Renderer_Init(void)
{
    previous = (RendererFrame){0};
    result_mode = -1;
    hearts_prev[0]=hearts_prev[1]=255u;
    energy_prev[0]=energy_prev[1]=255u;
    seconds_prev=255u;
    Siqi_ST7796_FillScreen(COLOR_WHITE);
    Renderer_SetEnergy(1u,100u);Renderer_SetEnergy(2u,100u);
    Renderer_SetHearts(1u,3u);Renderer_SetHearts(2u,3u);
    Renderer_SetTimer(30u);
}
void Renderer_SetHearts(uint8_t player,uint8_t remaining)
{
    uint8_t i,idx,old;
    uint16_t top;
    if(player!=1u && player!=2u) return;
    if(remaining>3u) remaining=3u;
    idx=(uint8_t)(player-1u);old=hearts_prev[idx];
    if(old==remaining)return;
    top=(player==2u)?HUD_P2_HEART_Y:HUD_P1_HEART_Y;
    for(i=0;i<3u;++i){
        if(old==255u || ((i<old)!=(i<remaining)))
            draw_heart(HUD_HEART_X,(uint16_t)(top+HUD_HEART_STEP*i),
                       (i<remaining)?COLOR_RED:COLOR_DEAD_HEART,
                       (uint8_t)(player==2u));
    }
    hearts_prev[idx]=remaining;
}
void Renderer_SetEnergy(uint8_t player,uint8_t energy)
{
    uint16_t top,full,empty;
    uint8_t idx;
    if(player!=1u && player!=2u)return;
    if(energy>100u)energy=100u;
    idx=(uint8_t)(player-1u);
    if(energy_prev[idx]==energy)return;
    full=(uint16_t)((uint32_t)HUD_ENERGY_H*energy/100u);
    empty=(uint16_t)(HUD_ENERGY_H-full);
    top=(player==2u)?HUD_P2_BAR_Y:HUD_P1_BAR_Y;
    if(player==2u){
        Siqi_ST7796_FillRect(HUD_ENERGY_X,top,HUD_ENERGY_W,full,COLOR_BLUE);
        Siqi_ST7796_FillRect(HUD_ENERGY_X,(uint16_t)(top+full),HUD_ENERGY_W,empty,COLOR_LIGHTGRAY);
    }else{
        Siqi_ST7796_FillRect(HUD_ENERGY_X,top,HUD_ENERGY_W,empty,COLOR_LIGHTGRAY);
        Siqi_ST7796_FillRect(HUD_ENERGY_X,(uint16_t)(top+empty),HUD_ENERGY_W,full,COLOR_BLUE);
    }
    energy_prev[idx]=energy;
}
void Renderer_SetTimer(uint8_t seconds)
{
    uint8_t tens,ones;
    if(seconds>99u)seconds=99u;
    if(seconds_prev==seconds)return;
    tens=(uint8_t)(seconds/10u);ones=(uint8_t)(seconds%10u);
    /* For the opposite player the entire two-digit string rotates. */
    draw_digit(161u,6u,tens,1u);draw_digit(146u,6u,ones,1u);
    draw_digit(146u,460u,tens,0u);draw_digit(161u,460u,ones,0u);
    seconds_prev=seconds;
}
void Renderer_DrawShip(uint8_t player,uint16_t x,uint16_t y)
{
    if(player==1u) Siqi_ST7796_DrawSprite16(x,y,Sprite_P1_Up,3u);
    else if(player==2u) Siqi_ST7796_DrawSprite16(x,y,Sprite_P2_Down,3u);
}
void Renderer_DrawBullet(uint8_t player,uint16_t x,uint16_t y)
{
    if(player==1u) Siqi_ST7796_FillRect(x,y,8u,8u,COLOR_CYAN);
    else if(player==2u) Siqi_ST7796_FillRect(x,y,8u,8u,COLOR_RED);
}
void Renderer_ClearBullet(uint16_t x,uint16_t y)
{
    Siqi_ST7796_FillRect(x,y,8u,8u,COLOR_WHITE);
}

#define SHIP 48
#define SHOT 8
#define WHITE COLOR_WHITE

void Renderer_ClearShip(uint16_t x, uint16_t y)
{
    Siqi_ST7796_FillRect(x, y, SHIP, SHIP, WHITE);
}

/* Old square minus new square. The two strips never overlap. */
static void clear_edges(int x, int y, int nx, int ny, int size)
{
    int dx = nx-x, dy = ny-y;
    int top = y, height = size;
    if (dx >= size || dx <= -size || dy >= size || dy <= -size) {
        Siqi_ST7796_FillRect(x, y, size, size, WHITE);
        return;
    }
    if (dy > 0) {
        Siqi_ST7796_FillRect(x, y, size, dy, WHITE);
        top = ny;
        height -= dy;
    } else if (dy < 0) {
        Siqi_ST7796_FillRect(x, ny+size, size, -dy, WHITE);
        height += dy;
    }
    if (dx > 0) Siqi_ST7796_FillRect(x, top, dx, height, WHITE);
    if (dx < 0) Siqi_ST7796_FillRect(nx+size, top, -dx, height, WHITE);
}

void Renderer_MoveShip(uint8_t player, uint16_t x, uint16_t y,
                       uint16_t nx, uint16_t ny)
{
    if ((player != 1 && player != 2) || nx > 272 || ny > 432) return;
    if (x == nx && y == ny) return;
    if (x <= 272 && y <= 432) clear_edges(x, y, nx, ny, SHIP);
    Renderer_DrawShip(player, nx, ny);
}

static int visible(const RendererPlayer *p, int i)
{
    return p->hearts && p->x >= 14 && p->x <= 254 &&
           (i ? (p->y >= 20 && p->y <= 192) :
                (p->y >= 240 && p->y <= 412));
}

static int active(const RendererShot *s)
{
    return s->active && s->x >= 14 && s->x <= 294 &&
           s->y >= 20 && s->y <= 452;
}

/* A disappearing shot can uncover a stationary ship. */
static int needs_restore(const RendererPlayer *p)
{
    unsigned i, j;
    for (i=0; i<2; ++i) {
        for (j=0; j<RENDERER_SHOTS; ++j) {
            const RendererShot *s = &previous.players[i].shots[j];
            if (active(s) && s->x < p->x+SHIP && s->x+SHOT > p->x &&
                s->y < p->y+SHIP && s->y+SHOT > p->y) return 1;
        }
    }
    return 0;
}

void Renderer_DrawFrame(const RendererFrame *frame)
{
    unsigned i, j;
    if (!frame || result_mode >= 0) return;

    /* Clear all old edges before drawing either player's new objects. */
    for (i=0; i<2; ++i) {
        const RendererPlayer *a = &previous.players[i];
        const RendererPlayer *b = &frame->players[i];
        if (visible(a,i)) {
            if (!visible(b,i)) Renderer_ClearShip(a->x,a->y);
            else clear_edges(a->x,a->y,b->x,b->y,SHIP);
        }
        for (j=0; j<RENDERER_SHOTS; ++j) {
            const RendererShot *s = &a->shots[j], *t = &b->shots[j];
            if (!active(s)) continue;
            if (active(t)) clear_edges(s->x,s->y,t->x,t->y,SHOT);
            else Renderer_ClearBullet(s->x,s->y);
        }
    }
    for (i=0; i<2; ++i) {
        const RendererPlayer *a = &previous.players[i];
        const RendererPlayer *b = &frame->players[i];
        if (visible(b,i) && (!visible(a,i) || a->x != b->x ||
            a->y != b->y || needs_restore(b)))
            Renderer_DrawShip(i+1,b->x,b->y);
    }
    for (i=0; i<2; ++i) {
        const RendererPlayer *p = &frame->players[i];
        for (j=0; j<RENDERER_SHOTS; ++j) {
            const RendererShot *s = &p->shots[j];
            if (active(s)) Renderer_DrawBullet(i+1,s->x,s->y);
        }
        Renderer_SetHearts(i+1,p->hearts);
        Renderer_SetEnergy(i+1,p->energy);
    }
    Renderer_SetTimer(frame->seconds);
    previous = *frame;
}
static uint8_t ResultPixel(uint8_t win, uint8_t row, uint8_t col)
{
    const uint16_t *letter;
    if (win) return (uint8_t)((Bitmap_WIN[row] >> (31u-col)) & 1ul);
    switch (col/16u) {
        case 0: letter=Bitmap_L; break;
        case 1: letter=Bitmap_O; break;
        case 2: letter=Bitmap_S; break;
        default: letter=Bitmap_E; break;
    }
    return (uint8_t)((letter[row] >> (15u-col%16u)) & 1u);
}

static void ResultBanner(uint8_t player, uint8_t win)
{
    uint8_t width=win?32u:64u, scale=3u, r,c,first;
    uint16_t color=win?COLOR_GREEN:COLOR_DARKGRAY;
    uint16_t x=(320u-width*scale)/2u;
    uint16_t y=player==2u?96u:336u;
    Siqi_ST7796_FillRect(48u,y-12u,224u,72u,COLOR_WHITE);
    Siqi_ST7796_FillRect(48u,y-12u,224u,4u,color);
    Siqi_ST7796_FillRect(48u,y+56u,224u,4u,color);
    Siqi_ST7796_FillRect(48u,y-12u,4u,72u,color);
    Siqi_ST7796_FillRect(268u,y-12u,4u,72u,color);
    for (r=0u;r<16u;++r) {
        c=0u;
        while (c<width) {
            if (!ResultPixel(win,player==2u?15u-r:r,player==2u?width-1u-c:c)) {++c;continue;}
            first=c++;
            while(c<width && ResultPixel(win,player==2u?15u-r:r,player==2u?width-1u-c:c)) ++c;
            Siqi_ST7796_FillRect(x+first*scale,y+r*scale,(c-first)*scale,scale,color);
        }
    }
}

/* Original twelve-point firework pattern. */
static void Firework(uint16_t x,uint16_t y,uint16_t color)
{
    static const int8_t offset[12][2]={{0,-16},{8,-14},{14,-8},{16,0},
        {14,8},{8,14},{0,16},{-8,14},{-14,8},{-16,0},{-14,-8},{-8,-14}};
    uint8_t i;
    Siqi_ST7796_FillRect(x-2u,y-2u,5u,5u,COLOR_YELLOW);
    for(i=0u;i<12u;++i)
        Siqi_ST7796_FillRect((uint16_t)((int16_t)x+offset[i][0]),
            (uint16_t)((int16_t)y+offset[i][1]),3u,3u,color);
}

static void peace(void)
{
    static const uint16_t *const letters[] = {
        Bitmap_P, Bitmap_E, Bitmap_A, Bitmap_C, Bitmap_E
    };
    unsigned i, r, c;
    for (i=0; i<5; ++i)
        for (r=0; r<16; ++r)
            for (c=0; c<16; ++c)
                if (letters[i][r] & (0x8000u >> c))
                    Siqi_ST7796_FillRect(40+48*i+3*c,216+3*r,3,3,COLOR_BLUE);
}

void Renderer_UpdateResult(uint32_t elapsed_ms)
{
    uint8_t phase = (uint8_t)((elapsed_ms / 180u) % 4u);
    unsigned i, j;
    if (result_mode < 0 || phase == fire_phase) return;
    for (i=1; i<=2; ++i) {
        if (result_mode && (unsigned)result_mode != i) continue;
        for (j=0; j<2; ++j) {
            unsigned y = i==1 ? (j ? 430 : 286) : (j ? 190 : 50);
            if (fire_phase < 4)
                Siqi_ST7796_FillRect(49+60*fire_phase,y-16,35,35,WHITE);
            Firework(65+60*phase,y,(phase+j)%2 ? COLOR_CYAN : COLOR_ORANGE);
        }
    }
    fire_phase = phase;
}

void Renderer_ShowResult(RendererResult result)
{
    if (result != RENDERER_DRAW && result != RENDERER_P1_WIN &&
        result != RENDERER_P2_WIN) return;
    if (result_mode == (int)result) return;
    result_mode = (int)result;
    fire_phase = 255;
    Siqi_ST7796_FillRect(14,20,288,440,WHITE);
    if (result == RENDERER_DRAW) peace();
    else {
        ResultBanner(1,result == RENDERER_P1_WIN);
        ResultBanner(2,result == RENDERER_P2_WIN);
    }
    Renderer_UpdateResult(0);
}
