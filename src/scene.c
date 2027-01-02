#include "scene.h"
#include "psyq.h"
#include "vnm.h"
#include "main.h"
#include "screen.h"
#include "pad.h"
#include "pst.h"
#include "sound.h"
#include "files.h"
#include "minigame_a.h"
#include "minigame_b.h"
#include "minigame_c.h"
#include "minigame_d.h"

s32 D_8006072C;                         /* actors an event needs in place before it starts */

static VnmModule* D_800604C8;
static s32 D_800604CC;     /* floor rectangles */
static s32 D_800604D0;     /* areas */
static s32 D_800604D4;     /* edges */
static s32 D_800604D8;     /* top of the screen's visible part */
static DVECTOR D_800604DC; /* target of the walk */
static Area* D_800604E0;   /* and its area */
static DVECTOR D_800604E4; /* start of the walk */
static Area* D_800604E8;   /* and its area */
static s32 D_800604EC;     /* length of the shortest way found */
static DVECTOR D_800604F0; /* and its first stop */
static s32 D_800604F4;     /* target can be reached */

/* Positions of the items in the inventory. */
DVECTOR D_80045BB0[50] = { { 66, 191 }, { 94, 217 }, { 192, 217 }, { 159, 213 }, { 228, 49 }, { 137, 49 }, { 168, 165 },
    { 101, 55 }, { 177, 46 }, { 165, 165 }, { 202, 74 }, { 141, 53 }, { 164, 164 }, { 165, 78 }, { 167, 71 },
    { 142, 188 }, { 171, 100 }, { 250, 216 }, { 200, 72 }, { 200, 72 }, { 101, 82 }, { 67, 93 }, { 133, 87 },
    { 123, 220 }, { 199, 129 }, { 188, 192 }, { 102, 82 }, { 188, 192 }, { 99, 170 }, { 68, 126 }, { 159, 130 },
    { 102, 116 }, { 207, 157 }, { 130, 141 }, { 236, 100 }, { 102, 197 }, { 141, 186 }, { 200, 102 }, { 221, 220 },
    { 222, 188 }, { 135, 93 }, { 134, 145 }, { 96, 224 }, { 128, 224 }, { 160, 224 }, { 192, 224 }, { 224, 224 },
    { 240, 224 }, { 256, 224 }, { 0, 0 } };

/* Buttons of the inventory. */
VnmRect D_80045C78[3] = { { 97, 13, 20, 26 }, { 135, 15, 46, 25 }, { 202, 13, 20, 26 } };

/* Verbs of the menu. */
VnmRect D_80045C90[6] = { { -32, -2, 19, 27 }, { -33, -33, 19, 27 }, { 12, -2, 19, 27 }, { 13, -33, 19, 27 },
    { -10, 8, 19, 27 }, { -11, -49, 19, 27 } };

/* Step to turn from one direction to another. */
s8 D_80045CC0[8][8] = {
    { 0, 1, 1, 1, 1, -1, -1, -1 },
    { -1, 0, 1, 1, 1, 1, -1, -1 },
    { -1, -1, 0, 1, 1, 1, 1, -1 },
    { -1, -1, -1, 0, 1, 1, 1, 1 },
    { 1, -1, -1, -1, 0, 1, 1, 1 },
    { 1, 1, -1, -1, -1, 0, 1, 1 },
    { 1, 1, 1, -1, -1, -1, 0, 1 },
    { 1, 1, 1, 1, -1, -1, -1, 0 },
};

/* Direction of each standing and walking animation. */
u8 D_80045D00[12] = { 2, 6, 4, 0, 2, 6, 4, 0, 3, 1, 5, 7 };

/* Minigames (scenes 27 to 30). */
s32 (*D_80045D0C[4])(s32 first) = { func_80025A58, func_80021804, func_8002BC04, func_800280CC };

/* Scene after each movie (scenes 31 to 43). */
s32 D_80045D1C[13] = { 41, 23, 12, 4, 44, 2, 16, 4, 4, 4, 43, 12, 44 };

s32 D_8005F6EC = 0; /* D_80164DE8 is valid */
u8 D_8005F6F0[8] = { 7, 9, 4, 8, 6, 10, 5, 11 };
u8 D_8005F6F8[8] = { 3, 0, 0, 0, 2, 1, 1, 1 };
u8 D_8005F700[4] = { 15, 12, 14, 13 };

/* Play a sound of the scene. */
void func_80012270(u32 sound, s32 unused, s32 loop)
{
    u32 i;

    for (i = 0; i < D_800604C8->soundCount; i++)
    {
        if (D_800604C8->sounds[i] == sound)
        {
            func_8001AA3C(i, loop);
            break;
        }
    }
}

/* Stop a sound of the scene. */
void func_800122EC(u32 sound)
{
    u32 i;

    for (i = 0; i < D_800604C8->soundCount; i++)
    {
        if (D_800604C8->sounds[i] == sound)
        {
            func_8001A97C(i);
            break;
        }
    }
}

void func_80012364(s32 top)
{
    D_800604D8 = top + 8;
    func_80018894(0, top, 320, 240 - top);
}

void func_8001239C()
{
    func_80012D10(D_8005F6D0, &D_8005F6D4, 0x20);
}

/* Run the frames that have passed since the last call and draw the scene. */
s32 func_800123CC(GameState* saved)
{
    s32 quit = 0;
    u32 frames;
    DVECTOR pos;
    s32 x, y;
    s32 now;
    s32 a, b, c;

    if (D_8005F6C8 == 0)
    {
        D_8005F6C8 = VSync(-1) * 17;
        frames = 1;
    }
    else
    {
        now = VSync(-1) * 17;
        frames = (u32)(now - D_8005F6C8) / 17;
        D_8005F6C8 = now - (u32)(now - D_8005F6C8) % 17;
    }
    if (frames > 20)
    {
        frames = 20;
        D_8005F6C8 = VSync(-1) * 17;
    }
    if (frames == 0)
    {
        return quit;
    }
    func_800193C4(&pos);
    x = pos.vx;
    y = pos.vy;
    if ((u32)x >= 320 || (u32)y >= 240)
    {
        x = -1;
        y = -1;
    }
    a = func_80019908();
    b = func_80019970();
    c = func_800199A4();
    while (!quit && frames != 0)
    {
        quit = !func_80012960(x, y, a, b, c, saved);
        if (D_8005F6DC || !D_8005F6C8)
        {
            break;
        }
        a &= ~1;
        b &= ~1;
        c &= ~1;
        frames--;
    }
    if (!quit && !D_8005F6DC && D_8005F6C8)
    {
        quit = 1;
        if ((D_80088D20.scene >= 27 && D_80088D20.scene <= 30)
            || (func_80012D10(D_8005F6D0, &D_8005F6D4, 0x80) && func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378)))
        {
            quit = 0;
        }
    }
    D_80088D20.time = func_8001D770();
    return quit;
}

s32 func_80012630()
{
    D_80088D20.item = -1;
    D_80088D20.item2 = -1;
    D_80088D20.nextScene = 31;
    D_800604D8 = 8;
    D_80088D20.verb = 0;
    D_80088D20.scene = 0;
    return 1;
}

/* Continue a saved game. */
s32 func_80012670(GameState* saved)
{
    u32 i, j;

    D_80088D20.scene = 0;
    D_80088D20.nextScene = saved->scene;
    if (func_80017DB8(0))
    {
        D_80088D20 = *saved;
        for (i = 0; i < D_800604C8->objectCount; i++)
        {
            D_80088D20.actors[i].object = &D_800604C8->objects[i];
            if (D_80088D20.actors[i].anim != 0)
            {
                D_80088D20.actors[i].animPtr = &D_800604C8->anims[D_80088D20.actors[i].anim];
            }
        }
        if (D_800604C8->player != -1)
        {
            D_80088D20.player = &D_80088D20.actors[D_800604C8->player];
            for (i = 0; i < D_800604C8->objectCount; i++)
            {
                if (strcmp(D_80088D20.actors[i].object->name, "Beavis") == 0)
                {
                    D_80088D20.beavis = &D_80088D20.actors[i];
                    break;
                }
            }
        }
        D_80088D20.autoEventCount = 0;
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            for (j = 0; j < 8; j++)
            {
                if (D_800604C8->events[i].cond[j].op == COND_IN_REGION)
                {
                    D_80088D20.autoEvents[D_80088D20.autoEventCount] = &D_800604C8->events[i];
                    D_80088D20.autoEventCount++;
                }
            }
        }
        func_80014B78();
        for (i = 0; i < D_800604C8->loopCount; i++)
        {
            if (D_80088D20.loops[i])
            {
                func_80012270(D_800604C8->loops[i].sound, 0, 1);
            }
        }
        func_8001D73C(D_80088D20.time);
        return 1;
    }
    return 0;
}

