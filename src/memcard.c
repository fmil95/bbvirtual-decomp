#include "memcard.h"
#include "psyq.h"
#include "main.h"
#include "scene.h"
#include "screen.h"
#include "pad.h"
#include "pst.h"
#include "files.h"

/* Saving and loading, and the main menus. */

/* Title screen */
MenuItem D_80045D90[8] = {
    { 124, 190, 35, 1, 1 },
};

MenuItem D_80045E10[8] = {
    { 112, 30, 0, 1, 1 },
    { 119, 70, 41, 1, 1 },
    { 122, 100, 38, 1, 1 },
    { 132, 130, 39, 1, 1 },
    { 120, 160, 40, 1, 1 },
};

MenuItem D_80045E90[8] = {
    { 112, 30, 30, 1, 1 },
    { 135, 70, 32, 1, 1 },
    { 135, 100, 31, 1, 1 },
    { 130, 130, 33, 1, 1 },
    { 131, 160, 29, 1, 1 },
};

MenuItem D_80045F10[8] = {
    { 132, 30, 37, 1, 1 },
    { 121, 70, 42, 1, 1 },
    { 121, 100, 43, 1, 1 },
    { 131, 130, 29, 1, 1 },
};

MenuItem D_80045F90[8] = {
    { 120, 30, 48, 1, 1 },
    { 91, 70, 44, 1, 1 },
    { 101, 100, 45, 1, 1 },
    { 95, 130, 46, 1, 1 },
    { 108, 160, 47, 1, 1 },
    { 131, 190, 29, 1, 1 },
};

MenuItem D_80046010[8] = {
    { 122, 30, 38, 1, 1 },
};

MenuItem D_80046090[8] = {
    { 135, 30, 20, 1, 1 },
};

MenuItem D_80046110[8] = {
    { 135, 30, 21, 1, 1 },
    { 83, 150, 22, 1, 1 },
};

MenuItem D_80046190[8] = {
    { 79, 76, 13, 1, 1 },
};

MenuItem D_80046210[8] = {
    { 59, 76, 14, 1, 1 },
};

MenuItem D_80046290[8] = {
    { 59, 76, 15, 1, 1 },
};

MenuItem D_80046310[8] = {
    { 60, 76, 16, 1, 1 },
};

MenuItem D_80046390[8] = {
    { 87, 76, 17, 1, 1 },
};

MenuItem D_80046410[8] = {
    { 87, 76, 18, 1, 1 },
};

MenuItem D_80046490[8] = {
    { 110, 76, 19, 1, 1 },
};

MenuItem D_80046510[8] = {
    { 78, 76, 34, 1, 1 },
};

MenuItem D_80046590[8] = {
    { 78, 76, 23, 1, 1 },
};

MenuItem D_80046610[8] = {
    { 85, 76, 24, 1, 1 },
};

MenuItem D_80046690[8] = {
    { 109, 76, 26, 1, 1 },
};

MenuItem D_80046710[8] = {
    { 60, 76, 27, 1, 1 },
};

MenuItem D_80046790[8] = {
    { 60, 76, 27, 1, 1 },
};

MenuItem D_80046810[8] = {
    { 123, 76, 28, 1, 1 },
};

/* Empty slot, used slot, digits of its time */
MenuItem D_80046890[8] = {
    { 115, 70, 25, 1, 1 },
    { 59, 70, 12, 1, 1 },
    { 155, 70, 0, 1, 1 },
    { 168, 70, 0, 1, 1 },
    { 220, 70, 0, 1, 1 },
    { 233, 70, 0, 1, 1 },
};

Menu D_80046910 = { 4, D_80045E10, func_8001B378 };
Menu D_8004691C = { 4, D_80045E90, func_8001239C };
Menu D_80046928 = { 3, D_80045F10, func_8001B378 };
Menu D_80046934 = { 5, D_80045F90, func_8001B378 };

s32 D_8005F7F4 = 0; /* waiting for MemCardAccept */
s32 D_8005F7F8 = 0; /* failures in a row */

static u8 D_80060538[4];

/* The icon: its colors, then three frames with a row of pixels per line. */
/* clang-format off */
static const u16 D_800102F4[16] = {
    0x7FFF, 0x3EBF, 0x325C, 0x5B1A, 0x21D8, 0x4254, 0x1154, 0x18F3,
    0x14EC, 0x294A, 0x0889, 0x1CE7, 0x0026, 0x0000, 0x0000, 0x0000,
};

