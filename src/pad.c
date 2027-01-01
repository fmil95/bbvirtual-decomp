#include "game.h"

s32 D_8005F720 = 0;
s32 D_8005F724 = 0;
s32 D_8005F728 = 0;
s32 D_8005F72C = 0;
/* cursor position, its bounds and speed */
u32 D_8005F730 = 0;
u32 D_8005F734 = 0;
u32 D_8005F738 = 0;
u32 D_8005F73C = 0;
u32 D_8005F740 = 0;
u32 D_8005F744 = 0;
s32 D_8005F748 = 1;
s32 D_8005F74C = 1;
u32 D_8005F750 = 0; /* buttons held */
s32 D_8005F754 = 1; /* the pad moves the cursor */
/* button masks */
u32 D_8005F758 = 0x1000;
u32 D_8005F75C = 0x4000;
u32 D_8005F760 = 0x8000;
u32 D_8005F764 = 0x2000;
u32 D_8005F768 = 0x20;
u32 D_8005F76C = 0x10;
u32 D_8005F770 = 0x80;
u32 D_8005F774 = 0x40;
u32 D_8005F778 = 0x800;
u32 D_8005F77C = 0x100;
u32 D_8005F780 = 4;
u32 D_8005F784 = 1;
u32 D_8005F788 = 8;
u32 D_8005F78C = 2;
/* buttons pressed and not yet asked for */
s32 D_8005F790 = 0;
s32 D_8005F794 = 0;
s32 D_8005F798 = 0;
s32 D_8005F79C = 0;
s32 D_8005F7A0 = 0;
s32 D_8005F7A4 = 0;
s32 D_8005F7A8 = 0;
s32 D_8005F7AC = 0;
s32 D_8005F7B0 = 0;
s32 D_8005F7B4 = 0;
s32 D_8005F7B8 = 0;
s32 D_8005F7BC = 0;
s32 D_8005F7C0 = 0;
s32 D_8005F7C4 = 0;

extern char D_8006E158[];

/* State of a button: 0x8000 = held, 1 = pressed since the last call. */
#define BUTTON_FUNC(func, mask, pressed)                 \
    s32 func() {                                         \
        s32 state = ((D_8005F750 & mask) != 0) << 15;    \
                                                         \
        if (pressed) {                                   \
            state |= 1;                                  \
        }                                                \
        pressed = 0;                                     \
        return state;                                    \
    }

#define UPDATE_PRESSED(mask, pressed)                                       \
    if (!pressed && !(last & mask) && (D_8005F750 & mask)) {                \
        pressed = 1;                                                        \
    }

void func_800191CC() {
    FntLoad(960, 256);
    D_8005F724 = FntOpen(4, 24, 0, 0, 1, 912);
    D_8005F728 = FntOpen(100, 80, 0, 0, 1, 1024);
    D_8005F72C = FntOpen(4, 224, 0, 0, 1, 38);
    D_8006E158[0] = 0;
}

/* Set the message (NULL for none). */
void func_80019270(char* text) {
    if (text != NULL) {
        strncpy(D_8006E158, text, 25);
    } else {
        D_8006E158[0] = 0;
    }
}

s32 func_800192B0() {
    return D_8005F724;
}

s32 func_800192BC() {
    return D_8005F728;
}

void func_800192C8() {
    FntFlush(D_8005F724);
}

void func_800192EC(Bounds bounds) {
    D_8005F738 = bounds.x;
    D_8005F73C = bounds.y;
    D_8005F740 = bounds.x + bounds.w;
    D_8005F744 = bounds.y + bounds.h;
}

void func_80019330() {
    PadStop();
}

static inline u32 atLeast(u32 value, u32 min) {
    if (value < min) {
        return min;
    }
    return value;
}

void func_80019350(DVECTOR pos) {
    D_8005F730 = MAX(pos.vx, D_8005F738);
    D_8005F730 = MIN(D_8005F730, D_8005F740);
    D_8005F734 = MAX(pos.vy, D_8005F73C);
    D_8005F734 = MIN(D_8005F734, D_8005F744);
}

