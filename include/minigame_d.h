#ifndef MINIGAME_D_H
#define MINIGAME_D_H

/* The bug shooter. */

#include "common.h"
#include "pst.h"
#include "minigame.h"

/* InsectSprite.kind; 1 to 5 are insects */
#define KIND_TITLE 2
#define KIND_FLY 5     /* carries a bomb */
#define KIND_FOOD 6
#define KIND_SMOKE 7
#define KIND_BOMB 8
#define KIND_NEW_BOMB 9

/* InsectSprite.state */
#define STATE_ATTACK 1
#define STATE_GRAB 2
#define STATE_CARRY 3
#define STATE_BURN 4
#define STATE_BURNT 6
#define STATE_GHOST 7
#define STATE_STUNNED 8
#define STATE_FOOD 9   /* food */
#define STATE_GRABBED 10
#define STATE_CARRIED 11
#define STATE_GONE 13

typedef struct {
    u32 kind;
    s32 x, y;       /* 16.16 */
    s32 depth;
    s32 dx, dy;
    Anim* anim;
    u32 frame;
    s32 timer;
    s32 other;      /* food it carries, or insect carrying it */
    s32 carrying;   /* 0 or 8, offset in the animations */
    s16 direction;
    u16 state;
    u16 side;       /* of the screen it came from */
    u16 heat;
    u16 smokeTimer;
    u16 stunTimer;
    s32 burning;
    Anim* oldAnim;  /* before being stunned */
    s32 oldFrame;
    s32 oldTimer;
    u16 oldState;
    s32 inCorner;
} InsectSprite;

#define FIRST_FOOD 3
#define FIRST_FREE 12

#define FIXED(n) ((n) << 16)

#define SET_ANIM(s, a)               \
    (s).anim = a;                    \
    (s).frame = 0;                   \
    (s).timer = (s).anim->durations[0];

#define MOVE_CURSOR(_x, _y)          \
    D_80060658[0].x = _x;            \
    D_80060658[0].y = _y;            \
    if (D_80060658[0].x >= 320) {    \
        D_80060658[0].x = 319;       \
    }                                \
    if (D_80060658[0].y >= 240) {    \
        D_80060658[0].y = 239;       \
    }                                \
    if (D_80060658[0].x < 0) {       \
        D_80060658[0].x = 0;         \
    }                                \
    if (D_80060658[0].y < 0) {       \
        D_80060658[0].y = 0;         \
    }

extern s32 D_800779E0[5]; /* insects of each kind */
extern s32 D_800779F4[5]; /* and their limits */

void func_800283F0();
void func_800284C0();
void func_80028674();
void func_8002867C();
void func_800286E8();
void func_800286F0();
void func_800287C4();
void func_80028808();
void func_80028844();
void func_800288C0();
s32 func_800288E0();
s32 func_80028A10(u32* sprite);
void func_80028A90(s32* x, s32* y, u16* direction, u16* side);
s32 func_80028BB0(s32 x, s32 y, s32 insect);
s32 func_80028D28(s32 x, s32 y);
void func_80028DE4(s32 i);
s32 func_80028E00(s32 x, s32 y);
void func_80028F08(s32 i);
s32 func_80028F34(s32 kind, u16 direction, s32 carrying, s32 x, s32 y, u16 side, u16 state);
void func_800290F8(s32 i);
void func_80029144(s32 i);
void func_80029244(s32 i);
void func_800293B8(s32 kind);
s32 func_8002941C(s32 i);
void func_80029470(s32 i);
void func_80029554(s32 i);
void func_80029C08(s32 i);
void func_80029C28(s32 i);
void func_80029C48(s32 i);
void func_80029C68(s32 i);
void func_80029C94(s32 i);
void func_80029CFC(s32 i);
void func_80029DA4(s32 bomb);
s32 func_8002A160(s32 insect, u32* food);
s32 func_8002A288(s32 i);
s32 func_8002A364(s32 i);
s32 func_8002A428(s32 i);
void func_8002A4B4(s32 buttons);
s32 func_8002A750(s32 x, s32 y, s32 buttons);
s32 func_8002AAE4(s32 x, s32 y, s32 buttons);
s32 func_8002ADB8(s32 x, s32 y, s32 buttons);
s32 func_8002AF3C();
s32 func_8002AF9C(s32 x, s32 y, s32 buttons);
s32 func_8002B01C(DrawSprite* list, u32 value, s32 x, s32 y, u32* count);
s32 func_8002B174(DrawSprite* list, u32* count);
s32 func_8002B404(DrawSprite* list, u32* count);
s32 func_8002B664(DrawSprite* list, u32* count);
s32 func_8002B7A0(DrawSprite* list, u32* count);
s32 func_8002B88C(DrawSprite* list, u32* count);
s32 func_8002B97C();
s32 func_8002BA18();
s32 func_8002BAB4();
s32 func_8002BB0C();
s32 func_8002BB64();
s32 func_8002BC04(s32 first);

#endif /* MINIGAME_D_H */
