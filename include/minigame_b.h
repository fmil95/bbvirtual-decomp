#ifndef MINIGAME_B_H
#define MINIGAME_B_H

/* The spitting game. */

#include "common.h"
#include "vnm.h"
#include "pst.h"
#include "minigame.h"
#include "minigame_b_data.h"

/* SpitSprite.kind */
#define KIND_PLAYER 1
#define KIND_FLAG 2
#define KIND_SPIT 3
#define KIND_BIRD 4
#define KIND_PLANE 5
#define KIND_WINDOW 6
#define KIND_BALL 7
#define KIND_MARK 8     /* where the spit will land */
#define KIND_TARGET 9
#define KIND_CHOICE 11  /* on the title screen */

#define BIG_SPIT 17

typedef struct {
    u32 kind;
    s32 x, y;
    s32 dx, dy;
    Anim* anim;
    u32 frame;
    s32 timer;
    u32 state;
    u16 type;  /* of spit: 0 or BIG_SPIT */
    u16 power;
} SpitSprite;

#define NONE 0x7F00

#define REMOVE(i)                       \
    D_80060598[i].kind = KIND_NONE;     \
    D_80060598[i].anim = &D_8004826C;   \
    D_80060598[i].frame = 0;

#define ANIMATE(i)                                                                             \
    D_80060598[i].timer--;                                                                     \
    if (D_80060598[i].timer == 0) {                                                            \
        D_80060598[i].frame++;                                                                 \
        if (D_80060598[i].frame >= D_80060598[i].anim->count) {                                \
            D_80060598[i].frame = 0;                                                           \
            D_80060598[i].timer = D_80060598[i].anim->durations[0];                            \
        } else {                                                                               \
            D_80060598[i].timer = D_80060598[i].anim->durations[D_80060598[i].frame];          \
        }                                                                                      \
    }

/* Check for spit in some frames hitting sprite i. */
#define FOR_EACH_HIT(i, _anim, first, last)                                                  \
    box = _anim.hitboxes[D_80060598[i].frame];                                               \
    ax0 = D_80060598[i].x + box->x;                                                          \
    ax1 = ax0 + box->w;                                                                      \
    ay0 = D_80060598[i].y + box->y;                                                          \
    ay1 = ay0 + box->h;                                                                      \
    do {                                                                                     \
        box2 = D_8004824C.hitboxes[D_80060598[n].frame];                                      \
        x0 = D_80060598[n].x + box2->x;                                                      \
        x1 = x0 + box2->w;                                                                   \
        y0 = D_80060598[n].y + box2->y;                                                      \
        y1 = y0 + box2->h;                                                                   \
        if (D_80060598[n].frame >= first && D_80060598[n].frame <= last && x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && \
            ay1 >= y0) {                                                                     \
            func_8002598C();

#define SPIT_HIT_VARS                       \
    VnmRect* box;                           \
    VnmRect* box2;                          \
    s32 ax0, ax1, ay0, ay1;                 \
    s32 x0, x1, y0, y1;                     \
    u32 n;

#define END_FOR_EACH_HIT                 \
        }                                \
        n++;                             \
        n = func_800258CC(n);            \
    } while (n != NONE);

#define WALK(i, first, last, _dx, _dy)                                \
    D_80060598[i].frame = first;                                      \
    D_800605CC = first;                                               \
    D_800605D0 = last;                                                \
    D_80060598[i].dx = _dx;                                           \
    D_80060598[i].dy = _dy;                                           \
    D_80060598[i].timer = D_800483EC.durations[first];

void func_80021B3C();
void func_80021B64();
void func_80021C00();
void func_80021D24();
void func_80021D2C();
void func_80021DB8();
void func_80021E34();
void func_80021E8C();
void func_80021EC0();
void func_80021F10();
void func_80021F64();
s32 func_80021FE0();
void func_80022124();
s32 func_80022144();
void func_800221A8(s32 points);
s32 func_800221DC(s32 x, s32 y, s32 buttons);
s32 func_80022318(s32 x, s32 y, s32 buttons);
s32 func_80022470(s32 i);
s32 func_80022534(s32 x, s32 y, s32 buttons);
s32 func_80022898(s32 x, s32 y, s32 buttons);
s32 func_80022A8C(s32 x, s32 y, s32 buttons);
s32 func_80022B0C(DrawSprite* list, u32 value, s32 x, s32 y, u32* count);
s32 func_80022C64(DrawSprite* list, u32 value, s32 x, s32 y, s32 n);
s32 func_80022D34(DrawSprite* list, u32* count);
s32 func_80023194(DrawSprite* list, u32* count);
s32 func_800232C8(DrawSprite* list, u32* count);
s32 func_80023624(DrawSprite* list, u32* count);
s32 func_800237D8(DrawSprite* list, u32* count);
s32 func_80023858(s32 buttons);
void func_80023CD0();
void func_80023CD8(s32 player, s32 buttons);
void func_80024024(s32 i);
void func_800240A8(s32 i);
void func_80024158(s32 i);
void func_800243FC(s32 i);
void func_8002469C(s32 i);
void func_80024968(s32 i);
void func_80024BEC(s32 i);
s32 func_80024D30(s32 i);
u32 func_800258CC(u32 i);
u32 func_8002593C();
void func_8002598C();
void func_800259FC();
s32 func_80025A58(s32 first);
void func_80025CA0();

#endif /* MINIGAME_B_H */