void func_800193C4(DVECTOR* pos) {
    pos->vx = D_8005F730;
    pos->vy = D_8005F734;
}

void func_800193D8(DVECTOR speed) {
    D_8005F748 = speed.vx;
    D_8005F74C = speed.vy;
}

void func_800193FC() {
    D_8005F790 = 0;
    D_8005F794 = 0;
    D_8005F798 = 0;
    D_8005F79C = 0;
    D_8005F7A0 = 0;
    D_8005F7A4 = 0;
    D_8005F7A8 = 0;
    D_8005F7AC = 0;
    D_8005F7B0 = 0;
    D_8005F7B4 = 0;
}

void func_8001942C() {
    D_8005F754 = 0;
}

void func_80019438() {
    D_8005F754 = 1;
}

void func_80019448() {
    u32 last = D_8005F750;
    s32 dx, dy;

    D_8005F750 = PadRead(0);
    if (D_8005F754) {
        if (D_8005F750 & (D_8005F780 | D_8005F784 | D_8005F788 | D_8005F78C)) {
            dx = D_8005F748 * 2;
            dy = D_8005F74C * 2;
        } else {
            dx = D_8005F748;
            dy = D_8005F74C;
        }
        if (D_8005F750 & D_8005F760) {
            D_8005F730 = atLeast(D_8005F730 - dx, D_8005F738);
        } else if (D_8005F750 & D_8005F764) {
            D_8005F730 = D_8005F730 + dx < D_8005F740 ? D_8005F730 + dx : D_8005F740 - 1;
        }
        if (D_8005F750 & D_8005F758) {
            D_8005F734 = atLeast(D_8005F734 - dy, D_8005F73C);
        } else if (D_8005F750 & D_8005F75C) {
            D_8005F734 = D_8005F734 + dy < D_8005F744 ? D_8005F734 + dy : D_8005F744 - 1;
        }
    }
    UPDATE_PRESSED(D_8005F758, D_8005F790)
    UPDATE_PRESSED(D_8005F75C, D_8005F794)
    UPDATE_PRESSED(D_8005F760, D_8005F798)
    UPDATE_PRESSED(D_8005F764, D_8005F79C)
    UPDATE_PRESSED(D_8005F768, D_8005F7A0)
    UPDATE_PRESSED(D_8005F76C, D_8005F7A4)
    UPDATE_PRESSED(D_8005F770, D_8005F7A8)
    UPDATE_PRESSED(D_8005F774, D_8005F7AC)
    UPDATE_PRESSED(D_8005F778, D_8005F7B0)
    UPDATE_PRESSED(D_8005F77C, D_8005F7B4)
    UPDATE_PRESSED(D_8005F780, D_8005F7B8)
    UPDATE_PRESSED(D_8005F784, D_8005F7BC)
    UPDATE_PRESSED(D_8005F788, D_8005F7C0)
    UPDATE_PRESSED(D_8005F78C, D_8005F7C4)
}

BUTTON_FUNC(func_80019908, D_8005F768, D_8005F7A0)
BUTTON_FUNC(func_8001993C, D_8005F76C, D_8005F7A4)
BUTTON_FUNC(func_80019970, D_8005F770, D_8005F7A8)
BUTTON_FUNC(func_800199A4, D_8005F774, D_8005F7AC)
BUTTON_FUNC(func_800199D8, D_8005F778, D_8005F7B0)
BUTTON_FUNC(func_80019A0C, D_8005F77C, D_8005F7B4)
BUTTON_FUNC(func_80019A40, D_8005F780, D_8005F7B8)
BUTTON_FUNC(func_80019A74, D_8005F784, D_8005F7BC)
BUTTON_FUNC(func_80019AA8, D_8005F788, D_8005F7C0)
BUTTON_FUNC(func_80019ADC, D_8005F78C, D_8005F7C4)
BUTTON_FUNC(func_80019B10, D_8005F758, D_8005F790)
BUTTON_FUNC(func_80019B44, D_8005F75C, D_8005F794)
BUTTON_FUNC(func_80019B78, D_8005F760, D_8005F798)
BUTTON_FUNC(func_80019BAC, D_8005F764, D_8005F79C)