static const u8 D_80010314[128] = {
    0xAD, 0xCC, 0x64, 0xAC, 0xCA, 0xCC, 0xC6, 0xAA,
    0x8D, 0x4C, 0x21, 0xC4, 0xC8, 0x44, 0xC2, 0xCC,
    0xCD, 0x2A, 0x11, 0x21, 0x22, 0x11, 0x61, 0x8A,
    0xAD, 0x1C, 0x11, 0x11, 0x11, 0x11, 0x41, 0xAA,
    0xAD, 0x14, 0x22, 0x11, 0x11, 0x22, 0x21, 0xCC,
    0xAD, 0x14, 0x44, 0x24, 0x41, 0x44, 0x21, 0xAC,
    0xCD, 0x12, 0x32, 0x49, 0x92, 0x23, 0x21, 0xDC,
    0x6D, 0x14, 0x21, 0x42, 0x21, 0x12, 0x41, 0xD6,
    0x4D, 0x12, 0x11, 0x42, 0x41, 0x12, 0x21, 0xD4,
    0xDD, 0x24, 0x21, 0x24, 0x21, 0x24, 0x21, 0xD6,
    0xDD, 0x46, 0x21, 0x64, 0x62, 0x12, 0x42, 0xDD,
    0xDD, 0x6D, 0x12, 0x42, 0x24, 0x11, 0x62, 0xDD,
    0xDD, 0x6D, 0x12, 0x21, 0x22, 0x11, 0x64, 0xDD,
    0xDD, 0xDD, 0x46, 0x72, 0x77, 0x42, 0xD6, 0xDD,
    0xDD, 0xDD, 0x26, 0x35, 0x35, 0x25, 0xD6, 0xDD,
    0xDD, 0xDD, 0x46, 0x11, 0x21, 0x42, 0xD6, 0xDD,
};

static const u8 D_80010394[128] = {
    0xAD, 0xCC, 0x64, 0xAC, 0xCA, 0xCC, 0xC6, 0xAA,
    0x8D, 0x4C, 0x21, 0xC4, 0xC8, 0x44, 0xC2, 0xCC,
    0xCD, 0x2A, 0x11, 0x21, 0x22, 0x11, 0x61, 0x8A,
    0xAD, 0x1C, 0x11, 0x11, 0x11, 0x11, 0x41, 0xAA,
    0xAD, 0x14, 0x22, 0x11, 0x41, 0x24, 0x21, 0xCC,
    0xAD, 0x14, 0x44, 0x24, 0x51, 0x53, 0x21, 0xAC,
    0xCD, 0x12, 0x32, 0x49, 0x92, 0x53, 0x21, 0xDC,
    0x6D, 0x14, 0x21, 0x42, 0x21, 0x25, 0x41, 0xD6,
    0x4D, 0x12, 0x11, 0x42, 0x41, 0x12, 0x21, 0xD4,
    0xDD, 0x24, 0x21, 0x24, 0x21, 0x24, 0x21, 0xD6,
    0xDD, 0x46, 0x21, 0x64, 0x62, 0x12, 0x42, 0xDD,
    0xDD, 0x6D, 0x12, 0x42, 0x24, 0x11, 0x62, 0xDD,
    0xDD, 0x6D, 0x12, 0x21, 0x22, 0x11, 0x64, 0xDD,
    0xDD, 0xDD, 0x46, 0x72, 0x77, 0x42, 0xD6, 0xDD,
    0xDD, 0xDD, 0x26, 0x35, 0x35, 0x25, 0xD6, 0xDD,
    0xDD, 0xDD, 0x46, 0xBB, 0xBB, 0x4B, 0xD6, 0xDD,
};

static const u8 D_80010414[128] = {
    0xAD, 0xCC, 0x64, 0xAC, 0xCA, 0xCC, 0xC6, 0xAA,
    0x8D, 0x4C, 0x21, 0xC4, 0xC8, 0x44, 0xC2, 0xCC,
    0xCD, 0x2A, 0x11, 0x21, 0x22, 0x11, 0x61, 0x8A,
    0xAD, 0x1C, 0x11, 0x11, 0x11, 0x11, 0x41, 0xAA,
    0xAD, 0x14, 0x42, 0x14, 0x41, 0x24, 0x21, 0xCC,
    0xAD, 0x14, 0x35, 0x25, 0x51, 0x53, 0x21, 0xAC,
    0xCD, 0x12, 0x35, 0x49, 0x92, 0x53, 0x21, 0xDC,
    0x6D, 0x14, 0x52, 0x42, 0x21, 0x25, 0x41, 0xD6,
    0x4D, 0x12, 0x11, 0x42, 0x41, 0x12, 0x21, 0xD4,
    0xDD, 0x24, 0x21, 0x24, 0x21, 0x24, 0x21, 0xD6,
    0xDD, 0x46, 0x21, 0x64, 0x62, 0x12, 0x42, 0xDD,
    0xDD, 0x6D, 0x12, 0x42, 0x24, 0x11, 0x62, 0xDD,
    0xDD, 0x6D, 0x12, 0x21, 0x22, 0x11, 0x64, 0xDD,
    0xDD, 0xDD, 0x46, 0x72, 0x77, 0x42, 0xD6, 0xDD,
    0xDD, 0xDD, 0x26, 0x35, 0x35, 0x25, 0xD6, 0xDD,
    0xDD, 0xDD, 0x46, 0xBB, 0xBB, 0x4B, 0xD6, 0xDD,
};
/* clang-format on */