/* Run a frame. */
s32 func_80012960(s32 x, s32 y, s32 a, s32 b, s32 c, GameState* saved)
{
    if (saved != NULL)
    {
        D_8005F6C8 = 0;
        return func_80012670(saved);
    }
    if (D_80088D20.nextScene != 0)
    {
        D_8005F6C8 = 0;
        return func_80018568();
    }
    if ((s16)x >= 0)
    {
        D_80088D20.cursor.vx = D_80088D20.scroll.vx + x;
        D_80088D20.cursor.vy = D_80088D20.scroll.vy + y;
    }
    else
    {
        D_80088D20.cursor.vx = -1;
        D_80088D20.cursor.vy = -1;
    }
    switch (D_80088D20.state)
    {
        case 0:
            D_80164DE8 = D_80088D20;
            D_8005F6EC = 1;
            if ((b & 0x8000) && x >= 0)
            {
                D_80088D20.menuPos = D_80088D20.cursor;
                if (D_80088D20.menuPos.vx - D_80088D20.scroll.vx < 33)
                {
                    D_80088D20.menuPos.vx = D_80088D20.scroll.vx + 33;
                }
                if (D_80088D20.menuPos.vx - D_80088D20.scroll.vx > 287)
                {
                    D_80088D20.menuPos.vx = D_80088D20.scroll.vx + 287;
                }
                if (D_80088D20.menuPos.vy - D_80088D20.scroll.vy < 51)
                {
                    D_80088D20.menuPos.vy = D_80088D20.scroll.vy + 51;
                }
                if (D_80088D20.menuPos.vy - D_80088D20.scroll.vy > 208)
                {
                    D_80088D20.menuPos.vy = D_80088D20.scroll.vy + 208;
                }
                D_80088D20.state = 2;
                break;
            }
            func_80013CF4(a & 1);
            func_80016978();
            break;
        case 1:
            D_80164DE8 = D_80088D20;
            D_8005F6EC = 1;
            if ((b & 1) && x >= 0)
            {
                D_80088D20.verb = 1;
            }
            func_80013734(a & 1);
            break;
        case 2:
            func_80013388();
            if (!(b & 0x8000))
            {
                if (D_80088D20.verb == 5)
                {
                    D_80088D20.pointedItem = -1;
                    D_80088D20.state = 1;
                }
                else
                {
                    D_80088D20.state = 0;
                }
            }
            break;
        case 4:
            D_80164DE8 = D_80088D20;
            D_8005F6EC = 1;
            func_80013538(a & 1);
            func_80016978();
            break;
        case 3:
        case 5:
            D_80088D20.targetKind = 1;
            D_80088D20.target = 0;
            D_80088D20.cursorSprite = D_800604C8->cursorSprites[9];
            func_80016978();
            break;
    }
    return 1;
}

/* Add the sprites of the scene to a list. */
s32 func_80012D10(DrawSprite* list, u32* count, u8 brightness)
{
    u32 n = *count;
    u32 i;
    s32 x;
    s32 held;

    if (D_80088D20.state == 1)
    {
        LIST_SPRITE(D_800604C8->cursorSprites[15], 0, 0, 0);
        if (D_80088D20.pointedItem != -1)
        {
            LIST_SPRITE(D_800604C8->cursorSprites[D_80088D20.pointedItem + 18], D_80045C78[D_80088D20.pointedItem].x,
                D_80045C78[D_80088D20.pointedItem].y, 1);
        }
        held = 0xFFF0;
        if (D_80088D20.verb == 4)
        {
            held = D_80088D20.item;
        }
        for (i = 0; i < 50; i++)
        {
            if (D_80088D20.items[i] && i != held)
            {
                LIST_SPRITE(D_800604C8->itemSprites[i * 2], D_80045BB0[i].vx, D_80045BB0[i].vy, 1);
            }
        }
    }
    else
    {
        for (i = 0; i < D_800604C8->objectCount; i++)
        {
            if (D_80088D20.actors[i].animPtr != NULL)
            {
                LIST_SPRITE(D_80088D20.actors[i].animPtr->frames[D_80088D20.actors[i].frame],
                    (D_80088D20.actors[i].x >> 16) - D_80088D20.scroll.vx,
                    (D_80088D20.actors[i].y >> 16) - D_80088D20.scroll.vy, D_80088D20.actors[i].y >> 16);
            }
        }
        for (i = 0; i < D_800604C8->layerCount; i++)
        {
            LIST_SPRITE(
                D_800604C8->layerSprites[i], -D_80088D20.scroll.vx, -D_80088D20.scroll.vy, D_800604C8->layerDepths[i]);
        }
        if (D_80088D20.state == 2)
        {
            for (i = 0; i < 6; i++)
            {
                if (i != 4)
                {
                    list[n].sprite = D_800604C8->cursorSprites[16];
                    list[n].x = D_80088D20.menuPos.vx - D_80088D20.scroll.vx + D_80045C90[i].x;
                    list[n].y = D_80088D20.menuPos.vy - D_80088D20.scroll.vy + D_80045C90[i].y;
                    list[n].depth = 499;
                    list[n].brightness = brightness;
                    if (i == D_80088D20.target)
                    {
                        list[n].sprite = D_800604C8->cursorSprites[17];
                    }
                    n++;
                }
            }
            LIST_SPRITE(D_800604C8->cursorSprites[13], D_80088D20.menuPos.vx - D_80088D20.scroll.vx,
                D_80088D20.menuPos.vy - D_80088D20.scroll.vy, 500);
            if (D_80088D20.item >= 0)
            {
                LIST_SPRITE(D_800604C8->itemSprites[D_80088D20.item * 2], D_80088D20.menuPos.vx - D_80088D20.scroll.vx,
                    D_80088D20.menuPos.vy - D_80088D20.scroll.vy + 27, 500);
            }
        }
        if (D_80088D20.state == 4)
        {
            LIST_SPRITE(D_800604C8->cursorSprites[14], 0, D_800604D8, 500);
            x = 16;
            for (i = 0; i < 50; i++)
            {
                if (D_80088D20.shownItems[i])
                {
                    LIST_SPRITE(D_800604C8->menuSprites[i], x, D_800604D8 + 36, 501);
                    x += 32;
                }
            }
        }
    }
    if (D_80088D20.cursorSprite != 0 && D_80088D20.cursor.vx >= 0)
    {
        LIST_SPRITE(D_80088D20.cursorSprite, D_80088D20.cursor.vx - D_80088D20.scroll.vx,
            D_80088D20.cursor.vy - D_80088D20.scroll.vy, 1000);
    }
    if (n > 272)
    {
        func_80011BA0("FatalError: DrawList too small (SprNum:%d max:%d)", n, 272);
        D_8005F6CC = 0;
        n = 272;
    }
    *count = n;
    return 1;
}

/* Verb menu. */
void func_80013388()
{
    VnmRect rect;
    u32 i;
    u32 verb;

    D_80088D20.target = 99;
    if (D_80088D20.cursor.vx < 0)
    {
        D_80088D20.cursorSprite = 0;
        return;
    }
    for (i = 0; i < 6; i++)
    {
        rect = D_80045C90[i];
        rect.x += D_80088D20.menuPos.vx;
        rect.y += D_80088D20.menuPos.vy;
        if (IN_RECT(&D_80088D20.cursor, &rect))
        {
            if (i != 4 || D_80088D20.item >= 0)
            {
                D_80088D20.verb = i;
                D_80088D20.target = i;
            }
            break;
        }
    }
    verb = D_80088D20.verb;
    switch (verb)
    {
        case 0:
        case 1:
        case 2:
        case 3:
            D_80088D20.cursorSprite = D_800604C8->cursorSprites[verb * 2];
            break;
        case 4:
            D_80088D20.cursorSprite = D_800604C8->itemSprites[D_80088D20.item * 2];
            break;
        case 5:
            D_80088D20.cursorSprite = D_800604C8->cursorSprites[8];
            break;
    }
}

/* Choice of an item shown at the top of the screen. */
void func_80013538(s32 click)
{
    u32 i;
    s32 column;

    if (D_80088D20.cursor.vx < 0)
    {
        D_80088D20.cursorSprite = 0;
        D_80088D20.targetKind = 0;
        return;
    }
    if (D_80088D20.cursor.vy > (u32)(D_800604D8 + 32))
    {
        D_80088D20.cursorSprite = D_800604C8->cursorSprites[10];
        D_80088D20.targetKind = 1;
        D_80088D20.target = 0;
        if (click)
        {
            D_80088D20.state = 0;
        }
        return;
    }
    column = (D_80088D20.cursor.vx - D_80088D20.scroll.vx) >> 5;
    if (column >= D_80088D20.commandIndex)
    {
        D_80088D20.cursorSprite = D_800604C8->cursorSprites[4];
        D_80088D20.targetKind = 1;
        D_80088D20.target = 0;
        return;
    }
    D_80088D20.cursorSprite = D_800604C8->cursorSprites[5];
    D_80088D20.targetKind = 4;
    for (i = 0; i < 50; i++)
    {
        if (D_80088D20.shownItems[i])
        {
            if (column == 0)
            {
                D_80088D20.target = i;
                break;
            }
            column--;
        }
    }
    if (click)
    {
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            if (func_800177F4(D_800604C8->events[i].cond))
            {
                D_80088D20.event = &D_800604C8->events[i];
                D_80088D20.cursorSprite = 0;
                D_80088D20.state = 5;
                break;
            }
        }
    }
}

