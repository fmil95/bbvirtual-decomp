#ifndef MINIGAME_A_H
#define MINIGAME_A_H

/* The tennis game. */

#include "common.h"
#include "vnm.h"
#include "pst.h"
#include "minigame.h"
#include "minigame_a_data.h"

/* TennisSprite.kind */
#define KIND_CURSOR 1
#define KIND_TENNIS_BALL 2
#define KIND_BONUS 3 /* gives faster shooting */
#define KIND_WALKER 4
#define KIND_BACK 5
#define KIND_FRONT 6
#define KIND_RETURN 7 /* ball shot back */
#define KIND_BUTTON 2 /* on the title screen */

typedef struct {
    s32 kind;
    s32 x, y;
    s32 unkC[2];
    Anim* anim;
    u32 frame;
    s32 timer;
    u32 state;
    u16 unk24;
    s16 wait;
    f32 dx, dy;
    f32 fx, fy;
    s32 targetX, targetY;
    s32 steps; /* until the next stage */
    s32 stage;
    s32 right; /* faces right */
} TennisSprite;

/* The screens; they differ from the other games. */
#define SCREEN_OVER_A 2

/* Blink, and then disappear. */
#define BLINK(hit)                                \
    if (D_8006053C[i].state == hit) {             \
        D_8006053C[i].wait--;                     \
        if (D_8006053C[i].wait & 1) {             \
            list[n].y = 600;                      \
        }                                         \
        if (D_8006053C[i].wait == 0) {            \
            D_8006053C[i].kind = KIND_NONE;       \
        }                                         \
    }

/* Move a ball. */
#define MOVE(i)                                     \
    D_8006053C[i].fx -= D_8006053C[i].dx;           \
    D_8006053C[i].x = D_8006053C[i].fx;             \
    D_8006053C[i].fy -= D_8006053C[i].dy;           \
    D_8006053C[i].y = D_8006053C[i].fy;

#define BALL_HIT_VARS                       \
    VnmRect* box;                           \
    VnmRect* box2;                          \
    s32 ax0, ax1, ay0, ay1;                 \
    s32 x0, x1, y0, y1;                     \
    s32 n;

/* Look for a ball hitting sprite i. */
#define FOR_EACH_BALL(i, _hitboxes)                 \
    box = _hitboxes[D_8006053C[i].frame];           \
    ax0 = D_8006053C[i].x + box->x;                 \
    ax1 = ax0 + box->w;                             \
    ay0 = D_8006053C[i].y + box->y;                 \
    ay1 = ay0 + box->h;                             \
    do {                                            \
        box2 = D_800472DC.hitboxes[D_8006053C[n].frame]; \
        x0 = D_8006053C[n].x + box2->x;             \
        x1 = x0 + box2->w;                          \
        y0 = D_8006053C[n].y + box2->y;             \
        y1 = y0 + box2->h;

#define HIT (x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0)

#define END_FOR_EACH_BALL                           \
        n++;                                        \
    } while (func_8002170C(&n));

void func_8001D864();
void func_8001D8D0();
void func_8001D984();
void func_8001D990();
void func_8001D9F4();
void func_8001DA7C();
void func_8001DA84();
void func_8001DAA8();
s32 func_8001DB0C();
void func_8001DC18();
s32 func_8001DC38(s32 x, s32 y, s32 buttons);
s32 func_8001DF64(s32 x, s32 y, s32 buttons);
s32 func_8001E05C(s32 x, s32 y, s32 buttons);
s32 func_8001E0E8(s32 x, s32 y, s32 buttons);
s32 func_8001E154(DrawSprite* list, u32 value, s32 x, s32 y, u32* count);
s32 func_8001E2AC(DrawSprite* list, u32* count);
s32 func_8001E8D8(DrawSprite* list, u32* count);
s32 func_8001EA0C(DrawSprite* list, u32* count);
s32 func_8001EC68(DrawSprite* list, u32* count);
void func_8001ECD4();
void func_8001F288(s32 i);
void func_8001F5A0(s32 i);
void func_8001FB40(s32 i);
void func_8002041C(s32 i);
void func_800207FC(s32 i);
void func_80020EA4(s32 x, s32 y, u32 frame);
void func_800213E4(s32 i);
s32 func_8002168C();
void func_800216DC();
s32 func_8002170C(s32* i);
s32 func_800217A0();
s32 func_80021804(s32 arg0);
s32 func_800219C0(s32 sound);
s32 func_80021A1C(s32* sounds, u32 count);
void func_80021A88(s32 sound, s32 unused, s32 loop);
void func_80021AE4(s32 sound);

#endif /* MINIGAME_A_H */