static const char D_80010494[SAVE_FILES][21] = {
    "BISLPS-01219FILE1",
    "BISLPS-01219EILE2",
    "BISLPS-01219FILE3",
};

void func_8001B314()
{
    D_8006E6C8.file = 0;
    D_8006E6C8.count = 0;
    /* BUG: these are memset's arguments, bzero(p, 0) does nothing */
    bzero(D_8006E6C8.headers, 0, sizeof(D_8006E6C8.headers));
    bzero(D_8006E6C8.names, 0, sizeof(D_8006E6C8.names));
    bzero(&D_8006E6C8.save, 0, sizeof(D_8006E6C8.save));
}

void func_8001B378()
{
    func_80011E1C(0x20);
}

void func_8001B398()
{
    func_80011E1C(0x80);
}

void func_8001B3B8()
{
    D_8006E6C8.selected = 0;
    D_8006E6C8.mode = MODE_TITLE;
}

void func_8001B3D4()
{
    D_8006E6C8.selected = 0;
    D_8006E6C8.mode = MODE_MAIN;
    SET_STEP3(STEP_ACCEPT);
    func_8001B314();
    func_80018E70(&D_80046910, func_8001B728);
}

void func_8001B438()
{
    D_8006E6C8.selected = 0;
    D_8006E6C8.mode = MODE_PAUSE;
    SET_STEP3(STEP_ACCEPT);
    func_8001B314();
    func_80018E70(&D_8004691C, func_8001B94C);
}

/* Back to the menu. */
void func_8001B49C()
{
    func_8001BBA4();
    SET_STEP3(STEP_ACCEPT);
    D_8006E6C8.mode = D_8006E6C8.menu;
    switch (D_8006E6C8.mode)
    {
        case MODE_PAUSE:
            func_8001B438();
            break;
        case MODE_MAIN:
            func_8001B3D4();
            break;
    }
}

/* Leave the menus. */
void func_8001B510()
{
    func_8001BBA4();
    D_8006E6C8.mode = MODE_NONE;
    func_80019174();
}

s32 func_8001B540()
{
    return D_8006E6C8.mode == MODE_NONE;
}

void func_8001B550()
{
    switch (D_8006E6C8.mode)
    {
        case MODE_TITLE:
            func_8001CDB0();
            func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378);
            break;
        case MODE_MAIN:
        case MODE_MINIGAMES:
        case MODE_MINIGAMES2:
        case MODE_PAUSE:
            func_80018F4C();
            break;
        case MODE_LOAD:
        case MODE_LOAD_GAME:
        case MODE_SAVE:
            switch (D_8006E6C8.step)
            {
                case STEP_ACCEPT:
                case STEP_CHOOSE:
                case STEP_CHOOSE2:
                case STEP_CHOOSE_SAVE:
                case STEP_OVERWRITE:
                case STEP_UNFORMATTED:
                case MSG_NO_CARD:
                    func_8001BB28();
                    break;
            }
            func_8001D1C0();
            switch (D_8006E6C8.step)
            {
                case STEP_LIST:
                    func_8001BDA8();
                    break;
                case STEP_LIST_WAIT:
                    func_8001C084();
                    break;
                case STEP_CHOOSE:
                case STEP_CHOOSE2:
                    func_8001C184();
                    break;
                case STEP_LOAD:
                    func_8001C2A0();
                    break;
                case STEP_LOAD_WAIT:
                    func_8001C35C();
                    break;
                case STEP_CHOOSE_SAVE:
                    func_8001C478();
                    break;
                case STEP_OVERWRITE:
                    func_8001C600();
                    break;
                case STEP_CREATE:
                    func_8001C980();
                    break;
                case STEP_WRITE:
                    func_8001CAA8();
                    break;
                case STEP_WRITE_WAIT:
                    func_8001CB4C();
                    break;
                case STEP_UNFORMATTED:
                    func_8001CC2C();
                    break;
                case STEP_FORMAT_START:
                    func_8001CCA8();
                    break;
                case STEP_FORMAT:
                    func_8001CCE4();
                    break;
                case STEP_ACCEPT:
                    break;
                default:
                    func_8001CE10();
                    break;
            }
            func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378);
            break;
    }
    func_8001A4B4();
}