/* Inventory. */
void func_80013734(s32 click)
{
    VnmRect rect;
    DVECTOR pos;
    u32 i;
    s32 held;

    if (D_80088D20.cursor.vx < 0)
    {
        D_80088D20.cursorSprite = 0;
        D_80088D20.targetKind = 0;
        return;
    }
    if (D_80088D20.verb != 0 && D_80088D20.verb != 1 && D_80088D20.verb != 4)
    {
        D_80088D20.verb = 1;
    }
    pos.vx = D_80088D20.cursor.vx - D_80088D20.scroll.vx;
    pos.vy = D_80088D20.cursor.vy - D_80088D20.scroll.vy;
    if (pos.vx < 40 || pos.vx > 280)
    {
        D_80088D20.cursorSprite = D_800604C8->cursorSprites[10];
        D_80088D20.targetKind = 1;
        D_80088D20.target = 0;
        if (click)
        {
            D_80088D20.state = 0;
            func_8001A7AC();
        }
        return;
    }
    D_80088D20.pointedItem = -1;
    for (i = 0; i < 3; i++)
    {
        if (IN_RECT(&pos, &D_80045C78[i]))
        {
            D_80088D20.pointedItem = i;
            switch (i)
            {
                case 0:
                    if (click)
                    {
                        D_80088D20.verb = 0;
                    }
                    break;
                case 1:
                    D_80088D20.cursorSprite = D_800604C8->cursorSprites[10];
                    D_80088D20.targetKind = 1;
                    D_80088D20.target = 0;
                    if (click)
                    {
                        D_80088D20.state = 0;
                        func_8001A7AC();
                    }
                    return;
                case 2:
                    if (click)
                    {
                        D_80088D20.verb = 1;
                    }
                    break;
            }
        }
    }
    held = 0xFFF0;
    if (D_80088D20.verb == 4)
    {
        held = D_80088D20.item;
    }
    D_80088D20.targetKind = 1;
    for (i = 0; i < 50; i++)
    {
        if (D_80088D20.items[i] && i != held)
        {
            rect.x = D_80045BB0[i].vx + D_800604C8->itemRects[i * 2].x;
            rect.y = D_80045BB0[i].vy + D_800604C8->itemRects[i * 2].y;
            rect.w = D_800604C8->itemRects[i * 2].w;
            rect.h = D_800604C8->itemRects[i * 2].h;
            if (IN_RECT(&pos, &rect))
            {
                D_80088D20.targetKind = 7;
                D_80088D20.target = i;
                break;
            }
        }
    }
    if (D_80088D20.targetKind == 7)
    {
        if (click)
        {
            switch (D_80088D20.verb)
            {
                case 0:
                    func_8001A7AC();
                    func_8001A65C(D_80088D20.target + 10000);
                    break;
                case 1:
                    D_80088D20.verb = 4;
                    D_80088D20.item = D_80088D20.target;
                    D_80088D20.cursorSprite = D_800604C8->itemSprites[D_80088D20.target * 2];
                    break;
                case 4:
                    if ((D_80088D20.item == 22 && D_80088D20.target == 39)
                        || (D_80088D20.item == 39 && D_80088D20.target == 22))
                    {
                        D_80088D20.items[22] = 0;
                        D_80088D20.items[39] = 0;
                        D_80088D20.items[40] = 1;
                        D_80088D20.verb = 4;
                        D_80088D20.item = 40;
                        D_80088D20.cursorSprite = D_800604C8->itemSprites[40];
                    }
                    if ((D_80088D20.item == 25 && D_80088D20.target == 26)
                        || (D_80088D20.item == 26 && D_80088D20.target == 25))
                    {
                        D_80088D20.items[26] = 0;
                        D_80088D20.items[25] = 0;
                        D_80088D20.items[27] = 1;
                        D_80088D20.verb = 4;
                        D_80088D20.item = 27;
                        D_80088D20.cursorSprite = D_800604C8->itemSprites[27];
                    }
            }
        }
        else
        {
            switch (D_80088D20.verb)
            {
                case 0:
                    D_80088D20.cursorSprite = D_800604C8->cursorSprites[1];
                    break;
                case 1:
                    D_80088D20.cursorSprite = D_800604C8->cursorSprites[3];
                    break;
                case 4:
                    D_80088D20.cursorSprite = D_800604C8->itemSprites[D_80088D20.item * 2 + 1];
                    break;
            }
        }
    }
    else if (D_80088D20.verb < 4)
    {
        D_80088D20.cursorSprite = D_800604C8->cursorSprites[D_80088D20.verb * 2];
    }
    else
    {
        D_80088D20.cursorSprite = D_800604C8->itemSprites[D_80088D20.item * 2];
    }
}

/* Find what the cursor points at; a click starts an event or a walk. */
void func_80013CF4(s32 click)
{
    VnmRect rect;
    VnmRect* area;
    u32 i;
    u32 verb;
    s32 bottom;
    s32 none;

    if (D_80088D20.cursor.vx < 0)
    {
        D_80088D20.cursorSprite = 0;
        D_80088D20.targetKind = 0;
        return;
    }
    bottom = 0;
    D_80088D20.targetKind = 1;
    for (i = 0; i < 256; i++)
    {
        if (D_80088D20.actors[i].animPtr != NULL
            && D_80088D20.actors[i].animPtr->hit[D_80088D20.actors[i].frame].w != 0)
        {
            rect.x = D_80088D20.actors[i].animPtr->hit[D_80088D20.actors[i].frame].x + (D_80088D20.actors[i].x >> 16);
            rect.y = D_80088D20.actors[i].animPtr->hit[D_80088D20.actors[i].frame].y + (D_80088D20.actors[i].y >> 16);
            rect.w = D_80088D20.actors[i].animPtr->hit[D_80088D20.actors[i].frame].w;
            rect.h = D_80088D20.actors[i].animPtr->hit[D_80088D20.actors[i].frame].h;
            if (IN_RECT(&D_80088D20.cursor, &rect) && (D_80088D20.actors[i].y >> 16) >= bottom)
            {
                bottom = D_80088D20.actors[i].y >> 16;
                D_80088D20.targetKind = 2;
                D_80088D20.target = i;
            }
        }
    }
    for (i = 0; i < D_800604C8->regionCount; i++)
    {
        if (IN_RECT(&D_80088D20.cursor, &D_800604C8->regions[i].rect)
            && D_800604C8->regions[i].rect.y + D_800604C8->regions[i].rect.h >= bottom)
        {
            bottom = D_800604C8->regions[i].rect.y + D_800604C8->regions[i].rect.h;
            D_80088D20.targetKind = 3;
            D_80088D20.target = i;
        }
    }
    verb = D_80088D20.verb;
    if (verb < 4)
    {
        D_80088D20.cursorSprite = D_800604C8->cursorSprites[verb * 2];
    }
    else
    {
        D_80088D20.cursorSprite = D_800604C8->itemSprites[D_80088D20.item * 2];
    }
    none = 1;
    if (D_80088D20.targetKind == 2 || D_80088D20.targetKind == 3)
    {
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            if (func_800177F4(D_800604C8->events[i].cond))
            {
                none = 0;
                if (click)
                {
                    D_80088D20.event = &D_800604C8->events[i];
                    D_80088D20.state = 3;
                    D_80088D20.cursorSprite = 0;
                    if (D_80088D20.verb == 2)
                    {
                        D_80088D20.item2 = D_80088D20.target;
                    }
                    if (D_80088D20.player != NULL)
                    {
                        D_80088D20.player->target.vx = -1;
                        D_80088D20.player->steps = 0;
                    }
                }
                else
                {
                    verb = D_80088D20.verb;
                    if (verb < 4)
                    {
                        D_80088D20.cursorSprite = D_800604C8->cursorSprites[verb * 2 + 1];
                    }
                    else
                    {
                        s32 item = D_80088D20.item;
                        D_80088D20.cursorSprite = D_800604C8->itemSprites[item * 2 + 1];
                    }
                }
                break;
            }
        }
    }
    if (none && D_80088D20.player != NULL && D_80088D20.player->animPtr != NULL
        && D_80088D20.cursor.vx - D_80088D20.scroll.vx < 16 && D_80088D20.background != 0)
    {
        D_80088D20.background--;
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            if (func_8001769C(D_800604C8->events[i].cond, D_80088D20.background + 1))
            {
                none = 0;
                if (click)
                {
                    D_80088D20.event = &D_800604C8->events[i];
                    D_80088D20.cursorSprite = 0;
                    D_80088D20.state = 3;
                    D_80088D20.player->target.vx = -1;
                    D_80088D20.player->steps = 0;
                }
                else
                {
                    D_80088D20.targetKind = 5;
                    D_80088D20.cursorSprite = D_800604C8->cursorSprites[12];
                }
                break;
            }
        }
        D_80088D20.background++;
    }
    if (none && D_80088D20.player != NULL && D_80088D20.player->animPtr != NULL
        && D_80088D20.cursor.vx - D_80088D20.scroll.vx >= 304 && D_80088D20.background < 4)
    {
        D_80088D20.background++;
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            if (func_8001769C(D_800604C8->events[i].cond, D_80088D20.background - 1))
            {
                none = 0;
                if (click)
                {
                    D_80088D20.event = &D_800604C8->events[i];
                    D_80088D20.cursorSprite = 0;
                    D_80088D20.state = 3;
                    D_80088D20.player->target.vx = -1;
                    D_80088D20.player->steps = 0;
                }
                else
                {
                    D_80088D20.targetKind = 5;
                    D_80088D20.cursorSprite = D_800604C8->cursorSprites[11];
                }
                break;
            }
        }
        D_80088D20.background--;
    }
    if (none && D_80088D20.player != NULL && D_80088D20.player->animPtr != NULL)
    {
        D_80088D20.walkTarget = D_80088D20.cursor;
        do
        {
            i = D_800604CC;
            area = D_80061C78;
            while (i != 0)
            {
                if (IN_RECT(&D_80088D20.walkTarget, area))
                {
                    break;
                }
                area++;
                i--;
            }
            if (i != 0)
            {
                if (D_80088D20.walkTarget.vy != D_80088D20.cursor.vy)
                {
                    D_80088D20.walkTarget.vy = area->y;
                }
                break;
            }
            D_80088D20.walkTarget.vy += 4;
        } while (D_80088D20.walkTarget.vy < 240);
        if (D_80088D20.beavis->animPtr != NULL)
        {
            rect.w = D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].w;
            rect.h = D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].h;
            if (rect.w != 0 && rect.h != 0)
            {
                rect.x = D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].x + (D_80088D20.beavis->x >> 16);
                rect.y =
                    D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].y + (D_80088D20.beavis->y >> 16) + 1;
                if (IN_RECT(&D_80088D20.walkTarget, &rect))
                {
                    D_80088D20.walkTarget.vy = rect.y + rect.h;
                }
            }
        }
        if (D_80088D20.walkTarget.vy < 240)
        {
            if (func_80015E18(D_80088D20.walkTarget))
            {
                if (click)
                {
                    D_80088D20.player->target = D_80088D20.walkTarget;
                    D_80088D20.player->steps = 0;
                }
                for (i = 0; i < D_800604C8->exitCount; i++)
                {
                    if (IN_RECT(&D_80088D20.walkTarget, &D_800604C8->exits[i].rect))
                    {
                        D_80088D20.targetKind = 6;
                        D_80088D20.target = i;
                        D_80088D20.cursorSprite = D_800604C8->cursorSprites[10];
                        break;
                    }
                }
            }
            else
            {
                D_80088D20.walkTarget.vx = -1;
                D_80088D20.walkTarget.vy = -1;
            }
        }
        else
        {
            D_80088D20.walkTarget.vx = -1;
            D_80088D20.walkTarget.vy = -1;
        }
    }
}

/* Whether the cursor is over the floor. */
s32 func_8001473C(DVECTOR unused)
{
    s32 pad[1];
    u32 i;

    for (i = 0; i < D_800604C8->walkAreaCount; i++)
    {
        if (IN_RECT(&D_80088D20.cursor, &D_800604C8->walkAreas[i]))
        {
            return 1;
        }
    }
    return 0;
}

