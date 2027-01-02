#ifndef PAD_H
#define PAD_H

/* Controller and cursor. */

#include "common.h"
#include "psyq.h"

/* Area the cursor can move in. */
typedef struct
{
    s16 x, y;
    u16 w, h;
} Bounds;

/* State of a button: 0x8000 = held, 1 = pressed since the last call. */
#define BUTTON_FUNC(func, mask, pressed)              \
    s32 func()                                        \
    {                                                 \
        s32 state = ((D_8005F750 & mask) != 0) << 15; \
                                                      \
        if (pressed)                                  \
        {                                             \
            state |= 1;                               \
        }                                             \
        pressed = 0;                                  \
        return state;                                 \
    }

#define UPDATE_PRESSED(mask, pressed)                      \
    if (!pressed && !(last & mask) && (D_8005F750 & mask)) \
    {                                                      \
        pressed = 1;                                       \
    }

extern char D_8006E158[];

/* Defined in pad.c */
extern s32 D_8005F720;
extern s32 D_8005F724;
extern s32 D_8005F728;
extern s32 D_8005F72C;
extern u32 D_8005F730;
extern u32 D_8005F734;
extern u32 D_8005F738;
extern u32 D_8005F73C;
extern u32 D_8005F740;
extern u32 D_8005F744;
extern s32 D_8005F748;
extern s32 D_8005F74C;
extern u32 D_8005F750;
extern s32 D_8005F754;
extern u32 D_8005F758;
extern u32 D_8005F75C;
extern u32 D_8005F760;
extern u32 D_8005F764;
extern u32 D_8005F768;
extern u32 D_8005F76C;
extern u32 D_8005F770;
extern u32 D_8005F774;
extern u32 D_8005F778;
extern u32 D_8005F77C;
extern u32 D_8005F780;
extern u32 D_8005F784;
extern u32 D_8005F788;
extern u32 D_8005F78C;
extern s32 D_8005F790;
extern s32 D_8005F794;
extern s32 D_8005F798;
extern s32 D_8005F79C;
extern s32 D_8005F7A0;
extern s32 D_8005F7A4;
extern s32 D_8005F7A8;
extern s32 D_8005F7AC;
extern s32 D_8005F7B0;
extern s32 D_8005F7B4;
extern s32 D_8005F7B8;
extern s32 D_8005F7BC;
extern s32 D_8005F7C0;
extern s32 D_8005F7C4;

void func_800191CC();
void func_80019270(char* text);
s32 func_800192B0();
s32 func_800192BC();
void func_800192C8();
void func_800192EC(Bounds bounds);
void func_80019330();
void func_80019350(DVECTOR pos);
void func_800193C4(DVECTOR* pos);
void func_800193D8(DVECTOR speed);
void func_800193FC();
void func_8001942C();
void func_80019438();
void func_80019448();
s32 func_80019908();
s32 func_8001993C();
s32 func_80019970();
s32 func_800199A4();
s32 func_800199D8();
s32 func_80019A0C();
s32 func_80019A40();
s32 func_80019A74();
s32 func_80019AA8();
s32 func_80019ADC();
s32 func_80019B10();
s32 func_80019B44();
s32 func_80019B78();
s32 func_80019BAC();

#endif /* PAD_H */