/* Main menu */
void func_8001B728(Menu* menu, s32 item)
{
    D_8006E6C8.menu = MODE_MAIN;
    switch (item)
    {
        case 0:
            memset(&D_80088D20, 0, sizeof(D_80088D20));
            func_8001D73C(D_80088D20.time);
            D_80088D20.item = -1;
            D_80088D20.nextScene = 32;
            func_8001B510();
            break;
        case 1:
            func_8001B314();
            D_8006E6C8.mode = MODE_LOAD;
            D_8006E6C8.message = D_8006E6C8.next = STEP_LIST;
            D_8006E6C8.step = STEP_ACCEPT;
            break;
        case 2:
            func_80018E70(&D_80046928, func_8001B854);
            D_8006E6C8.mode = MODE_MINIGAMES;
            break;
        case 3:
            func_80018E70(&D_80046934, func_8001B8D0);
            D_8006E6C8.mode = MODE_MINIGAMES2;
            break;
    }
}

void func_8001B854(Menu* menu, s32 item)
{
    switch (item)
    {
        case 0:
            D_80088D20.nextScene = 45;
            func_8001B510();
            break;
        case 1:
            D_80088D20.nextScene = 43;
            func_8001B510();
            break;
        case 2:
        case -1:
            func_8001B49C();
            break;
    }
}

/* Minigame menu */
void func_8001B8D0(Menu* menu, s32 item)
{
    switch (item)
    {
        case 0:
            D_80088D20.nextScene = 27;
            func_8001B510();
            break;
        case 1:
            D_80088D20.nextScene = 29;
            func_8001B510();
            break;
        case 2:
            D_80088D20.nextScene = 28;
            func_8001B510();
            break;
        case 3:
            D_80088D20.nextScene = 30;
            func_8001B510();
            break;
        case 4:
        case -1:
            func_8001B49C();
            break;
    }
}

/* Pause menu */
void func_8001B94C(Menu* menu, s32 item)
{
    D_8006E6C8.menu = MODE_PAUSE;
    switch (item)
    {
        case 0:
            func_8001B314();
            D_8006E6C8.mode = MODE_SAVE;
            D_8006E6C8.message = D_8006E6C8.next = STEP_LIST;
            D_8006E6C8.step = STEP_ACCEPT;
            break;
        case 1:
            func_8001B314();
            D_8006E6C8.mode = MODE_LOAD_GAME;
            D_8006E6C8.message = D_8006E6C8.next = STEP_LIST;
            D_8006E6C8.step = STEP_ACCEPT;
            break;
        case 2:
            D_80088D20.nextScene = 44;
        /* fallthrough */
        case 3:
        case -1:
            func_8001B510();
            break;
    }
}

/* Act on the result of MemCardAccept; returns whether it was a failure. */
s32 func_8001B9F4(u32 result)
{
    switch (result)
    {
        case McErrCardNotExist:
            if (++D_8005F7F8 >= 4)
            {
                func_8001B314();
                D_8006E6C8.step = D_8006E6C8.message = MSG_NO_CARD;
                D_8006E6C8.next = STEP_LIST;
                D_8005F7F8 = 0;
                return 1;
            }
            return 0;
        case McErrCardInvalid:
            func_8001B314();
            D_8006E6C8.step = D_8006E6C8.message = MSG_15;
            D_8005F7F8 = 0;
            return 1;
        case McErrNotFormat:
            if (++D_8005F7F8 >= 4)
            {
                func_8001B314();
                if (D_8006E6C8.mode == MODE_SAVE)
                {
                    D_8006E6C8.step = D_8006E6C8.message = STEP_UNFORMATTED;
                }
                else
                {
                    D_8006E6C8.step = D_8006E6C8.message = MSG_NOT_FORMATTED;
                }
                D_8005F7F8 = 0;
                return 1;
            }
            return 0;
        case McErrNone:
        case McErrNewCard:
            D_8005F7F8 = 0;
            D_8006E6C8.step = D_8006E6C8.message = D_8006E6C8.next;
            break;
    }
    return 0;
}