/* Area a point is in. */
Area* func_800147F8(DVECTOR pos)
{
    s32 n = D_800604D0;
    Area* area = D_80062878;

    while (n != 0)
    {
        if (IN_RECT(&pos, &area->rect))
        {
            return area;
        }
        n--;
        area++;
    }
    return NULL;
}

/* Overlap of two rectangles. */
s32 func_8001488C(VnmRect* a, VnmRect* b, VnmRect* out)
{
    s16 x0, y0, x1, y1;
    s16 b1;

    x0 = MAX(a->x, b->x);
    b1 = b->x + b->w;
    x1 = a->x + a->w;
    if (b1 < x1)
    {
        x1 = b1;
    }
    if (x1 > x0)
    {
        y0 = MAX(a->y, b->y);
        b1 = b->y + b->h;
        y1 = a->y + a->h;
        if (b1 < y1)
        {
            y1 = b1;
        }
        if (y1 > y0)
        {
            out->x = x0;
            out->y = y0;
            out->w = x1 - x0;
            out->h = y1 - y0;
            return 1;
        }
    }
    return 0;
}

/* Cut rectangle a out of b. Returns how many rectangles are left. */
s32 func_800149B0(VnmRect* a, VnmRect* b, VnmRect* out)
{
    VnmRect cut;
    s32 count;

    if (func_8001488C(a, b, &cut))
    {
        count = 0;
        out->w = b->w;
        out->h = cut.y - b->y;
        if (out->w != 0 && out->h != 0)
        {
            out->x = b->x;
            out->y = b->y;
            out++;
            count++;
        }
        out->w = cut.x - b->x;
        out->h = cut.h;
        if (out->w != 0 && out->h != 0)
        {
            out->x = b->x;
            out->y = cut.y;
            out++;
            count++;
        }
        out->w = b->w - cut.x + b->x - cut.w;
        out->h = cut.h;
        if (out->w != 0 && out->h != 0)
        {
            out->x = cut.x + cut.w;
            out->y = cut.y;
            out++;
            count++;
        }
        out->w = b->w;
        out->h = b->h - cut.y + b->y - cut.h;
        if (out->w != 0 && out->h != 0)
        {
            out->x = b->x;
            out->y = cut.y + cut.h;
            count++;
        }
    }
    else
    {
        *out = *b;
        count = 1;
    }
    return count;
}

/* Split the floor into rectangles around the objects that stand on it. */
void func_80014B78()
{
    VnmRect rect;
    Actor* actor = D_80088D20.actors;
    VnmRect* from = D_800604C8->walkAreas;
    VnmRect* to = D_80062078;
    VnmRect* in;
    VnmRect* out;
    s32 i;
    s32 n;
    s32 count;

    i = D_800604C8->objectCount;
    D_800604CC = D_800604C8->walkAreaCount;
    while (i != 0)
    {
        if (actor->animPtr != NULL && actor != D_80088D20.player && actor != D_80088D20.beavis)
        {
            rect.w = actor->animPtr->base[actor->frame].w;
            rect.h = actor->animPtr->base[actor->frame].h;
            if (rect.w != 0 && rect.h != 0)
            {
                rect.x = actor->animPtr->base[actor->frame].x + (actor->x >> 16);
                rect.y = actor->animPtr->base[actor->frame].y + (actor->y >> 16);
                in = from;
                out = to;
                n = D_800604CC;
                D_800604CC = 0;
                while (n != 0)
                {
                    count = func_800149B0(&rect, in, out);
                    in++;
                    out += count;
                    D_800604CC += count;
                    n--;
                }
                if (to == D_80062078)
                {
                    from = to;
                    to = D_80062478;
                }
                else
                {
                    from = D_80062478;
                    to = D_80062078;
                }
            }
        }
        actor++;
        i--;
    }
    memcpy(D_80061C78, from, D_800604CC * sizeof(VnmRect));
}

/* Build the graph of the floor for an actor. */
void func_80014D58(Actor* actor)
{
    DVECTOR pos;
    VnmRect rect;
    VnmRect* in;
    VnmRect* out;
    VnmRect* from;
    Area* area;
    Area* other;
    Edge* edge;
    s32 i, j;
    s32 count;
    s32 blocked;
    s16 start, from2, end, length;
    s32 x;

    pos.vx = actor->x >> 16;
    pos.vy = actor->y >> 16;
    blocked = 0;
    if (actor == D_80088D20.player)
    {
        if (D_80088D20.beavis->animPtr != NULL)
        {
            rect.w = D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].w;
            rect.h = D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].h;
            if (rect.w != 0 && rect.h != 0)
            {
                rect.x = D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].x + (D_80088D20.beavis->x >> 16);
                rect.y =
                    D_80088D20.beavis->animPtr->base[D_80088D20.beavis->frame].y + (D_80088D20.beavis->y >> 16) + 1;
                blocked = 1;
            }
        }
    }
    else
    {
#ifdef PLATFORM_PC
        /* the PS1 looks at the size before it has it: at whatever the stack had */
        rect.w = rect.h = 0;
        if (D_80088D20.player->animPtr != NULL)
        {
            rect.w = D_80088D20.player->animPtr->base[D_80088D20.player->frame].w;
            rect.h = D_80088D20.player->animPtr->base[D_80088D20.player->frame].h;
        }
#endif
        if (D_80088D20.player->animPtr != NULL && rect.w != 0 && rect.h != 0)
        {
            rect.w = D_80088D20.player->animPtr->base[D_80088D20.player->frame].w;
            rect.h = D_80088D20.player->animPtr->base[D_80088D20.player->frame].h;
            rect.x = D_80088D20.player->animPtr->base[D_80088D20.player->frame].x + (D_80088D20.player->x >> 16);
            rect.y = D_80088D20.player->animPtr->base[D_80088D20.player->frame].y + (D_80088D20.player->y >> 16) + 1;
            blocked = 1;
        }
    }
    from = D_80061C78;
    D_800604D0 = D_800604CC;
    if (blocked && !IN_RECT(&pos, &rect))
    {
        in = from;
        out = D_80062078;
        j = D_800604D0;
        D_800604D0 = 0;
        while (j != 0)
        {
            count = func_800149B0(&rect, in++, out);
            out += count;
            D_800604D0 += count;
            j--;
        }
        from = D_80062078;
    }
    i = D_800604D0;
    area = D_80062878;
    while (i != 0)
    {
        area->rect.x = from->x;
        area->rect.y = from->y;
        area->rect.w = from->w;
        area->rect.h = from->h;
        area->visited = 0;
        area->linkCount = 0;
        area++;
        from++;
        i--;
    }
    edge = D_8006D078;
    i = D_800604D0;
    area = D_80062878;
    D_800604D4 = 0;
    while (i != 0)
    {
        pos.vx = area->rect.x + area->rect.w;
        pos.vy = area->rect.y + area->rect.h;
        j = D_800604D0;
        other = D_80062878;
        while (j != 0)
        {
            if (area != other)
            {
                if (other->rect.y == pos.vy)
                {
                    start = MAX(area->rect.x, other->rect.x);
                    x = start;
                    from2 = x;
                    end = MIN(pos.vx, other->rect.x + other->rect.w);
                    if (x < end)
                    {
                        length = end - x;
                        edge->vertical = 0;
                        edge->x = from2;
                        edge->length = length;
                        edge->y = pos.vy - 1;
                        edge->middle.vx = x + edge->length / 2;
                        edge->middle.vy = edge->y;
                        edge++;
                        edge->vertical = 0;
                        edge->x = from2;
                        edge->length = length;
                        edge->y = pos.vy;
                        edge->middle.vx = x + edge->length / 2;
                        edge->middle.vy = edge->y;
                        edge++;
                        area->near[area->linkCount] = edge - 2;
                        area->far[area->linkCount] = edge - 1;
                        area->links[area->linkCount] = other;
                        area->linkCount++;
                        other->near[other->linkCount] = edge - 1;
                        other->far[other->linkCount] = edge - 2;
                        D_800604D4 += 2;
                        other->links[other->linkCount] = area;
                        other->linkCount++;
                    }
                }
                if (other->rect.x == pos.vx)
                {
                    start = MAX(area->rect.y, other->rect.y);
                    x = start;
                    from2 = x;
                    end = MIN(pos.vy, other->rect.y + other->rect.h);
                    if (x < end)
                    {
                        length = end - x;
                        edge->vertical = 1;
                        edge->y = from2;
                        edge->length = length;
                        edge->x = pos.vx - 1;
                        edge->middle.vy = x + edge->length / 2;
                        edge->middle.vx = edge->x;
                        edge++;
                        edge->vertical = 1;
                        edge->y = from2;
                        edge->length = length;
                        edge->x = pos.vx;
                        edge->middle.vy = x + edge->length / 2;
                        edge->middle.vx = edge->x;
                        edge++;
                        area->near[area->linkCount] = edge - 2;
                        area->far[area->linkCount] = edge - 1;
                        area->links[area->linkCount] = other;
                        area->linkCount++;
                        other->near[other->linkCount] = edge - 1;
                        other->far[other->linkCount] = edge - 2;
                        D_800604D4 += 2;
                        other->links[other->linkCount] = area;
                        other->linkCount++;
                    }
                }
            }
            j--;
            other++;
        }
        i--;
        area++;
    }
}

/* Whether the line from a to b crosses an edge. */
s32 func_80015400(DVECTOR a, DVECTOR b, Edge* edge)
{
    s32 dx, dy;
    s32 at;

    if (edge->vertical)
    {
        dx = b.vx - a.vx;
        dy = b.vy - a.vy;
        if (dx != 0)
        {
            at = a.vy + dy * (edge->x - a.vx) / dx;
        }
        else
        {
            at = 0x7FFFFFFF;
        }
        at -= edge->y;
        if (at < 0)
            return 0;
        return at < edge->length;
    }
    else
    {
        dx = b.vx - a.vx;
        dy = b.vy - a.vy;
        if (dy != 0)
        {
            at = a.vx + dx * (edge->y - a.vy) / dy;
        }
        else
        {
            at = 0x7FFFFFFF;
        }
        at -= edge->x;
        if (at >= 0)
            return at < edge->length;
        return 0;
    }
}

