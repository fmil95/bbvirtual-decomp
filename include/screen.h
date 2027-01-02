#ifndef SCREEN_H
#define SCREEN_H

/* Display, fades and menus. */

#include "common.h"
#include "psyq.h"

/* A frame buffer. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} DrawBuffer;

/* Menus; item 0 is the title. */
typedef struct {
    u16 x, y;
    u16 sprite;
    s32 enabled;
    s32 visible;
} MenuItem;

typedef struct {
    s32 count; /* not counting the title */
    MenuItem* items;
    void (*draw)();
} Menu;

typedef struct {
    Menu* menu;
    void (*select)(Menu* menu, s32 item);
    s32 selected;
} MenuState;

#define MENU_ITEM D_80045D50.menu->items[D_80045D50.selected + 1]

extern DrawBuffer D_8006E078[2];

/* Defined in screen.c */
extern DrawBuffer* D_8005F71C;
extern MenuState D_80045D50;

void func_80018774(s32 x0, s32 y0, s32 x1, s32 y1, s32 w, s32 h);
void func_80018894(s32 x, s32 y, s32 w, s32 h);
void func_80018958(u8 r, u8 g, u8 b);
void func_80018998();
void func_800189F8(s32 mode);
void func_80018A64(RECT* rect);
void func_80018A90(Menu* menu, s32 selected, s32 font);
void func_80018D30();
void func_80018E70(Menu* menu, void (*select)(Menu* menu, s32 item));
void func_80018F4C();
s32 func_80019164();
void func_80019174();
void func_80019184();

#endif /* SCREEN_H */