/* Keep looking at the card. */
void func_8001BB28()
{
    s32 cmd;
    s32 result;
    s32 sync;

    if (!D_8005F7F4)
    {
        MemCardAccept(0);
        D_8005F7F4 = 1;
        return;
    }
    result = 0;
    sync = MemCardSync(1, &cmd, &result);
    if (sync == 1)
    {
        func_8001B9F4(result);
        D_8005F7F4 = 0;
    }
    else if (sync == -1)
    {
        D_8005F7F4 = 0;
    }
}

/* Finish looking at the card. */
s32 func_8001BBA4()
{
    s32 cmd;
    s32 result;

    if (D_8005F7F4)
    {
        result = 0;
        if (MemCardSync(0, &cmd, &result) == 1)
        {
            D_8005F7F4 = 0;
            if (result == McErrNotFormat)
            {
                D_8005F7F8 += 2;
                while (D_8005F7F8 < 4)
                {
                    MemCardAccept(0);
                    while (MemCardSync(0, &cmd, &result) == 0)
                    {
                        VSync(0);
                    }
                    if (result != McErrNotFormat)
                    {
                        break;
                    }
                    D_8005F7F8++;
                }
            }
            else if (result == McErrCardNotExist)
            {
                D_8005F7F8 += 2;
                while (D_8005F7F8 < 4)
                {
                    MemCardAccept(0);
                    while (MemCardSync(0, &cmd, &result) == 0)
                    {
                        VSync(0);
                    }
                    if (result != McErrCardNotExist)
                    {
                        break;
                    }
                    D_8005F7F8++;
                }
            }
            return func_8001B9F4(result);
        }
        D_8005F7F4 = 0;
    }
    return 0;
}

/* Does a file exist? */
s32 func_8001BD1C(const char* name)
{
    DIRENTRY entry;
    s32 count = 0;

    if (MemCardGetDirentry(0, name, &entry, &count, 0, 1) != McErrNone)
    {
        return 0;
    }
    return count != 0;
}

s32 func_8001BD70(const char* name, void* buf)
{
    return MemCardReadFile(0, name, buf, 0, 0x200);
}

/* Look for the next file. */
void func_8001BDA8()
{
    if (func_8001BBA4())
    {
        return;
    }
    if (D_8006E6C8.mode == MODE_LOAD || D_8006E6C8.mode == MODE_LOAD_GAME)
    {
        if (D_8006E6C8.file < SAVE_FILES)
        {
            bzero(&D_8006E6C8.headers[D_8006E6C8.count], sizeof(SaveHeader));
            if (func_8001BD1C(D_80010494[D_8006E6C8.file]))
            {
                if (!func_8001BD70(D_80010494[D_8006E6C8.file], &D_8006E6C8.headers[D_8006E6C8.count]))
                {
                    D_8006E6C8.file = 0;
                    SET_STEP(MSG_READ_FAILED);
                    return;
                }
                strcpy(D_8006E6C8.names[D_8006E6C8.count], D_80010494[D_8006E6C8.file]);
                SET_STEP(STEP_LIST_WAIT);
                D_8006E6C8.retries = 0;
            }
            else
            {
                D_8006E6C8.file++;
            }
        }
        else
        {
            D_8006E6C8.file = 0;
            if (D_8006E6C8.mode == MODE_LOAD)
            {
                SET_STEP2(D_8006E6C8.count ? STEP_CHOOSE : MSG_NO_FILES);
            }
            else
            {
                SET_STEP2(D_8006E6C8.count ? STEP_CHOOSE2 : MSG_NO_FILES);
            }
        }
    }
    else
    {
        if (D_8006E6C8.file < SAVE_FILES)
        {
            bzero(&D_8006E6C8.headers[D_8006E6C8.file], sizeof(SaveHeader));
            if (func_8001BD1C(D_80010494[D_8006E6C8.file]))
            {
                if (!func_8001BD70(D_80010494[D_8006E6C8.file], &D_8006E6C8.headers[D_8006E6C8.file]))
                {
                    D_8006E6C8.file = 0;
                    SET_STEP(MSG_READ_FAILED);
                    return;
                }
                SET_STEP(STEP_LIST_WAIT);
                D_8006E6C8.retries = 0;
            }
            else
            {
                D_8006E6C8.file++;
            }
        }
        else
        {
            D_8006E6C8.count = SAVE_FILES;
            D_8006E6C8.file = 0;
            SET_STEP2(STEP_CHOOSE_SAVE);
        }
    }
    func_800193FC();
}