/* Distance between two points. */
s32 func_80015548(DVECTOR a, DVECTOR b)
{
    u32 square;
    u32 distance;

    s32 dx, dy;

    dx = a.vx - b.vx;
    dx *= dx;
    dy = a.vy - b.vy;
    dy = dy * dy;
    dx += dy;
    func_8001D55C(dx, &square);
    func_8001D608(square, &square);
    func_8001D568(square, &distance);
    return distance;
}

/* A way to the target was found: if it is the shortest, find the farthest
 * point on it that can be reached in a straight line. */
void func_800155C0(u32 count)
{
    DVECTOR last;
    DVECTOR pos;
    u32 length;
    u32 i;
    s32 d, e;
    Edge** edge;
    Edge** edges;

    pos = D_800604E4;
    length = 0;
    for (i = 0; i < count; i += 2)
    {
        last = pos;
        pos = D_8006DC78[i]->middle;
        length += func_80015548(pos, last);
    }
    length += func_80015548(pos, D_800604DC);
    if (length < D_800604EC)
    {
        D_800604EC = length;
        pos = D_800604DC;
        edges = D_8006DC78;
        edge = &edges[count];
        while (1)
        {
            for (i = 0; i < count; i++)
            {
                if (!func_80015400(D_800604E4, pos, edges[i]))
                {
                    break;
                }
            }
            if (i == count)
            {
                break;
            }
            edge--;
            count--;
            pos.vx = (*edge)->x;
            pos.vy = (*edge)->y;
            if ((*edge)->vertical)
            {
                last.vx = pos.vx;
                last.vy = pos.vy + (*edge)->length - 1;
            }
            else
            {
                last.vx = pos.vx + (*edge)->length - 1;
                last.vy = pos.vy;
            }
            i = pos.vx - D_800604DC.vx;
            i = i * i;
            d = pos.vy - D_800604DC.vy;
            d = d * d;
            i += d;
            d = last.vx - D_800604DC.vx;
            d = d * d;
            e = last.vy - D_800604DC.vy;
            e = e * e;
            d += e;
            if ((u32)d < i)
            {
                pos = last;
            }
        }
        D_800604F0 = pos;
    }
}

/* Try every way to the target. */
void func_80015864(Area* area, u32 count)
{
    u32 i;
    Area* next;

    if (area == D_800604E0)
    {
        func_800155C0(count);
        return;
    }
    if (D_800604C8->width > 320 && count > 20)
    {
        return;
    }
    area->visited = 1;
    for (i = 0; i < area->linkCount; i++)
    {
        next = area->links[i];
        if (!next->visited)
        {
            D_8006DC78[count] = area->near[i];
            D_8006DC78[count + 1] = area->far[i];
            func_80015864(next, count + 2);
        }
    }
    area->visited = 0;
}

/* Set the speed of an actor to walk to a point. */
void func_80015968(Actor* actor, DVECTOR target, s32 speed)
{
    u32 one, sixty;
    u32 fx, fy;
    u32 square, distance;
    u32 fspeed, time;
    u32 steps;
    s32 dx, dy;
    s32 signX, signY;
    s32 sum;

    func_8001D55C(0x10000, &one);
    func_8001D55C(120, &sixty);
    dx = target.vx - (actor->x >> 16);
    dy = target.vy - (actor->y >> 16);
    if (dx < 0)
    {
        signX = -1;
        dx = -dx;
    }
    else
    {
        signX = 1;
    }
    if (dy < 0)
    {
        signY = -1;
        dy = -dy;
    }
    else
    {
        signY = 1;
    }
    func_8001D55C(dx, &fx);
    func_8001D55C(dy, &fy);
    sum = dx * dx;
    sum += dy * dy;
    func_8001D55C(sum, &square);
    func_8001D608(square, &distance);
    func_8001D55C(speed, &fspeed);
    func_8001D5A4(fspeed, sixty, &fspeed);
    time = fspeed;
    func_8001D580(fspeed, fx, &time);
    func_8001D5A4(time, distance, &time);
    func_8001D574(time, fspeed, &time);
    func_8001D5A4(distance, time, &distance);
    func_8001D568(distance, &steps);
    actor->steps = steps;
    do
    {
        func_8001D5A4(fx, distance, &fx);
        func_8001D5A4(fy, distance, &fy);
        func_8001D580(fx, one, &fx);
        func_8001D580(fy, one, &fy);
        func_8001D568(fx, &dx);
        func_8001D568(fy, &dy);
    } while (0);
    actor->dx = dx * signX;
    actor->dy = dy * signY;
    actor->x = (actor->x & 0xFFFF0000) | 0x8000;
    actor->y = (actor->y & 0xFFFF0000) | 0x8000;
}

/* Start the walk of an actor to its target. */
void func_80015BB8(Actor* actor)
{
    if (actor != D_80088D20.player && actor != D_80088D20.beavis)
    {
        func_80011BA0("FatalError: Object '%s' tried to Walk", actor->object);
        D_8005F6CC = 0;
        return;
    }
    func_80014D58(actor);
    D_800604E4.vx = actor->x >> 16;
    D_800604E4.vy = actor->y >> 16;
    D_800604E8 = func_800147F8(D_800604E4);
    if (D_800604E8 == NULL)
    {
        func_80011BA0("FatalError: Object '%s' not in Walk Area (%d,%d)", actor->object, D_800604E4.vx, D_800604E4.vy);
        D_8005F6CC = 0;
        return;
    }
    D_800604DC = actor->target;
    D_800604E0 = func_800147F8(D_800604DC);
    if (D_800604E0 == NULL)
    {
        return;
    }
    if (D_800604E8 != D_800604E0)
    {
        D_800604EC = -1;
        func_80015864(D_800604E8, 0);
        if (D_800604EC >= 0)
        {
            D_800604DC = D_800604F0;
        }
        else
        {
            D_800604DC = D_800604E4;
        }
    }
    func_80015968(actor, D_800604DC, actor->object->speed);
}

/* Look for any way to the target. */
void func_80015D3C(Area* area, u32 count)
{
    u32 i;

    if (area == D_800604E0)
    {
        D_800604F4 = 1;
        return;
    }
    if (D_800604C8->width > 320 && count > 20)
    {
        return;
    }
    area->visited = 1;
    for (i = 0; i < area->linkCount; i++)
    {
        if (!area->links[i]->visited)
        {
            func_80015D3C(area->links[i], count + 2);
            if (D_800604F4)
            {
                return;
            }
        }
    }
    area->visited = 0;
}

/* Whether the player can walk to a point. */
s32 func_80015E18(DVECTOR target)
{
    DVECTOR pos;

    D_800604F4 = 0;
    func_80014D58(D_80088D20.player);
    pos.vx = D_80088D20.player->x >> 16;
    pos.vy = D_80088D20.player->y >> 16;
    D_800604E8 = func_800147F8(pos);
    if (D_800604E8 != NULL)
    {
        D_800604E0 = func_800147F8(target);
        if (D_800604E0 != NULL)
        {
            func_80015D3C(D_800604E8, 0);
        }
    }
    return D_800604F4;
}

/* Run a command of an event. Returns 0 at the end of the list. */
s32 func_80015EBC(VnmCommand* command)
{
    u32 i;
    Actor* placed;
    Actor* actor;
    VnmAnim* anim;

    switch (command->op)
    {
        case CMD_MOVE:
            func_80015968(&D_80088D20.actors[command->object], command->pos, command->arg);
            break;
        case CMD_PLACE:
            placed = &D_80088D20.actors[command->object];
            placed->x = command->pos.vx << 16;
            placed->y = command->pos.vy << 16;
            placed->dx = 0;
            placed->dy = 0;
            placed->steps = 0;
            break;
        case CMD_ANIM:
            actor = &D_80088D20.actors[command->object];
            if (command->arg != 0)
            {
                anim = &D_800604C8->anims[command->arg];
                if (command->time != 0 || anim != actor->animPtr)
                {
                    actor->frame = anim->count - 1;
                    actor->animPtr = anim;
                    actor->anim = command->arg;
                    actor->timer = 1;
                }
            }
            else
            {
                actor->animPtr = NULL;
                actor->anim = 0;
                actor->timer = 0;
                actor->frame = 0;
            }
            break;
        case CMD_BACKGROUND:
            D_80088D20.background = command->arg;
            D_80088D20.scrollTarget = D_800604C8->backgrounds[command->arg].scroll;
            func_800171C4();
            break;
        case CMD_SPEECH:
            if (func_8001A65C(command->arg))
            {
                D_80088D20.speech[0] = command->arg;
                D_80088D20.speech[3] = 1;
                D_80088D20.speech[2] = 0;
            }
            break;
        case CMD_SOUND:
            func_80012270(command->arg, 0, 0);
            break;
        case CMD_LOOP_START:
            for (i = 0; D_800604C8->loops[i].sound != command->arg; i++)
            {
            }
            if (!D_80088D20.loops[i])
            {
                D_80088D20.loops[i] = 1;
                func_80012270(command->arg, 0, 1);
            }
            break;
        case CMD_LOOP_STOP:
            for (i = 0; D_800604C8->loops[i].sound != command->arg; i++)
            {
            }
            D_80088D20.loops[i] = 0;
            func_800122EC(command->arg);
            break;
        case CMD_END:
            if (D_80088D20.speech[0])
            {
                func_8001A7AC();
            }
            return 0;
    }
    return 1;
}

/* Set the animation of an actor. */
static inline void setAnim(Actor* actor, VnmAnim* anim, u32 index)
{
    if (anim != NULL)
    {
        actor->animPtr = anim;
        actor->anim = index;
        actor->frame = anim->count - 1;
        actor->animPtr = anim;
        actor->timer = 1;
    }
    else
    {
        actor->animPtr = NULL;
        actor->anim = 0;
        actor->timer = 0;
        actor->frame = 0;
    }
}

