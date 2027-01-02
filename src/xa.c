#include "xa.h"
#include "psyq.h"
#include "main.h"
#include "screen.h"
#include "pad.h"
#include "sound.h"
#include "files.h"

static u32* D_80060504[2]; /* run levels */
static s32 D_8006050C;     /* and the one in use */
static u32* D_80060510[2]; /* decoded slices */
static volatile s32 D_80060518; /* and the one in use */
static RECT D_8006051C;    /* slice being decoded */
static volatile s32 D_80060524; /* frame decoded */
static s32 D_80060528;     /* stop */
static s32 D_8006052C;
static u32 D_80060530;     /* last frame */
static u32* D_80060534;    /* ring buffer */

/* Length of each movie */
u32 D_80045D5C[13] = { 374, 528, 252, 446, 3310, 588, 186, 1807, 1476, 1381, 96, 246, 970 };

s32 func_8001ADF4(u8* buf, u32 size)
{
    u8* p;

    if (size < 0x19E00)
    {
        return 0;
    }
    p = buf + 0x10000;
    D_80060504[0] = (u32*)p;
    p += 0x28000;
    D_80060504[1] = (u32*)p;
    p += 0x28000;
    D_80060510[0] = (u32*)p;
    p += 0x1E00;
    D_80060534 = (u32*)buf;
    D_80060510[1] = (u32*)p;
    return 1;
}

void func_8001AE48()
{
}

/* Play a movie. */
void func_8001AE50(u32 movie)
{
    DslFILE file;
    u8 result[8];
    s32 id;

    if (movie == 0 || movie >= 14)
    {
        return;
    }
    D_80060528 = 0;
    D_80060530 = D_80045D5C[movie - 1];
    func_8001A7AC();
    VSyncCallback(NULL);
    if (DsSearchFile(&file, func_8001D4A0(movie - 1)) == NULL)
    {
        return;
    }
    func_800193FC();
    DrawSync(0);
    func_8001AD84();
    D_8006050C = 0;
    D_80060518 = 0;
    D_80060524 = 0;
    func_80018A64(&D_8006051C);
    D_8006051C.w = 16;
    DecDCTReset(0);
    DecDCToutCallback(func_8001B240);
    StSetRing(D_80060534, 32);
    StSetStream(0, 1, -1, 0, 0);
    while (DsRead2(&file.pos, 0x1C0) == 0)
    {
    }
    D_8006052C = VSync(-1);
    if (func_8001B114())
    {
        while (!D_80060528)
        {
            func_80019448();
            DecDCTin(D_80060504[D_8006050C], 2);
            DecDCTout(D_80060510[D_80060518], D_8006051C.w * D_8006051C.h / 2);
            if (!func_8001B114())
            {
                break;
            }
            DecDCTinSync(0);
            while (!D_80060524)
            {
            }
            func_80018998();
            func_80018A64(&D_8006051C);
            D_8006051C.w = 16;
            if ((func_800199D8() & 1) || (func_80019908() & 1))
            {
                D_80060528 = 1;
            }
        }
    }
    func_8001ADC0();
    VSync(0);
    DecDCToutCallback(NULL);
    DecDCTReset(1);
    StUnSetRing();
    if (DsSystemStatus() == 2)
    {
        while (DsSystemStatus() == 2)
        {
            VSync(0);
        }
    }
    while ((id = DsCommand(DslPause, 0, 0, -1)) == 0)
    {
    }
    while (DsSync(id, result) == 0)
    {
    }
    VSyncCallback(func_80011EC0);
}

/* Decode the next frame's run levels. */
s32 func_8001B114()
{
    u32* frame;
    s32 tries = 0x800000;

    if (DsStatus() & DslStatShellOpen)
    {
        return 0;
    }
    while (func_8001B1B8(&frame) == 0)
    {
        if (--tries == 0)
        {
            return 0;
        }
    }
    if (frame == NULL)
    {
        return 0;
    }
    D_8006050C = D_8006050C ? 0 : 1;
    DecDCTvlc(frame, D_80060504[D_8006050C]);
    StFreeRing(frame);
    return 1;
}

/* Wait for the next frame. */
s32 func_8001B1B8(u32** frame)
{
    u32* addr;
    u32* header;
    s32 tries = 0x800000;

    if (DsStatus() & DslStatShellOpen)
    {
        return 0;
    }
    while (StGetNext(&addr, &header))
    {
        if (--tries == 0)
        {
            return 0;
        }
    }
    D_80060528 = header[2] >= D_80060530;
    *frame = addr;
    return 1;
}

/* A slice has been decoded. */
void func_8001B240()
{
    RECT rect = D_8006051C;
    s32 id = D_80060518;
    s32 next = D_80060518 ? 0 : 1;

    D_80060518 = next;
    D_8006051C.x += D_8006051C.w;
    if (D_8006051C.x < 320)
    {
        DecDCTout(D_80060510[next], D_8006051C.w * D_8006051C.h / 2);
    }
    else
    {
        D_80060524 = 1;
    }
    LoadImage(&rect, D_80060510[id]);
}