/* Wait for its header. */
void func_8001C084()
{
    s32 cmd;
    s32 result = 0;

    if (MemCardSync(0, &cmd, &result) == 1)
    {
        if (result == McErrNone)
        {
            SET_STEP(STEP_LIST);
            D_8006E6C8.file++;
            D_8006E6C8.count++;
        }
        else if (D_8006E6C8.retries++ < MAX_RETRIES)
        {
            SET_STEP(STEP_LIST);
        }
        else
        {
            SET_STEP(MSG_READ_FAILED);
            D_8006E6C8.file = 0;
        }
    }
    func_800193FC();
}

/* Choose the file to load. */
void func_8001C184()
{
    if (func_80019B10() & 1)
    {
        if (--D_8006E6C8.selected < 0)
        {
            D_8006E6C8.selected = D_8006E6C8.count - 1;
        }
    }
    else if (func_80019B44() & 1)
    {
        if (++D_8006E6C8.selected > D_8006E6C8.count - 1)
        {
            D_8006E6C8.selected = 0;
        }
    }
    else if (func_80019908() & 1)
    {
        if (!func_8001BBA4())
        {
            SET_STEP(STEP_LOAD);
        }
    }
    else if (func_800199A4() & 1)
    {
        func_8001B49C();
    }
}

/* Load it. */
void func_8001C2A0()
{
    if (func_8001BD1C(D_8006E6C8.names[D_8006E6C8.selected]))
    {
        if (!MemCardReadFile(0, D_8006E6C8.names[D_8006E6C8.selected], &D_8006E6C8.save, 0, sizeof(SaveFile)))
        {
            D_8006E6C8.file = 0;
            SET_STEP(MSG_READ_FAILED);
        }
        else
        {
            D_8006E6C8.retries = 0;
            SET_STEP(STEP_LOAD_WAIT);
        }
    }
}

void func_8001C35C()
{
    s32 cmd;
    s32 result = 0;

    if (MemCardSync(0, &cmd, &result) == 1)
    {
        if (result == McErrNone)
        {
#ifdef PLATFORM_PC
            pc_state_from_card(&D_8006E6C8.save.state);
#endif
            D_80060734 = &D_8006E6C8.save.state;
            func_8001B510();
        }
        else if (D_8006E6C8.retries++ < MAX_RETRIES)
        {
            if (!MemCardReadFile(0, D_8006E6C8.names[D_8006E6C8.selected], &D_8006E6C8.save, 0, sizeof(SaveFile)))
            {
                D_8006E6C8.file = 0;
                SET_STEP(MSG_READ_FAILED);
            }
        }
        else
        {
            SET_STEP(MSG_READ_FAILED);
            D_8006E6C8.file = 0;
        }
    }
    func_800193FC();
}

/* Choose the file to save to. */
void func_8001C478()
{
    if (func_80019B10() & 1)
    {
        if (--D_8006E6C8.selected < 0)
        {
            D_8006E6C8.selected = SAVE_FILES - 1;
        }
    }
    else if (func_80019B44() & 1)
    {
        if (++D_8006E6C8.selected >= SAVE_FILES)
        {
            D_8006E6C8.selected = 0;
        }
    }
    else if (func_800199A4() & 1)
    {
        func_8001B49C();
    }
    else if (func_80019908() & 1)
    {
        if (!func_8001BBA4())
        {
            D_8006E6C8.save.state = D_80088D20;
#ifdef PLATFORM_PC
            pc_state_to_card(&D_8006E6C8.save.state);
#endif
            if (func_8001BD1C(D_80010494[D_8006E6C8.selected]))
            {
                SET_STEP(STEP_OVERWRITE);
            }
            else
            {
                SET_STEP(STEP_CREATE);
            }
        }
    }
}

/* Ask before overwriting. */
void func_8001C600()
{
    if (func_80019908() & 1)
    {
        if (func_8001BBA4())
        {
            return;
        }
        func_8001C694();
        SET_STEP(STEP_WRITE);
    }
    else if (func_800199A4() & 1)
    {
        SET_STEP2(STEP_CHOOSE_SAVE);
    }
    func_800193FC();
}