/* Animate a walking or standing actor. */
void func_800161AC(Actor* actor)
{
    s32 dx, dy;
    u8 direction;
    u32 index;
    VnmAnim* anim;

    if (actor->steps != 0 && (actor->dx != 0 || actor->dy != 0))
    {
        dx = actor->dx;
        dy = actor->dy;
        if (abs(dx) > abs(dy))
        {
            direction = dx < 0 ? 2 : 6;
        }
        else
        {
            direction = dy < 0 ? 4 : 0;
        }
        actor->direction = direction;
        index = actor->object->anims[D_8005F6F8[direction]];
        actor->turn = 0;
        actor->delay = 0;
    }
    else
    {
        index = actor->object->anims[D_8005F6F0[actor->direction]];
    }
    if (index != 0)
    {
        anim = &D_800604C8->anims[index];
    }
    else
    {
        anim = NULL;
    }
    if (anim != actor->animPtr)
    {
        setAnim(actor, anim, index);
    }
}

/* Turn an actor a step. */
void func_800162E4(Actor* actor)
{
    s32 turn;
    s8 step;
    u32 index;
    VnmAnim* anim;

    if (actor->delay == 0)
    {
        turn = actor->turn & 0x7F;
        step = D_80045CC0[actor->direction][turn];
        if (step != 0)
        {
            actor->direction = (actor->direction + step) & 7;
            index = actor->object->anims[D_8005F6F0[actor->direction]];
            if (index == 0)
            {
                func_80011BA0("Tried to turn Object without Turn Anim (0 DefaultAnimIndex)");
                D_8005F6CC = 0;
                return;
            }
            anim = &D_800604C8->anims[index];
            if (anim == NULL)
            {
                func_80011BA0("Tried to turn Object without Turn Anim (Anim NULL Ptr)");
                D_8005F6CC = 0;
                return;
            }
            actor->delay = 4;
            setAnim(actor, anim, index);
        }
        else
        {
            actor->turn = 0;
        }
    }
    else
    {
        actor->delay--;
    }
}

/* Find the direction of each actor from its animation. */
void func_800163F4()
{
    u32 i;
    s32 n;
    Actor* actor;

    n = D_800604C8->objectCount;
    actor = D_80088D20.actors;
    while (n != 0)
    {
        actor->direction = 0;
        if (actor->animPtr != NULL)
        {
            for (i = 0; i < 12; i++)
            {
                if (actor->object->anims[i] == actor->anim)
                {
                    actor->direction = D_80045D00[i];
                    break;
                }
            }
        }
        n--;
        actor++;
    }
}

/* Bring the actors of the next event to where it starts. Returns 1 when they are there. */
s32 func_80016484()
{
    u32 i, j;
    s32 ready;
    VnmCommand* command;
    Actor* actor;
    DVECTOR pos;

    if (D_8006072C == 0)
    {
        for (command = D_80088D20.event->commands; command->time == 0; command++)
        {
            if (command->op == CMD_PLACE || command->op == CMD_ANIM)
            {
                for (i = 0; i < D_8006072C; i++)
                {
                    if (D_8008DB58[i] == command->object)
                    {
                        break;
                    }
                }
                if (i == D_8006072C)
                {
                    D_8006072C++;
                    D_8008DB58[i] = command->object;
                }
                if (command->op == CMD_PLACE)
                {
                    D_80150B78[i] = command->pos;
                }
                else if (command->arg != 0)
                {
                    D_80164BF8[i] = &D_800604C8->anims[command->arg];
                    D_8016AF38[i] = command->arg;
                }
                else
                {
                    D_80164BF8[i] = NULL;
                    D_8016AF38[i] = 0;
                }
            }
            if (command->op == CMD_BACKGROUND)
            {
                D_80088D20.background = command->arg;
                D_80088D20.scrollTarget = D_800604C8->backgrounds[command->arg].scroll;
            }
        }
        i = 0;
        while (i < D_8006072C)
        {
            if (D_80088D20.actors[D_8008DB58[i]].animPtr == NULL)
            {
                D_8006072C--;
                for (j = i; j < D_8006072C; j++)
                {
                    D_8008DB58[j] = D_8008DB58[j + 1];
                    D_80150B78[j] = D_80150B78[j + 1];
                    D_80164BF8[j] = D_80164BF8[j + 1];
                    D_8016AF38[j] = D_8016AF38[j + 1];
                }
            }
            else
            {
                i++;
            }
        }
        for (i = 0; i < D_8006072C; i++)
        {
            D_80088D20.actors[D_8008DB58[i]].steps = 0;
            D_80088D20.actors[D_8008DB58[i]].turn = 0;
        }
    }
    ready = 1;
    for (i = 0; i < D_8006072C; i++)
    {
        actor = &D_80088D20.actors[D_8008DB58[i]];
        if (actor->target.vx != -1)
        {
            ready = 0;
        }
        else
        {
            pos.vx = actor->x >> 16;
            pos.vy = actor->y >> 16;
            if (pos.vx != D_80150B78[i].vx || pos.vy != D_80150B78[i].vy)
            {
                actor->target = D_80150B78[i];
                ready = 0;
            }
            else if (actor->steps == 0)
            {
                for (j = 0; j < 8 && actor->turn == 0; j++)
                {
                    if (actor->object->anims[D_8005F6F0[j]] == D_8016AF38[i] && j != actor->direction)
                    {
                        actor->turn = j | 0x80;
                    }
                }
            }
        }
        if (actor->turn != 0)
        {
            ready = 0;
        }
    }
    if (ready)
    {
        D_8006072C = 0;
    }
    return ready;
}

/* Run a frame of the scene. */
void func_80016978()
{
    DVECTOR pos;
    u32 i, j, k;
    s32 run;
    Actor* actor;

    if (D_80088D20.event != NULL)
    {
        run = 1;
        if (D_80088D20.eventFrame == 0)
        {
            run = func_80016484();
            if (run)
            {
                D_80088D20.command = D_80088D20.event->commands;
            }
        }
        if (run)
        {
            while (D_80088D20.eventFrame == D_80088D20.command->time)
            {
                if (func_80015EBC(D_80088D20.command))
                {
                    D_80088D20.command++;
                }
                else
                {
                    D_80088D20.state = 0;
                    func_80017B08(D_80088D20.event->effect);
                    if (D_80088D20.state == 4)
                    {
                        func_800172C4();
                    }
                    D_80088D20.event = NULL;
                    D_80088D20.eventFrame = 0;
                    D_80088D20.command = NULL;
                    func_800163F4();
                    func_80014B78();
                    break;
                }
            }
            if (D_80088D20.event != NULL)
            {
                D_80088D20.eventFrame++;
            }
            else
            {
                D_80088D20.targetKind = 1;
                D_80088D20.target = 0;
                D_80088D20.cursorSprite = 0;
                for (i = 0; i < D_800604C8->eventCount; i++)
                {
                    if (func_800177F4(D_800604C8->events[i].cond))
                    {
                        D_80088D20.event = &D_800604C8->events[i];
                        D_80088D20.state = 3;
                        break;
                    }
                }
            }
        }
    }
    i = D_800604C8->objectCount;
    actor = D_80088D20.actors;
    while (i != 0)
    {
        if (actor->target.vx != -1)
        {
            if (actor->steps == 0)
            {
                func_80015BB8(actor);
                if (actor->steps == 0)
                {
                    actor->target.vx = -1;
                    actor->dx = 0;
                    actor->dy = 0;
                }
            }
            func_800161AC(actor);
        }
        if (actor->steps != 0 && actor->turn == 0)
        {
            actor->x += actor->dx;
            actor->y += actor->dy;
            actor->steps--;
        }
        if (actor->turn != 0)
        {
            func_800162E4(actor);
        }
        if (actor == D_80088D20.player && actor->target.vx != -1)
        {
            for (j = 0; j < D_80088D20.autoEventCount; j++)
            {
                if (func_800177F4(D_80088D20.autoEvents[j]->cond) && D_80088D20.event != D_80088D20.autoEvents[j])
                {
                    D_80088D20.state = 3;
                    D_80088D20.event = D_80088D20.autoEvents[j];
                    D_80088D20.eventFrame = 0;
                    D_80088D20.command = NULL;
                    D_8006072C = 0;
                    for (j = 0; j < D_800604C8->objectCount; j++)
                    {
                        if (D_80088D20.actors[j].target.vx != -1)
                        {
                            D_80088D20.actors[j].target.vx = -1;
                            D_80088D20.actors[j].steps = 0;
                        }
                    }
                    break;
                }
            }
        }
        if (actor->animPtr != NULL)
        {
            actor->timer--;
            if (actor->timer == 0)
            {
                actor->frame++;
                if (actor->frame == actor->animPtr->count)
                {
                    actor->frame = 0;
                }
                actor->timer = actor->animPtr->durations[actor->frame];
            }
        }
        i--;
        actor++;
    }
    if (D_80088D20.event == NULL && D_80088D20.player != NULL)
    {
        pos.vx = D_80088D20.player->x >> 16;
        pos.vy = D_80088D20.player->y >> 16;
        for (i = 0; i < 8; i++)
        {
            if (D_800604C8->backgrounds[D_80088D20.background].exit[i].w != 0
                && IN_RECT(&pos, &D_800604C8->backgrounds[D_80088D20.background].exit[i]))
            {
                if (D_80088D20.background != D_800604C8->backgrounds[D_80088D20.background].target[i])
                {
                    j = D_80088D20.background;
                    D_80088D20.background = D_800604C8->backgrounds[D_80088D20.background].target[i];
                    D_80088D20.scrollTarget = D_800604C8->backgrounds[D_80088D20.background].scroll;
                    for (k = 0; k < D_800604C8->eventCount; k++)
                    {
                        if (func_8001769C(D_800604C8->events[k].cond, j))
                        {
                            D_80088D20.event = &D_800604C8->events[k];
                            D_80088D20.cursorSprite = 0;
                            D_80088D20.state = 3;
                            if (D_80088D20.player != NULL)
                            {
                                D_80088D20.player->target.vx = -1;
                                D_80088D20.player->steps = 0;
                            }
                            break;
                        }
                    }
                    func_800171C4();
                }
                break;
            }
        }
    }
    if (D_80088D20.scroll.vx < D_80088D20.scrollTarget.vx)
    {
        D_80088D20.scroll.vx++;
    }
    if (D_80088D20.scroll.vx > D_80088D20.scrollTarget.vx)
    {
        D_80088D20.scroll.vx--;
    }
    if (D_80088D20.scroll.vy < D_80088D20.scrollTarget.vy)
    {
        D_80088D20.scroll.vy++;
    }
    if (D_80088D20.scroll.vy > D_80088D20.scrollTarget.vy)
    {
        D_80088D20.scroll.vy--;
    }
    if (D_80088D20.speech[3] == 1)
    {
        if (D_80088D20.speech[2] == D_80088D20.speech[1])
        {
            D_80088D20.speech[3] = 0;
            D_80088D20.speech[2] = 0;
        }
        else
        {
            D_80088D20.speech[2]++;
        }
    }
    if (D_80088D20.nextScene == 0 && D_80088D20.event == NULL && D_80088D20.player != NULL)
    {
        pos.vx = D_80088D20.player->x >> 16;
        pos.vy = D_80088D20.player->y >> 16;
        for (i = 0; i < D_800604C8->exitCount; i++)
        {
            if (IN_RECT(&pos, &D_800604C8->exits[i].rect))
            {
                D_80088D20.nextScene = D_800604C8->exits[i].scene;
                break;
            }
        }
    }
}

