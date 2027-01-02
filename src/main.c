#include "main.h"
#include "psyq.h"
#include "vnm.h"
#include "scene.h"
#include "screen.h"
#include "pad.h"
#include "pst.h"
#include "sound.h"
#include "xa.h"
#include "memcard.h"
#include "files.h"

char D_80045A88[256] = ".\\"; /* unused, like the two below */
char D_80045B88[20] = "Beavis & Butt-head";
char D_80045B9C[20] = "BEAVIS_AND_BUTTHEAD";

s32 D_8005F6C8 = 0;
s32 D_8005F6CC = 1; /* running */
DrawSprite* D_8005F6D0 = D_80060738;
u32 D_8005F6D4 = 0; /* sprites in the list */
s32 D_8005F6D8 = 0;
s32 D_8005F6DC = 0; /* movie to play */
s32 D_8005F6E0 = 1;

GameState* D_80060734;

void func_80011B98()
{
}

/* Error reports; compiled out. */
void func_80011BA0(char* fmt, ...)
{
}

/* Load a scene's sounds. */
s32 func_80011BB8(s32 scene)
{
    func_8001A8E8();
    if (func_8001A558(func_8001D390(scene), (u32*)D_8008DB78, 0x7800)
        && func_8001A558(func_8001D3D4(scene), (u32*)D_80095378, 0xBB800) && func_8001A870(D_8008DB78, D_80095378))
    {
        return 1;
    }
    return 0;
}

/* Load a scene's sprites. */
s32 func_80011C50(s32 scene)
{
    if (func_8001A558(func_8001D418(scene), (u32*)D_80095378, 0xBB800) && func_80019C54(D_80095378, 0xBB800))
    {
        return 1;
    }
    return 0;
}

/* Load a scene's module. */
s32 func_80011CB0(s32 scene)
{
    if (func_8001A558(func_8001D45C(scene), (u32*)&D_80150BF0, 0x14000))
    {
        func_80017C18(&D_80150BF0);
        return 1;
    }
    return 0;
}

void func_80011D04()
{
}

VnmModule* func_80011D0C(u32 scene)
{
    func_80011D04();
    DrawSync(0);
    if (!func_80011BB8(scene))
    {
        return NULL;
    }
    if (!func_80011C50(scene))
    {
        return NULL;
    }
    if (!func_80011CB0(scene))
    {
        return NULL;
    }
    if (scene >= 44)
    {
        if (scene != 44)
        {
            func_80011DC8();
        }
        else if (D_8005F6E0)
        {
            func_8001B3B8();
            D_8005F6E0 = 0;
        }
        else
        {
            func_8001B3D4();
        }
    }
    return &D_80150BF0;
}

/* Show the first layer of the module. */
void func_80011DC8()
{
    D_8005F6D0->sprite = D_80150BF0.layerSprites[0];
    D_8005F6D0->x = 0;
    D_8005F6D0->y = 0;
    D_8005F6D0->depth = 0;
    D_8005F6D0->brightness = 0x80;
    func_8001A014(D_8005F6D0, 1, D_80095378);
}

void func_80011E1C(s32 brightness)
{
    D_8005F6D0[D_8005F6D4].sprite = D_80150BF0.layerSprites[0];
    D_8005F6D0[D_8005F6D4].x = 0;
    D_8005F6D0[D_8005F6D4].y = 0;
    D_8005F6D0[D_8005F6D4].depth = 0;
    D_8005F6D0[D_8005F6D4].brightness = brightness;
    D_8005F6D4++;
}

void func_80011E68()
{
    func_8001AD48();
    func_8001AE48();
    ResetGraph(0);
    PadStop();
    MemCardStop();
    MemCardEnd();
    DsFlush();
    StopCallback();
}

void func_80011EC0()
{
    func_80019448();
    func_8001AB10();
}

s32 func_80011EE8()
{
    Bounds bounds = { 4, 10, 312, 222 };
    DVECTOR speed;
    DVECTOR pos;

    speed.vx = 2;
    speed.vy = 2;
    pos.vx = 160;
    pos.vy = 120;
    ResetCallback();
    ResetGraph(0);
    PadInit(2);
    MemCardInit(1);
    MemCardStart();
    ChangeClearPAD(0);
    func_800192EC(bounds);
    func_800193D8(speed);
    func_80019350(pos);
    DsInit();
    DsSetDebug(0);
    func_80018774(0, 0, 0, 240, 320, 240);
    func_80018958(0, 0, 0);
    SetDispMask(1);
    if (!func_8001ADF4(D_80095378, 0xBB800))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D4E0(), (u32*)D_8007E778, 0xA000))
    {
        return 0;
    }
    if (!func_8001AC9C(D_8007E778))
    {
        return 0;
    }
    if (!func_80012630())
    {
        return 0;
    }
    VSyncCallback(func_80011EC0);
    return 1;
}

s32 main()
{
    if (!func_80011EE8())
    {
        return -1;
    }
    while (D_8005F6CC)
    {
        D_8005F6D4 = 0;
        if (D_80088D20.scene < 44 && D_80088D20.nextScene == 0 && D_8005F6DC == 0 && !func_8001873C()
            && (func_800199D8() & 1))
        {
            func_8001D368();
            continue;
        }
        func_8001B550();
        func_80018998();
        if (D_80088D20.scene == 45 && ((func_800199D8() & 1) || (func_80019908() & 1)))
        {
            D_80088D20.nextScene = 44;
        }
        if (D_80088D20.scene >= 44 && D_80060734 == NULL && D_80088D20.nextScene == 0)
        {
            if (D_80088D20.scene != 44)
            {
                func_80011DC8();
                func_8001A4B4();
            }
            continue;
        }
        D_8005F6CC = !func_800123CC(D_80060734);
        func_8001A4B4();
        D_80060734 = NULL;
        if (!D_8005F6CC)
        {
            break;
        }
        if (D_8005F6DC)
        {
            func_80011D04();
            func_8001AE50(D_8005F6DC);
            D_8005F6DC = 0;
            D_80088D20.time = func_8001D770();
            func_8001A50C();
        }
    }
    func_80011E68();
    return 0;
}