/* Make the header of the save. */
void func_8001C694()
{
    SaveHeader header;
    s32 hours, minutes, seconds;
    s32 unused[6];

    memset(&header, 0, sizeof(header));
    seconds = D_8006E6C8.save.state.time / 60;
    minutes = seconds / 60;
    hours = minutes / 60;
    minutes %= 60;
    header.magic[0] = 'S';
    header.magic[1] = 'C';
    header.type = 0x13;
    header.blocks = SAVE_BLOCKS;
    strcpy(header.title, "\x83\x72\x81\x5B\x83\x6F\x83\x58\x81\x95\x83\x6F\x83\x62\x83\x67"
                         "\x83\x77\x83\x62\x83\x68\x81\x40\x83\x5A\x81\x5B\x83\x75\x83\x66"
                         "\x81\x5B\x83\x5E\x82\x50\x81\x40\x82\x4F\x82\x4F\x81\x46\x82\x4F\x82\x4F");
    header.title[37] = D_8006E6C8.selected + 0x50;
    header.title[41] = hours / 10 + 0x4F;
    header.title[43] = hours % 10 + 0x4F;
    header.title[47] = minutes / 10 + 0x4F;
    header.title[49] = minutes % 10 + 0x4F;
    memset(header.reserved, 0, sizeof(header.reserved));
    memcpy(header.clut, D_800102F4, sizeof(D_800102F4));
    memcpy(header.icon[0], D_80010314, sizeof(D_80010314));
    if (header.type >= 0x12)
    {
        memcpy(header.icon[1], D_80010394, sizeof(D_80010394));
    }
    if (header.type >= 0x13)
    {
        memcpy(header.icon[2], D_80010414, sizeof(D_80010414));
    }
    D_8006E6C8.save.header = header;
}

void func_8001C980()
{
    switch (MemCardCreateFile(0, D_80010494[D_8006E6C8.selected], SAVE_BLOCKS))
    {
        case McErrBlockFull:
            SET_STEP(MSG_FULL);
            break;
        case McErrCardNotExist:
            SET_STEP(MSG_NO_CARD);
            break;
        default:
            SET_STEP(MSG_WRITE_FAILED);
            break;
        case McErrNone:
        case McErrAlreadyExist:
            func_8001C694();
            if (!MemCardWriteFile(0, D_80010494[D_8006E6C8.selected], &D_8006E6C8.save, 0, sizeof(SaveFile)))
            {
                SET_STEP(MSG_WRITE_FAILED);
            }
            else
            {
                SET_STEP(STEP_WRITE_WAIT);
                D_8006E6C8.retries = 0;
            }
            break;
    }
}

void func_8001CAA8()
{
    if (!MemCardWriteFile(0, D_80010494[D_8006E6C8.selected], &D_8006E6C8.save, 0, sizeof(SaveFile)))
    {
        SET_STEP(MSG_WRITE_FAILED);
    }
    else
    {
        SET_STEP(STEP_WRITE_WAIT);
        D_8006E6C8.retries = 0;
    }
}

void func_8001CB4C()
{
    s32 cmd;
    s32 result = 0;

    if (MemCardSync(0, &cmd, &result) == 1)
    {
        if (result == McErrNone)
        {
            func_8001B49C();
        }
        else if (D_8006E6C8.retries++ < MAX_RETRIES)
        {
            if (!MemCardWriteFile(0, D_80010494[D_8006E6C8.selected], &D_8006E6C8.save, 0, sizeof(SaveFile)))
            {
                SET_STEP(MSG_WRITE_FAILED);
            }
        }
        else
        {
            SET_STEP(MSG_WRITE_FAILED);
        }
    }
    func_800193FC();
}

/* Ask before formatting. */
void func_8001CC2C()
{
    if (D_8006E6C8.mode == MODE_SAVE)
    {
        if (func_80019908() & 1)
        {
            SET_STEP(STEP_FORMAT_START);
        }
        else if (func_800199A4() & 1)
        {
            func_8001B49C();
        }
    }
    else
    {
        SET_STEP(MSG_NOT_FORMATTED);
    }
}

void func_8001CCA8()
{
    func_8001BBA4();
    SET_STEP(STEP_FORMAT);
}

void func_8001CCE4()
{
    s16 i;
    s32 result;

    for (i = 0; i < 3; i++)
    {
        result = MemCardFormat(0);
        if (result == McErrNone)
        {
            break;
        }
    }
    switch (result)
    {
        case McErrNone:
            D_8006E6C8.step = STEP_ACCEPT;
            D_8006E6C8.next = D_8006E6C8.message = STEP_LIST;
            break;
        case McErrCardNotExist:
            D_8006E6C8.step = D_8006E6C8.message = MSG_NO_CARD;
            D_8006E6C8.next = STEP_LIST;
            break;
        case McErrCardInvalid:
        default:
            D_8006E6C8.next = D_8006E6C8.message = MSG_FORMAT_FAILED;
            break;
    }
    func_800193FC();
}