/* Start and stop the loops whose conditions have changed. */
void func_800171C4()
{
    u32 i;
    s32 on;

    for (i = 0; i < D_800604C8->loopCount; i++)
    {
        on = func_800177F4(D_800604C8->loops[i].cond);
        if (D_80088D20.loops[i] && !on)
        {
            func_800122EC(D_800604C8->loops[i].sound);
            D_80088D20.loops[i] = 0;
        }
        if (!D_80088D20.loops[i] && on)
        {
            func_80012270(D_800604C8->loops[i].sound, 0, 1);
            D_80088D20.loops[i] = 1;
        }
    }
}

/* Find the items that can be used. */
void func_800172C4()
{
    u32 i;
    s32 item;
    u8* shown;

    D_80088D20.commandIndex = 0;
    i = 50;
    shown = D_80088D20.shownItems;
    while (i != 0)
    {
        *shown = 0;
        i--;
        shown++;
    }
    for (i = 0; i < D_800604C8->eventCount; i++)
    {
        item = func_80017394(D_800604C8->events[i].cond);
        if (item >= 0)
        {
            D_80088D20.shownItems[item] = 1;
            D_80088D20.commandIndex++;
        }
    }
}

/* Item that can be used on the selected one to start an event, or -1. */
s32 func_80017394(VnmCond* conds)
{
    DVECTOR pos;
    u32 i;
    s32 item = -1;

    for (i = 0; i < 8; i++)
    {
        switch (conds[i].op)
        {
            case COND_NONE:
                break;
            case COND_FALSE:
            case 19:
                return -1;
            case COND_VERB_OBJECT:
                if (D_80088D20.verb != conds[i].a || D_80088D20.targetKind != 2 || D_80088D20.target != conds[i].b)
                {
                    return -1;
                }
                break;
            case COND_VERB_REGION:
                if (D_80088D20.verb != conds[i].a || D_80088D20.targetKind != 3 || D_80088D20.target != conds[i].b)
                {
                    return -1;
                }
                break;
            case COND_ITEM_OBJECT:
                if (D_80088D20.verb != 4 || D_80088D20.item != conds[i].a || D_80088D20.targetKind != 2
                    || D_80088D20.target != conds[i].b)
                {
                    return -1;
                }
                break;
            case COND_ITEM_REGION:
                if (D_80088D20.verb != 4 || D_80088D20.item != conds[i].a || D_80088D20.targetKind != 3
                    || D_80088D20.target != conds[i].b)
                {
                    return -1;
                }
                break;
            case COND_HAS_ITEM:
                if (!D_80088D20.items[conds[i].a])
                {
                    return -1;
                }
                break;
            case COND_LACKS_ITEM:
                if (D_80088D20.items[conds[i].a])
                {
                    return -1;
                }
                break;
            case COND_FLAG_SET:
                if (!D_80088D20.flags[conds[i].b])
                {
                    return -1;
                }
                break;
            case COND_FLAG_CLEAR:
                if (D_80088D20.flags[conds[i].b])
                {
                    return -1;
                }
                break;
            case COND_FROM_SCENE:
                if (D_80088D20.lastScene != conds[i].b)
                {
                    return -1;
                }
                break;
            case COND_ITEM_IS:
                if (D_80088D20.item2 != conds[i].b)
                {
                    return -1;
                }
                break;
            case COND_ITEM_ITEM:
                item = conds[i].a;
                break;
            case COND_BACKGROUND:
                if (D_80088D20.background != conds[i].a)
                {
                    return -1;
                }
                break;
            case COND_NOT_FROM_SCENE:
                if (D_80088D20.lastScene == conds[i].b)
                {
                    return -1;
                }
                break;
            case 15:
                return 0;
            case COND_IN_REGION:
                pos.vx = D_80088D20.player->x >> 16;
                pos.vy = D_80088D20.player->y >> 16;

                if (!IN_RECT(&pos, &D_800604C8->regions[conds[i].b].rect))
                {
                    return -1;
                }
                break;
            case COND_FIRST_VISIT:
                if (D_80088D20.visited[D_80088D20.scene])
                {
                    return -1;
                }
                break;
            case COND_VISITED:
                if (!D_80088D20.visited[D_80088D20.scene])
                {
                    return -1;
                }
                break;
        }
    }
    return item;
}

