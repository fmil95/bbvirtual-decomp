#include "game.h"

DrawBuffer* D_8005F71C = NULL; /* buffer being drawn */

extern DrawBuffer D_8006E078[2];
MenuState D_80045D50 = { NULL, NULL, 0 };

#define ADD_SPRITE(_sprite, _x, _y, _depth, _brightness)      \
    D_8005F6D0[D_8005F6D4].sprite = _sprite;                  \
    D_8005F6D0[D_8005F6D4].x = _x;                            \
    D_8005F6D0[D_8005F6D4].y = _y;                            \
    D_8005F6D0[D_8005F6D4].depth = _depth;                    \
    D_8005F6D0[D_8005F6D4].brightness = _brightness;          \
    D_8005F6D4++

#define MENU_ITEM D_80045D50.menu->items[D_80045D50.selected + 1]

void func_80018774(s32 x0, s32 y0, s32 x1, s32 y1, s32 w, s32 h) {
    RECT rect;

    rect.x = rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    SetDefDrawEnv(&D_8006E078[0].draw, x0, y0, w, h);
    SetDefDrawEnv(&D_8006E078[1].draw, x1, y1, w, h);
    SetDefDispEnv(&D_8006E078[0].disp, x1, y1, w, h);
    SetDefDispEnv(&D_8006E078[1].disp, x0, y0, w, h);
    D_8005F71C = &D_8006E078[0];
    PutDispEnv(&D_8005F71C->disp);
    PutDrawEnv(&D_8005F71C->draw);
}

void func_80018894(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    s32 dx, dy;

    for (i = 0; i < 2; i++) {
        dx = x + D_8006E078[(i + 1) % 2].draw.clip.x;
        dy = y + D_8006E078[(i + 1) % 2].draw.clip.y;
        D_8006E078[i].disp.disp.x = dx;
        D_8006E078[i].disp.disp.y = dy;
        D_8006E078[i].disp.disp.w = w;
        D_8006E078[i].disp.disp.h = h;
    }
    VSync(0);
    PutDispEnv(&D_8005F71C->disp);
}

void func_80018958(u8 r, u8 g, u8 b) {
    D_8006E078[0].draw.isbg = D_8006E078[1].draw.isbg = 1;
    setRGB0(&D_8006E078[0].draw, r, g, b);
    setRGB0(&D_8006E078[1].draw, r, g, b);
}

void func_80018998() {
    DrawSync(0);
    VSync(0);
    D_8005F71C = D_8005F71C == &D_8006E078[0] ? &D_8006E078[1] : &D_8006E078[0];
    PutDispEnv(&D_8005F71C->disp);
    PutDrawEnv(&D_8005F71C->draw);
    func_8001A4DC();
}

void func_800189F8(s32 mode) {
    DrawSync(0);
    VSync(mode);
    D_8005F71C = D_8005F71C == &D_8006E078[0] ? &D_8006E078[1] : &D_8006E078[0];
    PutDispEnv(&D_8005F71C->disp);
    PutDrawEnv(&D_8005F71C->draw);
    func_8001A4DC();
}

void func_80018A64(RECT* rect) {
    *rect = D_8005F71C->draw.clip;
}

void func_80018A90(Menu* menu, s32 selected, s32 font) {
    s32 i;
    s32 brightness;
    MenuItem* title;
    MenuItem* item;

    D_8005F6D4 = 0;
    if (menu->draw != NULL) {
        menu->draw();
    }
    title = menu->items;
    if (title->sprite != 0) {
        ADD_SPRITE(title->sprite + 1000, title->x, title->y, 0xFFF1, 0x80);
    }
    for (i = 1; i < 7; i++) {
        item = (MenuItem*)(i * sizeof(MenuItem) + (s32)menu->items);
        if (item->sprite == 0 || item->visible == 0) {
            break;
        }
        brightness = 0x80;
        if (!item->enabled) {
            brightness = 0x40;
        }
        if (i == selected + 1) {
            ADD_SPRITE(item->sprite + 1050, item->x, item->y, 0xFFF1, brightness);
            ADD_SPRITE(1010, item->x - 28, item->y - 7, 0xFFF1, brightness);
            ADD_SPRITE(1011, 322 - item->x, item->y - 6, 0xFFF1, brightness);
        } else {
            ADD_SPRITE(item->sprite + 1000, item->x, item->y, 0xFFF1, brightness);
        }
    }
    func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378);
}

void func_80018D30() {
    s32 first = 1;

    func_800192BC();
    D_80045D50.selected = 0;
    while (!MENU_ITEM.visible || !MENU_ITEM.enabled) {
        D_80045D50.selected = (D_80045D50.selected + 1) % D_80045D50.menu->count;
    }
    func_800193FC();
    func_8001942C();
    while (D_80045D50.menu != NULL) {
        D_8005F6D4 = 0;
        func_80018998();
        if (!first) {
            func_8001B550();
        }
        first = 0;
        func_8001A4B4();
    }
    func_80019438();
}

void func_80018E70(Menu* menu, void (*select)(Menu* menu, s32 item)) {
    if (menu != NULL && select != NULL) {
        D_80045D50.menu = menu;
        D_80045D50.select = select;
        D_80045D50.selected = 0;
        while (!MENU_ITEM.visible || !MENU_ITEM.enabled) {
            D_80045D50.selected = (D_80045D50.selected + 1) % D_80045D50.menu->count;
        }
        func_800193FC();
    }
}

void func_80018F4C() {
    if (D_80045D50.menu != NULL) {
        if (func_800199A4() & 1) {
            D_80045D50.select(D_80045D50.menu, -1);
        } else if (func_80019908() & 1) {
            D_80045D50.select(D_80045D50.menu, D_80045D50.selected);
        } else if (func_80019B10() & 1) {
            do {
                D_80045D50.selected = (D_80045D50.selected + D_80045D50.menu->count - 1) % D_80045D50.menu->count;
            } while (!MENU_ITEM.visible || !MENU_ITEM.enabled);
        } else if (func_80019B44() & 1) {
            do {
                D_80045D50.selected = (D_80045D50.selected + 1) % D_80045D50.menu->count;
            } while (!MENU_ITEM.visible || !MENU_ITEM.enabled);
        }
        if (D_80045D50.menu != NULL) {
            func_80018A90(D_80045D50.menu, D_80045D50.selected, func_800192BC());
        }
        func_800193FC();
    }
}

s32 func_80019164() {
    return D_80045D50.menu != NULL;
}

void func_80019174() {
    D_80045D50.menu = NULL;
}

void func_80019184() {
    if (D_80045D50.menu != NULL && D_80045D50.menu->draw != NULL) {
        D_80045D50.menu->draw();
    }
}