/* Title screen */
void func_8001CDB0()
{
    if ((func_80019908() & 1) || (func_800199D8() & 1))
    {
        func_8001B3D4();
    }
    func_8001B398();
    func_8001D12C(D_80045D90);
}

/* A message */
void func_8001CE10()
{
    if ((func_80019908() & 1) || (func_800199A4() & 1))
    {
        func_8001B49C();
    }
    func_800193FC();
}

/* Digits of the time in the title of a file, as ASCII. */
u8* func_8001CE60(const u8* title)
{
    D_80060538[0] = title[41] - 0x4F + '0';
    D_80060538[1] = title[43] - 0x4F + '0';
    D_80060538[2] = title[47] - 0x4F + '0';
    D_80060538[3] = title[49] - 0x4F + '0';
    return D_80060538;
}

/* Draw the list of files. */
void func_8001CEA0()
{
    s32 i, j;
    MenuItem item;
    u8* digits;
    MenuItem* items = D_80046890;

    for (i = 0; i < D_8006E6C8.count; i++)
    {
        s32 empty = D_8006E6C8.headers[i].title[0] == 0;

        item = *(empty ? &items[0] : &items[1]);
        item.y += i * 20;
        if (i == D_8006E6C8.selected)
        {
            ADD_SPRITE(item.sprite + 1050, item.x, item.y, 0xFFF2, 0x80);
        }
        else
        {
            ADD_SPRITE(item.sprite + 1000, item.x, item.y, 0xFFF2, 0x80);
        }
        if (!empty)
        {
            digits = func_8001CE60(D_8006E6C8.headers[i].title);
            for (j = 0; j < 4; j++)
            {
                item = items[j + 2];
                item.sprite = digits[j] - '0' + item.sprite;
                item.y += i * 20;
                if (i == D_8006E6C8.selected)
                {
                    ADD_SPRITE(item.sprite + 1050, item.x, item.y, 0xFFF3, 0x80);
                }
                else
                {
                    ADD_SPRITE(item.sprite + 1000, item.x, item.y, 0xFFF3, 0x80);
                }
            }
        }
    }
}

/* Draw the text of a screen. */
void func_8001D12C(MenuItem* items)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (items[i].sprite == 0)
        {
            break;
        }
        ADD_SPRITE(items[i].sprite + 1000, items[i].x, items[i].y, 0xFFF2, 0x80);
    }
}

void func_8001D1C0()
{
    func_80019184();
    switch (D_8006E6C8.message)
    {
        case STEP_LIST:
        case STEP_LIST_WAIT:
            func_8001D12C(D_80046190);
            break;
        case STEP_CHOOSE:
            func_8001D12C(D_80046010);
            func_8001CEA0();
            break;
        case STEP_CHOOSE2:
            func_8001D12C(D_80046090);
            func_8001CEA0();
            break;
        case STEP_LOAD:
        case STEP_LOAD_WAIT:
            func_8001D12C(D_80046210);
            break;
        case STEP_CHOOSE_SAVE:
        case STEP_OVERWRITE:
            func_8001D12C(D_80046110);
            if (D_8006E6C8.message == STEP_CHOOSE_SAVE)
            {
                D_8005F6D4 -= 2; /* without the question */
            }
            func_8001CEA0();
            break;
        case STEP_UNFORMATTED:
            func_8001D12C(D_80046590);
            break;
        case STEP_FORMAT_START:
        case STEP_FORMAT:
            func_8001D12C(D_80046310);
            break;
        case STEP_CREATE:
        case STEP_WRITE:
        case STEP_WRITE_WAIT:
            func_8001D12C(D_80046290);
            break;
        case MSG_NO_CARD:
            func_8001D12C(D_80046610);
            break;
        case MSG_NO_FILES:
            func_8001D12C(D_80046690);
            break;
        case MSG_READ_FAILED:
            func_8001D12C(D_80046390);
            break;
        case MSG_WRITE_FAILED:
            func_8001D12C(D_80046410);
            break;
        case MSG_20:
            func_8001D12C(D_80046710);
            break;
        case MSG_FULL:
            func_8001D12C(D_80046790);
            break;
        case MSG_FORMAT_FAILED:
            func_8001D12C(D_80046490);
            break;
        case MSG_NOT_FORMATTED:
            func_8001D12C(D_80046510);
            break;
        default:
            func_8001D12C(D_80046810);
            break;
    }
}

/* Open the pause menu. */
void func_8001D368()
{
    func_8001B438();
    func_80018D30();
}