/* Whether an event starts when the background changes. */
s32 func_8001769C(VnmCond* conds, s32 background)
{
    u32 i;

    for (i = 0; i < 8; i++)
    {
        switch (conds[i].op)
        {
            case COND_NONE:
                break;
            case COND_HAS_ITEM:
                if (!D_80088D20.items[conds[i].a])
                {
                    return 0;
                }
                break;
            case COND_LACKS_ITEM:
                if (D_80088D20.items[conds[i].a])
                {
                    return 0;
                }
                break;
            case COND_FLAG_SET:
                if (!D_80088D20.flags[conds[i].b])
                {
                    return 0;
                }
                break;
            case COND_FLAG_CLEAR:
                if (D_80088D20.flags[conds[i].b])
                {
                    return 0;
                }
                break;
            case COND_FROM_SCENE:
                if (D_80088D20.lastScene != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_NOT_FROM_SCENE:
                if (D_80088D20.lastScene == conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_FIRST_VISIT:
                if (D_80088D20.visited[D_80088D20.scene])
                {
                    return 0;
                }
                break;
            case COND_VISITED:
                if (!D_80088D20.visited[D_80088D20.scene])
                {
                    return 0;
                }
                break;
            case 19:
                if (D_80088D20.background != conds[i].a || background != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_FALSE:
            case COND_VERB_OBJECT:
            case COND_VERB_REGION:
            case COND_ITEM_OBJECT:
            case COND_ITEM_REGION:
            case COND_ITEM_IS:
            case COND_ITEM_ITEM:
            case COND_BACKGROUND:
            case 15:
            case COND_IN_REGION:
                return 0;
        }
    }
    return 1;
}

/* Whether all conditions hold. */
s32 func_800177F4(VnmCond* conds)
{
    DVECTOR pos;
    u32 i;

    for (i = 0; i < 8; i++)
    {
        switch (conds[i].op)
        {
            case COND_NONE:
                break;
            case COND_FALSE:
            case 15:
            case 19:
                return 0;
            case COND_VERB_OBJECT:
                if (D_80088D20.verb != conds[i].a || D_80088D20.targetKind != 2 || D_80088D20.target != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_VERB_REGION:
                if (D_80088D20.verb != conds[i].a || D_80088D20.targetKind != 3 || D_80088D20.target != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_ITEM_OBJECT:
                if (D_80088D20.verb != 4 || D_80088D20.item != conds[i].a || D_80088D20.targetKind != 2
                    || D_80088D20.target != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_ITEM_REGION:
                if (D_80088D20.verb != 4 || D_80088D20.item != conds[i].a || D_80088D20.targetKind != 3
                    || D_80088D20.target != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_HAS_ITEM:
                if (!D_80088D20.items[conds[i].a])
                {
                    return 0;
                }
                break;
            case COND_LACKS_ITEM:
                if (D_80088D20.items[conds[i].a])
                {
                    return 0;
                }
                break;
            case COND_FLAG_SET:
                if (!D_80088D20.flags[conds[i].b])
                {
                    return 0;
                }
                break;
            case COND_FLAG_CLEAR:
                if (D_80088D20.flags[conds[i].b])
                {
                    return 0;
                }
                break;
            case COND_FROM_SCENE:
                if (D_80088D20.lastScene != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_ITEM_IS:
                if (D_80088D20.item2 != conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_ITEM_ITEM:
                if (D_80088D20.targetKind != 4 || D_80088D20.target != conds[i].a)
                {
                    return 0;
                }
                break;
            case COND_BACKGROUND:
                if (D_80088D20.background != conds[i].a)
                {
                    return 0;
                }
                break;
            case COND_NOT_FROM_SCENE:
                if (D_80088D20.lastScene == conds[i].b)
                {
                    return 0;
                }
                break;
            case COND_IN_REGION:
                pos.vx = D_80088D20.player->x >> 16;
                pos.vy = D_80088D20.player->y >> 16;

                if (!IN_RECT(&pos, &D_800604C8->regions[conds[i].b].rect))
                {
                    return 0;
                }
                break;
            case COND_FIRST_VISIT:
                if (D_80088D20.visited[D_80088D20.scene])
                {
                    return 0;
                }
                break;
            case COND_VISITED:
                if (!D_80088D20.visited[D_80088D20.scene])
                {
                    return 0;
                }
                break;
        }
    }
    return 1;
}

/* Apply the effects of an event. */
void func_80017B08(VnmEffect* effects)
{
    u32 i;

    for (i = 0; i < 8; i++)
    {
        switch (effects[i].op)
        {
            case EFFECT_NONE:
                break;
            case EFFECT_GIVE_ITEM:
                D_80088D20.items[effects[i].a] = 1;
                D_80088D20.verb = 4;
                D_80088D20.item = effects[i].a;
                break;
            case EFFECT_TAKE_ITEM:
                D_80088D20.items[effects[i].a] = 0;
                if (D_80088D20.item == effects[i].a)
                {
                    D_80088D20.item = -1;
                }
                if (D_80088D20.verb == 4)
                {
                    D_80088D20.verb = 0;
                }
                break;
            case EFFECT_SET_FLAG:
                D_80088D20.flags[effects[i].b] = 1;
                break;
            case EFFECT_CLEAR_FLAG:
                D_80088D20.flags[effects[i].b] = 0;
                break;
            case EFFECT_STATE_4:
                D_80088D20.state = 4;
                break;
            case EFFECT_GO_TO_SCENE:
                D_80088D20.nextScene = effects[i].b;
                break;
        }
    }
}

/* Turn the offsets in a loaded module into pointers. */
void func_80017C18(VnmModule* module)
{
    u32 i;
    u32 base = (u32)module;

    RELOCATE(module->layerSprites);
    RELOCATE(module->layerDepths);
    RELOCATE(module->walkAreas);
    RELOCATE(module->exits);
    RELOCATE(module->regions);
    RELOCATE(module->anims);
    RELOCATE(module->objects);
    RELOCATE(module->placements);
    RELOCATE(module->events);
    RELOCATE(module->cursorSprites);
    RELOCATE(module->itemSprites);
    RELOCATE(module->itemRects);
    RELOCATE(module->menuSprites);
    RELOCATE(module->sounds);
    RELOCATE(module->loops);
    for (i = 0; i < module->animCount; i++)
    {
        RELOCATE(module->anims[i].frames);
        RELOCATE(module->anims[i].durations);
        RELOCATE(module->anims[i].hit);
        RELOCATE(module->anims[i].base);
    }
    for (i = 0; i < module->eventCount; i++)
    {
        RELOCATE(module->events[i].commands);
    }
}

/* Enter the next scene. */
s32 func_80017DB8(s32 loops)
{
    u32 i, j;
    u32 distance, nearest, background;
    s32 x;
    Actor* actor;
    VnmAnim* anim;

    func_8001A7AC();
    func_8001A9F4();
    if (D_800604C8 != NULL)
    {
        func_8001A8E8();
    }
    D_80088D20.state = 0;
    D_80088D20.lastScene = D_80088D20.scene;
    D_80088D20.visited[D_80088D20.scene] = 1;
    D_80088D20.targetKind = 1;
    D_80088D20.cursorSprite = 0;
    D_80088D20.target = 0;
    D_80088D20.menuPos.vx = -1;
    D_80088D20.menuPos.vy = -1;
    D_80088D20.pointedItem = -1;
    D_80088D20.item2 = -1;
    D_80088D20.background = 0;
    D_80088D20.scroll.vx = 0;
    D_80088D20.scroll.vy = 0;
    D_80088D20.scrollTarget.vx = 0;
    D_80088D20.scrollTarget.vy = 0;
    D_80088D20.speech[0] = 0;
    D_80088D20.speech[1] = 0;
    D_80088D20.speech[2] = 0;
    D_80088D20.speech[3] = 0;
    D_80088D20.eventFrame = 0;
    D_80088D20.event = NULL;
    D_80088D20.command = NULL;
    D_80088D20.commandIndex = 0;
    D_80088D20.player = NULL;
    D_80088D20.beavis = NULL;
    D_80088D20.walkTarget.vx = -1;
    D_80088D20.walkTarget.vy = -1;
    D_80088D20.autoEventCount = 0;
    memset(D_80088D20.autoEvents, 0, sizeof(D_80088D20.autoEvents));
    memset(D_80088D20.loops, 0, sizeof(D_80088D20.loops));
    memset(D_80088D20.actors, 0, sizeof(D_80088D20.actors));
    for (i = 0; i < 256; i++)
    {
        D_80088D20.actors[i].target.vx = -1;
        D_80088D20.actors[i].target.vy = -1;
    }
    memset(D_80088D20.shownItems, 0, sizeof(D_80088D20.shownItems));
    D_8006072C = 0;
    D_800604C8 = func_80011D0C(D_80088D20.nextScene);
    if (D_800604C8 != NULL)
    {
        D_80088D20.scene = D_80088D20.nextScene;
        D_80088D20.nextScene = 0;
        for (i = 0; i < D_800604C8->objectCount; i++)
        {
            D_80088D20.actors[i].object = &D_800604C8->objects[i];
        }
        for (i = 0; i < D_800604C8->placementCount; i++)
        {
            if (func_800177F4(D_800604C8->placements[i].cond))
            {
                actor = &D_80088D20.actors[D_800604C8->placements[i].object];
                anim = &D_800604C8->anims[D_800604C8->placements[i].anim];
                actor->frame = anim->count - 1;
                actor->animPtr = anim;
                actor->anim = D_800604C8->placements[i].anim;
                actor->timer = 1;
                actor->x = D_800604C8->placements[i].x << 16;
                actor->y = D_800604C8->placements[i].y << 16;
            }
        }
        if (D_800604C8->player != -1)
        {
            D_80088D20.player = &D_80088D20.actors[D_800604C8->player];
            for (i = 0; i < D_800604C8->objectCount; i++)
            {
                if (strcmp(D_80088D20.actors[i].object->name, "Beavis") == 0)
                {
                    D_80088D20.beavis = &D_80088D20.actors[i];
                    break;
                }
            }
        }
        func_800163F4();
        func_80014B78();
        background = 0;
        if (D_80088D20.player != NULL)
        {
            x = (D_80088D20.player->x >> 16) - 160;
            nearest = 0xFFFFFF;
            for (i = 0; i < 4; i++)
            {
                distance = abs(D_800604C8->backgrounds[i].scroll.vx - x);
                if (distance < nearest)
                {
                    nearest = distance;
                    background = i;
                }
            }
        }
        D_80088D20.background = background;
        D_80088D20.scroll = D_800604C8->backgrounds[background].scroll;
        D_80088D20.scrollTarget = D_800604C8->backgrounds[background].scroll;
        D_80088D20.autoEventCount = 0;
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            for (distance = 0; distance < 8; distance++)
            {
                if (D_800604C8->events[i].cond[distance].op == COND_IN_REGION)
                {
                    D_80088D20.autoEvents[D_80088D20.autoEventCount] = &D_800604C8->events[i];
                    D_80088D20.autoEventCount++;
                }
            }
        }
        D_80088D20.targetKind = 1;
        D_80088D20.target = 0;
        D_80088D20.cursorSprite = 0;
        for (i = 0; i < D_800604C8->eventCount; i++)
        {
            if (func_800177F4(D_800604C8->events[i].cond))
            {
                D_80088D20.event = &D_800604C8->events[i];
                D_80088D20.state = 3;
                for (i = 0; D_80088D20.event->commands[i].op != CMD_BACKGROUND; i++)
                {
                }
                D_80088D20.background = D_80088D20.event->commands[i].arg;
                D_80088D20.scroll = D_800604C8->backgrounds[D_80088D20.background].scroll;
                D_80088D20.scrollTarget = D_800604C8->backgrounds[D_80088D20.background].scroll;
                break;
            }
        }
        if (loops)
        {
            func_800171C4();
        }
        switch (D_80088D20.scene)
        {
            case 1:
                func_80012364(6);
                break;
            case 9:
                func_80012364(6);
                break;
            case 15:
                func_80012364(6);
                break;
            default:
                func_80012364(0);
                break;
        }
        return 1;
    }
    return 0;
}

/* Unused copies of the tables above. */
u8 D_8005F70C[8] = { 7, 9, 4, 8, 6, 10, 5, 11 };
u8 D_8005F714[4] = { 3, 0, 2, 1 };
u8 D_8005F718[4] = { 15, 12, 14, 13 };

/* Play a minigame. */
void func_800184EC(s32 game)
{
    s32 first = D_80088D20.scene != 44;

    func_80011D04();
    if (D_80045D0C[game](first) && first && game == 0)
    {
        D_80088D20.flags[42] = 1;
    }
}

/* Go to the next scene, which can also be a minigame or a movie. */
s32 func_80018568()
{
    u32 scene, last;

    if (D_80088D20.nextScene >= 27U && D_80088D20.nextScene <= 30U)
    {
        func_8001A7AC();
        func_8001A9F4();
        D_80088D20.visited[D_80088D20.scene] = 1;
        func_800184EC(D_80088D20.nextScene - 27);
        scene = D_80088D20.scene;
        D_80088D20.scene = D_80088D20.nextScene;
        D_80088D20.nextScene = scene;
        switch (D_80088D20.scene)
        {
            case 27:
                D_80150BC8[2] = 1;
                break;
            case 28:
                D_80150BC8[1] = 1;
                break;
            case 29:
                D_80150BC8[0] = 1;
                break;
            case 30:
                D_80150BC8[3] = 1;
                break;
        }
        return 1;
    }
    if (D_80088D20.nextScene >= 31U && D_80088D20.nextScene <= 43U)
    {
        func_8001A7AC();
        func_8001A9F4();
        D_80088D20.visited[D_80088D20.scene] = 1;
        D_80088D20.scene = D_80088D20.nextScene;
        D_8005F6DC = D_80088D20.nextScene - 30;
        D_80088D20.nextScene = D_80045D1C[D_8005F6DC - 1];
        return 1;
    }
    if (D_80088D20.nextScene >= 100U)
    {
        last = D_80088D20.scene;
        if (last == 45)
        {
            func_8001A9F4();
            D_8005F6DC = D_80088D20.nextScene;
            D_80088D20.scene = 49;
            D_80088D20.nextScene = last;
            return 1;
        }
    }
    return func_80017DB8(1);
}

s32 func_8001873C()
{
    s32 r = 0;

    if (D_800604C8 == NULL || D_80088D20.cursorSprite == D_800604C8->cursorSprites[9])
    {
        r = 1;
    }
    return r;
}
