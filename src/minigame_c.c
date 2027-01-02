#include "minigame_c.h"
#include "psyq.h"
#include "vnm.h"
#include "main.h"
#include "screen.h"
#include "pad.h"
#include "pst.h"
#include "sound.h"
#include "files.h"
#include "minigame.h"
#include "minigame_b.h"

/*
 * The air guitar: play notes with one of three guitars, record them and play
 * them back.
 */

static GuitarSprite* D_8006063C;
static u32 D_80060640; /* sprites */
static VnmRect D_80060644; /* handle of the slider */
static u16 D_8006064C;
static u16 D_80060650;
static s32 D_80060654; /* 0 = title screen, 1 = playing */

u8 D_8005FF80 = MODE_STOP;
s32 D_8005FF84 = 0;
VnmRect D_8005FF88 = { 29, 175, 261, 50 };  /* guitar's controls */
VnmRect D_8005FF90 = { 29, 178, 89, 47 };   /* keys */
s32 D_8005FF98 = 0;      /* slider is being dragged */
u8 D_8005FF9C = 255;     /* guitar */
s32 D_8005FFA0 = 0;
u8 D_8005FFA4 = 24;      /* pressed button, 11 to 23 = key */
s32 D_8005FFA8 = 0;      /* time playing started */
u32* D_8005FFAC = NULL;  /* frame of the pressed button */
VnmRect* D_8005FFB0 = NULL; /* and its rectangle */
u16 D_8005FFB4 = 0;      /* notes in the song */
u16 D_8005FFB6 = 0;      /* current note */
u16 D_8005FFB8 = 0;      /* length of the song */
u16 D_8005FFBA = 0;      /* length recorded so far */
s32 D_8005FFBC = 0;      /* time of the last note */
u16 D_8005FFC0 = 0;      /* position playing started at */
u16 D_8005FFC2 = 172;    /* x of the slider's handle */
u16 D_8005FFC4 = 0;      /* position in the song */
u8 D_8005FFC6 = NOTE_OFF; /* note being played */
s32 D_8005FFC8 = 0;
u8 D_8005FFCC = 0;       /* levels of the two meters */
u8 D_8005FFCD = 0;
u8 D_8005FFCE = 0;       /* and what they move to */
u8 D_8005FFCF = 0;
s32 D_8005FFD0 = 0;      /* title music is playing */
u32 D_8005FFD4 = 0;      /* time of the last blink */

VnmRect* D_80048790[18] = { NULL };

u32 D_800487D8[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
u32 D_800487FC[3] = { 9, 10, 11 };
u32 D_80048808[7] = { 12, 13, 14, 15, 16, 17, 18 };
u32 D_80048824[9] = { 19, 20, 21, 22, 23, 24, 25, 26, 27 };

u32 D_80048848[24] = { 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51 };
u32 D_800488A8[13] = { 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64 };
u32 D_800488DC[3] = { 65, 66, 67 };
u32 D_800488E8[4] = { 68, 67, 69, 67 };
u32 D_800488F8[4] = { 70, 71, 72, 71 };
u32 D_80048908[5] = { 73, 74, 75, 74, 76 };
u32 D_8004891C[4] = { 77, 78, 79, 78 };
u32 D_8004892C[4] = { 77, 80, 81, 80 };
u32 D_8004893C[4] = { 82, 83, 84, 83 };
u32 D_8004894C[7] = { 85, 86, 87, 86, 88, 89, 90 };
u32 D_80048968[18] = { 91, 92, 93, 91, 93, 91, 92, 93, 92, 91, 92, 93, 91, 93, 91, 92, 93, 92 };
u32 D_800489B0[19] = { 94, 95, 96, 94, 96, 94, 95, 96, 95, 94, 95, 96, 94, 96, 94, 95, 96, 95, 99 };

u16 D_800489FC[9] = { 6, 6, 6, 6, 6, 6, 6, 6, 6 };
u16 D_80048A10[6] = { 10, 10, 10, 10, 10, 10 };

u16 D_80048A1C[30] = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 11, 16, 6, 0, 6, 6, 11, 6, 6, 6, 18, 6, 6, 6, 10, 6 };
u16 D_80048A58[18] = { 10, 6, 8, 6, 6, 8, 6, 6, 6, 10, 6, 8, 6, 6, 8, 6, 6, 6 };

s32 D_80048A7C[18] = { 0 };

Anim D_80048AC4 = { 0x80, 2, D_800487D8, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048AC4 };
Anim D_80048AE4 = { 0x80, 2, &D_800487D8[2], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048AE4 };
Anim D_80048B04 = { 0x80, 2, &D_800487D8[4], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048B04 };
Anim D_80048B24 = { 0x80, 1, &D_800487D8[6], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048B24 };
Anim D_80048B44 = { 0x80, 1, &D_800487D8[7], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048B44 };
Anim D_80048B64 = { 0x80, 1, &D_800487D8[8], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048B64 };
Anim D_80048B84 = { 0x80, 3, D_800487FC, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048B84 };
Anim D_80048BA4 = { 0x80, 4, D_80048808, D_80048A10, D_80048790, D_80048790, D_80048A7C, &D_80048BA4 };
Anim D_80048BC4 = { 0x80, 1, &D_80048808[4], D_80048A10, D_80048790, D_80048790, D_80048A7C, &D_80048BC4 };
Anim D_80048BE4 = { 0x80, 1, &D_80048808[5], D_80048A10, D_80048790, D_80048790, D_80048A7C, &D_80048BE4 };
Anim D_80048C04 = { 0x80, 1, &D_80048808[6], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048C04 };
Anim D_80048C24 = { 0x80, 9, D_80048824, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048C24 };
Anim D_80048C44 = { 0x80, 6, D_80048848, D_80048A10, D_80048790, D_80048790, D_80048A7C, &D_80048C44 };
Anim D_80048C64 = { 0x80, 2, &D_80048848[6], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048C64 };
Anim D_80048C84 = { 0x80, 2, &D_80048848[8], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048C84 };
Anim D_80048CA4 = { 0x80, 2, &D_80048848[10], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048CA4 };
Anim D_80048CC4 = { 0x80, 2, &D_80048848[12], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048CC4 };
Anim D_80048CE4 = { 0x80, 1, &D_80048848[14], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048CE4 };
Anim D_80048D04 = { 0x80, 1, &D_80048848[15], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048D04 };
Anim D_80048D24 = { 0x80, 2, &D_80048848[16], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048D24 };
Anim D_80048D44 = { 0x80, 2, &D_80048848[18], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048D44 };
Anim D_80048D64 = { 0x80, 2, &D_80048848[20], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048D64 };
Anim D_80048D84 = { 0x80, 2, &D_80048848[22], D_80048A10, D_80048790, D_80048790, D_80048A7C, &D_80048D84 };
Anim D_80048DA4 = { 0x80, 13, D_800488A8, D_80048A1C, D_80048790, D_80048790, D_80048A7C, &D_80048DA4 };
Anim D_80048DC4 = { 0x80, 3, D_800488DC, &D_80048A1C[14], D_80048790, D_80048790, D_80048A7C, &D_80048DC4 };
Anim D_80048DE4 = { 0x80, 4, D_800488E8, &D_80048A1C[18], D_80048790, D_80048790, D_80048A7C, &D_80048DE4 };
Anim D_80048E04 = { 0x80, 4, D_800488F8, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048E04 };
Anim D_80048E24 = { 0x80, 4, D_80048908, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048E24 };
Anim D_80048E44 = { 0x80, 1, &D_80048908[4], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048E44 };
Anim D_80048E64 = { 0x80, 4, D_8004891C, &D_80048A1C[22], D_80048790, D_80048790, D_80048A7C, &D_80048E64 };
Anim D_80048E84 = { 0x80, 4, D_8004892C, &D_80048A1C[26], D_80048790, D_80048790, D_80048A7C, &D_80048E84 };
Anim D_80048EA4 = { 0x80, 4, D_8004893C, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048EA4 };
Anim D_80048EC4 = { 0x80, 4, D_8004894C, D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048EC4 };
Anim D_80048EE4 = { 0x80, 1, &D_8004894C[4], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048EE4 };
Anim D_80048F04 = { 0x80, 1, &D_8004894C[5], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048F04 };
Anim D_80048F24 = { 0x80, 1, &D_8004894C[6], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048F24 };
Anim D_80048F44 = { 0x80, 18, D_80048968, D_80048A58, D_80048790, D_80048790, D_80048A7C, &D_80048F44 };
Anim D_80048F64 = { 0x80, 18, D_800489B0, D_80048A58, D_80048790, D_80048790, D_80048A7C, &D_80048F64 };
Anim D_80048F84 = { 0x80, 1, &D_800489B0[18], D_800489FC, D_80048790, D_80048790, D_80048A7C, &D_80048F84 };

Scenery D_80048FA4 = {
    { 0x80800080, 0, 0x7f00, 0x7f00, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    &D_80048AC4,
    { 97, 98, 0 },
};

Key D_80048FE8[13] = { { 1, { 38, 178, 5, 30 } }, { 3, { 49, 178, 5, 30 } }, { 6, { 71, 178, 5, 30 } },
    { 8, { 82, 178, 5, 30 } }, { 10, { 94, 178, 5, 30 } }, { 0, { 29, 178, 11, 47 } }, { 2, { 41, 178, 11, 47 } },
    { 4, { 52, 178, 11, 47 } }, { 5, { 63, 178, 11, 47 } }, { 7, { 74, 178, 11, 47 } }, { 9, { 85, 178, 11, 47 } },
    { 11, { 96, 178, 11, 47 } }, { 12, { 107, 178, 11, 47 } } };

VnmRect D_80049084[11] = {
    { 123, 175, 22, 10 },
    { 123, 185, 22, 10 },
    { 123, 195, 22, 11 },
    { 161, 194, 10, 10 },
    { 161, 206, 21, 11 },
    { 182, 206, 21, 11 },
    { 203, 206, 21, 11 },
    { 224, 206, 21, 11 },
    { 245, 206, 21, 11 },
    { 269, 206, 21, 11 },
    { 279, 194, 11, 10 },
};

DVECTOR D_800490DC[56] = {
    { 0, 0 },
    { 161, 194 },
    { 279, 194 },
    { 172, 194 },
    { 141, 210 },
    { 257, 177 },
    { 257, 185 },
    { 124, 210 },
    { 29, 178 },
    { 182, 206 },
    { 245, 206 },
    { 269, 206 },
    { 161, 206 },
    { 203, 206 },
    { 224, 206 },
    { 123, 175 },
    { 123, 185 },
    { 123, 195 },
    { 134, 210 },
    { 29, 171 },
    { 124, 210 },
    { 17, 170 },
    { 226, 127 },
    { 226, 127 },
    { 209, 141 },
    { 244, 141 },
    { 226, 127 },
    { 99, 107 },
    { 99, 107 },
    { 76, 137 },
    { 118, 136 },
    { 99, 107 },
    { 195, 104 },
    { 100, 78 },
    { 196, 177 },
    { 202, 177 },
    { 207, 177 },
    { 212, 177 },
    { 217, 177 },
    { 223, 177 },
    { 228, 177 },
    { 233, 177 },
    { 238, 177 },
    { 244, 177 },
    { 249, 177 },
    { 196, 185 },
    { 202, 185 },
    { 207, 185 },
    { 212, 185 },
    { 217, 185 },
    { 223, 185 },
    { 228, 185 },
    { 233, 185 },
    { 238, 185 },
    { 244, 185 },
    { 249, 185 },
};

KeySprite D_800491BC[13] = {
    { 30, 178, 0 },
    { 38, 178, 5 },
    { 41, 178, 1 },
    { 49, 178, 5 },
    { 52, 178, 2 },
    { 63, 178, 3 },
    { 71, 178, 5 },
    { 74, 178, 1 },
    { 82, 178, 5 },
    { 85, 178, 1 },
    { 94, 178, 5 },
    { 96, 178, 2 },
    { 107, 178, 4 },
};

HandSprite D_80049258[13] = {
    { 2, 0 },
    { 2, 1 },
    { 3, 0 },
    { 3, 1 },
    { 4, 0 },
    { 5, 0 },
    { 5, 1 },
    { 6, 0 },
    { 6, 1 },
    { 0, 0 },
    { 0, 1 },
    { 1, 0 },
    { 2, 0 },
};

s32 func_80025CC8()
{
    if (!func_8001A558(func_8001D390(30), D_8008DB78, sizeof(D_8008DB78)))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D3D4(30), D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    if (!func_8001A870(D_8008DB78, D_80095378))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D418(30), D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    if (!func_80019C54(D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    D_8006063C = (GuitarSprite*)&D_80150BF0;
    D_80060654 = 0;
    func_80026468();
    func_800277B0(0);
    return 1;
}

/* Set up the title screen. */
void func_80025DB8()
{
    D_8006063C[0].anim = &D_80048AC4;
    D_8006063C[0].frame = 0;
    D_8006063C[0].timer = D_80048AC4.durations[0];
    D_8006063C[0].x = 160;
    D_8006063C[0].y = 120;
    D_8006063C[0].visible = 1;
    D_8006063C[1].anim = &D_80048F64;
    D_8006063C[1].frame = 0;
    D_8006063C[1].timer = D_80048F64.durations[0];
    D_8006063C[1].x = 40;
    D_8006063C[1].y = 240;
    D_8006063C[1].visible = 2;
    D_8006063C[2].anim = &D_80048F44;
    D_8006063C[2].frame = 0;
    D_8006063C[2].timer = D_80048F44.durations[0];
    D_8006063C[2].x = 280;
    D_8006063C[2].y = 240;
    D_8006063C[2].visible = 2;
    D_80060640 = 3;
}

/* Set up the guitar. */
void func_80025E6C()
{
    u32 i;

    memset(D_8006063C, 0, 0x2800);
    D_8006063C[0].visible = 1;
    D_80060640 = 0;
    D_8006063C[0].anim = &D_80048AC4;
    D_8006063C[0].timer = D_80048AC4.durations[0];
    D_80060640++;
    D_8006063C[1].anim = &D_80048B24;
    D_8006063C[1].timer = D_80048B24.durations[0];
    D_80060640++;
    D_8006063C[2].anim = &D_80048B44;
    D_8006063C[2].timer = D_80048B44.durations[0];
    D_80060640++;
    D_8006063C[3].anim = &D_80048B64;
    D_8006063C[3].timer = D_80048B64.durations[0];
    D_80060640++;
    D_8006063C[4].anim = &D_80048B84;
    D_8006063C[4].timer = D_80048B84.durations[0];
    D_80060640++;
    D_8006063C[5].anim = &D_80048BC4;
    D_8006063C[5].timer = D_80048BC4.durations[0];
    D_80060640++;
    D_8006063C[6].anim = &D_80048BE4;
    D_8006063C[6].timer = D_80048BE4.durations[0];
    D_80060640++;
    D_8006063C[7].anim = &D_80048C24;
    D_8006063C[7].timer = D_80048C24.durations[0];
    D_80060640++;
    D_8006063C[8].anim = &D_80048C44;
    D_8006063C[8].timer = D_80048C44.durations[0];
    D_80060640++;
    D_8006063C[9].anim = &D_80048C64;
    D_8006063C[9].timer = D_80048C64.durations[0];
    D_80060640++;
    D_8006063C[10].anim = &D_80048C84;
    D_8006063C[10].timer = D_80048C84.durations[0];
    D_80060640++;
    D_8006063C[11].anim = &D_80048CA4;
    D_8006063C[11].timer = D_80048CA4.durations[0];
    D_80060640++;
    D_8006063C[12].anim = &D_80048CC4;
    D_8006063C[12].timer = D_80048CC4.durations[0];
    D_80060640++;
    D_8006063C[13].anim = &D_80048CE4;
    D_8006063C[13].timer = D_80048CE4.durations[0];
    D_80060640++;
    D_8006063C[14].anim = &D_80048D04;
    D_8006063C[14].timer = D_80048D04.durations[0];
    D_80060640++;
    D_8006063C[15].anim = &D_80048D24;
    D_8006063C[15].timer = D_80048D24.durations[0];
    D_80060640++;
    D_8006063C[16].anim = &D_80048D44;
    D_8006063C[16].timer = D_80048D44.durations[0];
    D_80060640++;
    D_8006063C[17].anim = &D_80048D64;
    D_8006063C[17].timer = D_80048D64.durations[0];
    D_80060640++;
    D_8006063C[18].anim = &D_80048C24;
    D_8006063C[18].timer = D_80048C24.durations[0];
    D_80060640++;
    D_8006063C[19].anim = &D_80048D84;
    D_8006063C[19].timer = D_80048D84.durations[0];
    D_80060640++;
    D_8006063C[20].anim = &D_80048DA4;
    D_8006063C[20].timer = D_80048DA4.durations[0];
    D_80060640++;
    D_8006063C[22].anim = &D_80048DC4;
    D_8006063C[22].timer = D_80048DC4.durations[0];
    D_80060640++;
    D_8006063C[23].anim = &D_80048DE4;
    D_8006063C[23].timer = D_80048DE4.durations[0];
    D_80060640++;
    D_8006063C[24].anim = &D_80048E04;
    D_8006063C[24].timer = D_80048E04.durations[0];
    D_80060640++;
    D_8006063C[25].anim = &D_80048E24;
    D_8006063C[25].timer = D_80048E24.durations[0];
    D_80060640++;
    D_8006063C[26].anim = &D_80048E44;
    D_8006063C[26].timer = D_80048E44.durations[0];
    D_80060640++;
    D_8006063C[27].anim = &D_80048E64;
    D_8006063C[27].timer = D_80048E64.durations[0];
    D_80060640++;
    D_8006063C[28].anim = &D_80048E84;
    D_8006063C[28].timer = D_80048E84.durations[0];
    D_80060640++;
    D_8006063C[29].anim = &D_80048EA4;
    D_8006063C[29].timer = D_80048EA4.durations[0];
    D_80060640++;
    D_8006063C[30].anim = &D_80048EC4;
    D_8006063C[30].timer = D_80048EC4.durations[0];
    D_80060640++;
    D_8006063C[31].anim = &D_80048EE4;
    D_8006063C[31].timer = D_80048EE4.durations[0];
    D_80060640++;
    D_8006063C[32].anim = &D_80048F04;
    D_8006063C[32].timer = D_80048F04.durations[0];
    D_80060640++;
    D_8006063C[33].anim = &D_80048F24;
    D_8006063C[33].timer = D_80048F24.durations[0];
    D_80060640++;
    D_8006063C[21].anim = &D_80048F84;
    D_8006063C[21].timer = D_80048F84.durations[0];
    D_80060640++;
    for (i = 34; i < 56; i++)
    {
        D_8006063C[i].anim = &D_80048BA4;
        D_8006063C[i].timer = D_80048BA4.durations[0];
        D_80060640++;
    }
    for (i = 1; i < 34; i++)
    {
        D_8006063C[i].x = D_800490DC[i].vx;
        D_8006063C[i].y = D_800490DC[i].vy;
    }
    D_8006063C[19].visible = 1;
    D_8006063C[19].frame = D_8005FFA0;
    D_8006063C[4].visible = 1;
    D_8006063C[24].visible = 1;
    D_8006063C[24].frame = 3;
    D_8006063C[25].visible = 1;
    D_8006063C[25].frame = 3;
    D_8006063C[29].visible = 1;
    D_8006063C[29].frame = 3;
    D_8006063C[30].visible = 1;
    D_8006063C[30].frame = 3;
    D_8006063C[26].visible = 1;
    D_8006063C[31].visible = 1;
    D_8006063C[32].visible = 0;
    D_8006063C[33].visible = 0;
    D_8006063C[21].visible = 1;
    D_800739D8.magic = 0x47524941;
    D_800739D8.notes[0].note = NOTE_END;
    func_80027728();
    func_800277B0(0);
}

void func_80026468()
{
    switch (D_80060654)
    {
        case 0:
            func_80025DB8();
            break;
        case 1:
            func_80025E6C();
            break;
    }
}

/* Run a frame of the game. */
s32 func_800264B4(s32 x, s32 y, s32 buttons)
{
    DVECTOR pos;
    u32 now;
    s32 step;
    s32 i;
    s32 note;
    u16 position;
    s32 blink;
    u8 guitar;
    GuitarSprite* sprite;

    now = TIME;
    if (D_8005FF80 == MODE_PLAY)
    {
        if (now - D_8005FFBC >= D_800739D8.notes[D_8005FFB6].time)
        {
            func_80027D6C(D_800739D8.notes[D_8005FFB6].note);
            if (D_8005FFB6 < D_8005FFB4 && D_800739D8.notes[++D_8005FFB6].note != NOTE_END)
            {
                func_800279E8(D_800739D8.notes[D_8005FFB6].note);
            }
            else
            {
                func_80027728();
            }
        }
    }
    MOVE_LEVEL(D_8005FFCC, D_8005FFCE)
    MOVE_LEVEL(D_8005FFCD, D_8005FFCF)
    if (D_8005FFC8 && (u32)(TIME - D_8005FFBC) >= 1000)
    {
        func_80028080();
    }
    D_80060650 = x;
    D_8006063C[0].x = x;
    D_8006063C[0].y = y;
    pos.vx = x;
    pos.vy = y;
    if (D_80060650 < 172)
    {
        D_80060650 = 172;
    }
    else if (D_80060650 > 272)
    {
        D_80060650 = 272;
    }
    if (buttons & 1)
    {
    press:
        func_80027818();
        D_8006063C[0].frame = 1;
        if (IN_RECT(&pos, &D_8005FF88))
        {
            if (D_8005FF80 != MODE_PLAY && IN_RECT(&pos, &D_8005FF90))
            {
                for (i = 0; i < 13; i++)
                {
                    if (IN_RECT(&pos, &D_80048FE8[i].rect))
                    {
                        note = D_80048FE8[i].note;
                        D_8005FFB0 = &D_80048FE8[i].rect;
                        D_8006063C[8].visible = 1;
                        D_8006063C[8].x = D_800491BC[note].x;
                        D_8006063C[8].y = D_800491BC[note].y;
                        D_8006063C[8].frame = D_800491BC[note].frame;
                        D_8005FFA4 = note + 11;
                        func_800279E8(note);
                        break;
                    }
                }
            }
            else if (D_8005FF80 != MODE_PLAY && IN_RECT(&pos, &D_80060644))
            {
                D_8005FF98 = 1;
            }
            else
            {
                for (i = 0; i < 11; i++)
                {
                    if (IN_RECT(&pos, &D_80049084[i]))
                    {
                        D_8005FFA4 = i;
                        D_8005FFB0 = &D_80049084[i];
                        switch (i)
                        {
                            case 0:
                                guitar = 0;
                                goto select;
                            case 1:
                                guitar = 1;
                                goto select;
                            case 2:
                                guitar = 2;
                            select:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    func_800277B0(guitar);
                                    sprite = &D_8006063C[guitar + 15];
                                    D_8005FFAC = &sprite->frame;
                                    sprite->frame = 0;
                                }
                                break;
                            case 4:
                                func_80027728();
                                D_8005FFAC = &D_8006063C[12].frame;
                                D_8006063C[12].frame = 0;
                                break;
                            case 5:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    func_80027574();
                                    D_8005FFAC = &D_8006063C[9].frame;
                                    D_8006063C[9].frame = 0;
                                }
                                break;
                            case 8:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    func_80027624();
                                    D_8005FFAC = &D_8006063C[10].frame;
                                    D_8006063C[10].frame = 0;
                                }
                                break;
                            case 9:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    func_8002764C();
                                    D_8005FFAC = &D_8006063C[11].frame;
                                    D_8006063C[11].frame = 0;
                                }
                                break;
                            case 6:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    D_8005FFB6 = 0;
                                    D_8006063C[13].visible = 1;
                                    goto moved;
                                }
                                break;
                            case 7:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    D_8005FFB6 = D_8005FFB4;
                                    D_8006063C[14].visible = 1;
                                    goto moved;
                                }
                                break;
                            case 3:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    if (D_8005FFB6 != 0)
                                    {
                                        D_8005FFB6--;
                                    }
                                    D_8006063C[1].visible = 1;
                                    goto moved;
                                }
                                break;
                            case 10:
                                if (D_8005FF80 == MODE_STOP)
                                {
                                    if (D_8005FFB6 < D_8005FFB4)
                                    {
                                        D_8005FFB6++;
                                    }
                                    D_8006063C[2].visible = 1;
                                    goto moved;
                                }
                                break;
                        }
                        break;
                    }
                }
            }
        }
    }
    else if (buttons & 0x8000)
    {
        if (!D_8005FF98)
        {
            if (IN_RECT(&pos, D_8005FFB0))
            {
                if (D_8005FFA4 == 3)
                {
                    if (D_8005FFB6 != 0)
                    {
                        D_8005FFB6--;
                        goto moved;
                    }
                }
                else if (D_8005FFA4 == 10)
                {
                    if (D_8005FFB6 < D_8005FFB4)
                    {
                        D_8005FFB6++;
                    moved:
                        func_80027910();
                    }
                }
            }
            else
            {
                goto press;
            }
        }
    }
    else
    {
        func_80027818();
    }
    if (D_8005FF80 != MODE_STOP)
    {
        D_8005FFC4 = D_8005FFC0 + (now - D_8005FFA8);
        if (D_8005FFC4 > D_8005FFBA && D_8005FF80 != MODE_PLAY)
        {
            if (D_8005FFC4 < SONG_LENGTH)
            {
                D_8005FFBA = D_8005FFC4;
            }
            else
            {
                D_8005FFBA = D_8005FFC4 = SONG_LENGTH;
                func_80027728();
            }
        }
    }
    if (D_8005FFD4 + 1000 < now)
    {
        D_8005FFD4 = now;
    }
    blink = now > D_8005FFD4 + 500;
    switch (D_8005FF80)
    {
        case MODE_PLAY:
            if (D_8005FFA4 != 5)
            {
                D_8006063C[9].visible = blink;
                D_8006063C[9].frame = 1;
            }
            else
            {
                D_8006063C[9].visible = 1;
                D_8006063C[9].frame = 0;
            }
            break;
        case MODE_RECORD:
            if (D_8005FFA4 != 8)
            {
                D_8006063C[10].visible = blink;
                D_8006063C[10].frame = 1;
            }
            else
            {
                D_8006063C[10].visible = 1;
                D_8006063C[10].frame = 0;
            }
            break;
        case MODE_OVERDUB:
            if (D_8005FFA4 != 9)
            {
                D_8006063C[11].visible = blink;
                D_8006063C[11].frame = 1;
            }
            else
            {
                D_8006063C[11].visible = 1;
                D_8006063C[11].frame = 0;
            }
            break;
    }
    func_80027FF0();
    return 1;
}

/* Run a frame of the title screen. */
s32 func_80026EC4(s32 x, s32 y, s32 buttons)
{
    u32 i;

    if (buttons & 1)
    {
        func_8001A97C(0);
        D_8005FFD0 = 0;
        D_80060654 = 1;
        func_800193FC();
        func_80026468();
        D_8005F6C8 = 0;
        return 1;
    }
    if (!D_8005FFD0)
    {
        D_8005FFD0 = 1;
        func_8001AA3C(0, 1);
    }
    D_8006063C[0].x = x;
    D_8006063C[0].y = y;
    for (i = 1; i < D_80060640; i++)
    {
        if (D_8006063C[i].visible)
        {
            D_8006063C[i].timer--;
            if (D_8006063C[i].timer == 0)
            {
                D_8006063C[i].frame++;
                if (D_8006063C[i].frame >= D_8006063C[i].anim->count)
                {
                    D_8006063C[i].frame = 0;
                    D_8006063C[i].timer = D_8006063C[i].anim->durations[0];
                }
                else
                {
                    D_8006063C[i].timer = D_8006063C[i].anim->durations[D_8006063C[i].frame];
                }
            }
        }
    }
    return 1;
}

s32 func_80027008(s32 x, s32 y, s32 buttons)
{
    s32 r;

    switch (D_80060654)
    {
        case 0:
            r = func_80026EC4(x, y, buttons);
            break;
        case 1:
            r = func_800264B4(x, y, buttons);
            break;
    }
    return r;
}

/* Add the sprites of the game to a list. */
s32 func_80027058(DrawSprite* list, u32* count)
{
    s32 n;
    u32 i;
    s32 j;
    s32 color;
    u16 x;

    memset(list, 0, 256 * sizeof(DrawSprite));
    n = 0;
    for (i = 0; i < 256; i++)
    {
        if (D_8006063C[i].visible)
        {
            list[n].sprite = D_8006063C[i].anim->sprites[D_8006063C[i].frame];
            list[n].x = D_8006063C[i].x;
            list[n].y = D_8006063C[i].y;
            list[n].depth = 255 - i;
            list[n].brightness = 128;
            n++;
        }
    }
    list[n].sprite = D_8006063C[3].anim->sprites[0];
    if (D_8005FF98)
    {
        D_8005FFC2 = D_80060650;
    }
    else if (D_8005FFB8 != 0)
    {
        D_8005FFC2 = (u32)(D_8005FFC4 * 100) / D_8005FFB8 + 172;
    }
    else
    {
        D_8005FFC2 = 172;
    }
    x = D_8005FFC2;
    if (x > 272)
    {
        x = 272;
    }
    D_80060644.x = x;
    D_80060644.y = 194;
    D_80060644.w = 6;
    D_80060644.h = 10;
    D_8005FFC2 = x;
    list[n].x = x;
    list[n].y = 194;
    list[n].depth = 254;
    list[n].brightness = 128;
    n++;
    if (D_8005FF80 != MODE_STOP)
    {
        for (j = 34; j < D_8005FFCC + 34; j++)
        {
            if (j < 39)
            {
                color = 0;
            }
            else if (j < 41)
            {
                color = 1;
            }
            else if (j < 43)
            {
                color = 2;
            }
            else
            {
                color = 3;
            }
            list[n].sprite = D_8006063C[j].anim->sprites[color];
            list[n].x = D_800490DC[j].vx;
            list[n].y = D_800490DC[j].vy;
            list[n].depth = 254;
            list[n].brightness = 128;
            n++;
        }
        for (j = 45; j < D_8005FFCD + 45; j++)
        {
            if (j < 50)
            {
                color = 0;
            }
            else if (j < 52)
            {
                color = 1;
            }
            else if (j < 54)
            {
                color = 2;
            }
            else
            {
                color = 3;
            }
            list[n].sprite = D_8006063C[j].anim->sprites[color];
            list[n].x = D_800490DC[j].vx;
            list[n].y = D_800490DC[j].vy;
            list[n].depth = 254;
            list[n].brightness = 128;
            n++;
        }
    }
    if (D_80048FA4.backgrounds[0] != 0)
    {
        list[n].sprite = D_80048FA4.backgrounds[0];
        list[n].x = 0;
        list[n].y = 0;
        list[n].depth = 0;
        list[n].brightness = 128;
        n++;
    }
    *count = n;
    return 1;
}

/* Add the sprites of the title screen to a list. */
s32 func_800273FC(DrawSprite* list, u32* count)
{
    u32 i;
    s32 n;

    n = 0;
    list[n].sprite = D_8006063C[0].anim->sprites[0];
    list[n].x = D_8006063C[0].x;
    list[n].y = D_8006063C[0].y;
    list[n].depth = 2000;
    list[n].brightness = 128;
    n++;
    for (i = 1; i < D_80060640; i++)
    {
        if (D_8006063C[i].visible)
        {
            list[n].sprite = D_8006063C[i].anim->sprites[D_8006063C[i].frame];
            list[n].x = D_8006063C[i].x;
            list[n].y = D_8006063C[i].y;
            list[n].depth = D_8006063C[i].y + 16;
            list[n].brightness = 128;
            n++;
        }
    }
    if (D_80048FA4.backgrounds[1] != 0)
    {
        list[n].sprite = D_80048FA4.backgrounds[1];
        list[n].x = 0;
        list[n].y = 0;
        list[n].depth = 0;
        list[n].brightness = 128;
        n++;
    }
    *count = n;
    return 1;
}

s32 func_80027528(DrawSprite* list, u32* count)
{
    switch (D_80060654)
    {
        case 0:
            func_800273FC(list, count);
            break;
        case 1:
            func_80027058(list, count);
            break;
    }
    return 1;
}

/* Play the song. */
void func_80027574()
{
    if (D_800739D8.notes[D_8005FFB6].note != NOTE_END)
    {
        D_8005FF80 = MODE_PLAY;
        D_8006063C[5].visible = 1;
        D_8006063C[6].visible = 0;
        D_8006063C[12].visible = 0;
        D_8005FFA8 = TIME;
        D_8005FFC0 = D_8005FFC4;
        func_800279E8(D_800739D8.notes[D_8005FFB6].note);
    }
}

void func_80027624()
{
    D_8005FF80 = MODE_RECORD;
    func_80027674();
}

void func_8002764C()
{
    D_8005FF80 = MODE_OVERDUB;
    func_80027674();
}

/* Start recording. */
void func_80027674()
{
    D_8006063C[5].visible = 1;
    D_8006063C[6].visible = 0;
    D_8006063C[12].visible = 0;
    D_8005FFBC = D_8005FFA8 = TIME;
    D_8005FFBA = D_8005FFC0 = D_8005FFC4;
    D_8005FFB4 = D_8005FFB6;
    D_8005FFB8 = SONG_LENGTH;
    D_800739D8.notes[D_8005FFB6].note = NOTE_OFF;
    D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 0;
    D_8005FF84 = 1;
}

/* Stop. */
void func_80027728()
{
    func_80027D6C(D_8005FFC6);
    if (D_8005FF80 == MODE_RECORD || D_8005FF80 == MODE_OVERDUB)
    {
        D_8005FFB8 = D_8005FFBA;
        D_800739D8.notes[D_8005FFB4].note = NOTE_END;
    }
    D_8005FF80 = MODE_STOP;
    D_8006063C[5].visible = 0;
    D_8006063C[6].visible = 1;
    D_8006063C[12].visible = 1;
    D_8006063C[12].frame = 1;
    D_8006063C[9].visible = 0;
    D_8006063C[10].visible = 0;
    D_8006063C[11].visible = 0;
    func_80028080();
}

/* Choose a guitar. */
void func_800277B0(u8 guitar)
{
    func_80028080();
    if (guitar != 255)
    {
        D_8005FF9C = guitar;
        D_8006063C[15].visible = D_8006063C[16].visible = D_8006063C[17].visible = 0;
        D_8006063C[guitar + 15].visible = 1;
        D_8006063C[guitar + 15].frame = 1;
        D_8006063C[4].frame = guitar;
    }
}

/* Release the pressed button. */
void func_80027818()
{
    if (D_8005FF98)
    {
        D_8005FF98 = 0;
        D_8005FFC4 = (D_8005FFC2 - 172) * D_8005FFB8 / 100;
        func_80027958();
    }
    else
    {
        switch (D_8005FFA4)
        {
            case 3:
                D_8006063C[1].visible = 0;
                break;
            case 6:
                D_8006063C[13].visible = 0;
                break;
            case 7:
                D_8006063C[14].visible = 0;
                break;
            case 0:
            case 1:
            case 2:
            case 4:
            case 5:
            case 8:
            case 9:
                *D_8005FFAC = 1;
                break;
            case 10:
                D_8006063C[2].visible = 0;
                break;
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
                func_80027D6C(D_8005FFA4 - 11);
                break;
        }
    }
    D_8005FFA4 = 24;
    D_8005FFB0 = NULL;
    D_8006063C[0].frame = 0;
}

/* Position of the current note. */
void func_80027910()
{
    s32 i;

    D_8005FFC4 = 0;
    for (i = 0; i < D_8005FFB6; i++)
    {
        D_8005FFC4 += D_800739D8.notes[i].time;
    }
}

/* Move to the note at the current position. */
void func_80027958()
{
    u16 time = 0;

    D_8005FFB6 = 0;
    while (1)
    {
        if (D_8005FFC4 < D_800739D8.notes[D_8005FFB6].time + time)
        {
            break;
        }
        time += D_800739D8.notes[D_8005FFB6].time;
        if (D_8005FFB6 >= D_8005FFB4)
        {
            break;
        }
        D_8005FFB6++;
    }
    D_8005FFC4 = time;
}

/* Sound of a note. */
s32 func_800279BC(u8 guitar, u8 note)
{
    s32 g = (2 - guitar) * 13;
    s32 n = note + 1;
    return g + n;
}

/* Start a note. */
void func_800279E8(u8 note)
{
    if (D_8005FFC6 != NOTE_OFF)
    {
        if (D_8005FFC6 == note)
        {
            return;
        }
        func_80027D6C(D_8005FFC6);
    }
    if (note != NOTE_OFF)
    {
        func_8001AA3C(func_800279BC(D_8005FF9C, note), 0);
        D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 10;
        if (D_8005FFA0)
        {
            D_8006063C[20].visible = 1;
            D_8006063C[20].frame = note;
        }
        else
        {
            D_8006063C[7].visible = 1;
            D_8006063C[7].frame = D_80049258[note].frame;
            if (D_80049258[note].flash)
            {
                D_8006063C[18].visible = 1;
                D_8006063C[18].frame = 7;
            }
        }
    }
    else
    {
        D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 0;
    }
    D_8005FFC6 = note;
    if (D_8005FF80 == MODE_RECORD || D_8005FF80 == MODE_OVERDUB)
    {
        D_8006064C = TIME - D_8005FFBC;
        D_800739D8.notes[D_8005FFB4].time = D_8006064C;
        if (D_8005FFB4 < 2048)
        {
            D_8005FFB4++;
        }
        D_800739D8.notes[D_8005FFB4].note = note;
    }
    D_8005FFBC = TIME;
    if (note != NOTE_OFF)
    {
        D_8005FFC8 = 0;
        switch (D_8005FF9C)
        {
            case 0:
                D_8006063C[23].visible = 1;
                D_8006063C[26].visible = 0;
                D_8006063C[23].frame = 0;
                D_8006063C[23].timer = D_80048DE4.durations[0];
                D_8006063C[24].frame = 0;
                D_8006063C[24].timer = D_80048E04.durations[0];
                D_8006063C[25].frame = 0;
                D_8006063C[25].timer = D_80048E24.durations[0];
                D_8006063C[28].visible = 1;
                D_8006063C[31].visible = 0;
                D_8006063C[28].frame = 0;
                D_8006063C[28].timer = D_80048E84.durations[0];
                D_8006063C[29].frame = 0;
                D_8006063C[29].timer = D_80048EA4.durations[0];
                D_8006063C[30].frame = 0;
                D_8006063C[30].timer = D_80048EC4.durations[0];
                break;
            case 1:
                D_8006063C[27].visible = 1;
                D_8006063C[31].visible = 0;
                D_8006063C[27].frame = 0;
                D_8006063C[27].timer = D_80048E64.durations[0];
                D_8006063C[29].frame = 0;
                D_8006063C[29].timer = D_80048EA4.durations[0];
                D_8006063C[30].frame = 0;
                D_8006063C[30].timer = D_80048EC4.durations[0];
                break;
            case 2:
                D_8006063C[22].visible = 1;
                D_8006063C[26].visible = 0;
                D_8006063C[22].frame = 0;
                D_8006063C[22].timer = D_80048DC4.durations[0];
                D_8006063C[24].frame = 0;
                D_8006063C[24].timer = D_80048E04.durations[0];
                D_8006063C[25].frame = 0;
                D_8006063C[25].timer = D_80048E24.durations[0];
                break;
        }
    }
}

/* End a note. */
void func_80027D6C(u8 note)
{
    if (note == D_8005FFC6)
    {
        if (note != NOTE_OFF)
        {
            func_8001A97C(func_800279BC(D_8005FF9C, note));
        }
        D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 0;
        D_8005FFC6 = NOTE_OFF;
        D_8006063C[18].visible = 0;
        D_8006063C[20].visible = 0;
        D_8006063C[7].visible = 0;
        D_8006063C[8].visible = 0;
        D_8006064C = TIME - D_8005FFBC;
        if (D_8005FF80 == MODE_RECORD || D_8005FF80 == MODE_OVERDUB)
        {
            if (D_8005FFBA + D_8006064C > SONG_LENGTH)
            {
                D_8006064C = SONG_LENGTH - D_8005FFBA;
            }
            D_800739D8.notes[D_8005FFB4].time = D_8006064C;
            if (D_8005FFB4 < 2048)
            {
                D_8005FFB4++;
            }
            D_800739D8.notes[D_8005FFB4].note = NOTE_OFF;
            D_8005FFBC = TIME;
        }
        if (note != NOTE_OFF)
        {
            if (D_8005FF80 == MODE_STOP)
            {
                D_8005FFC8 = 1;
                D_8005FFBC = TIME;
            }
            switch (D_8005FF9C)
            {
                case 0:
                    D_8006063C[23].frame = 3;
                    D_8006063C[23].timer = -1;
                    D_8006063C[24].frame = 3;
                    D_8006063C[24].timer = -1;
                    D_8006063C[25].frame = 3;
                    D_8006063C[25].timer = -1;
                    D_8006063C[28].frame = 3;
                    D_8006063C[28].timer = -1;
                    D_8006063C[29].frame = 3;
                    D_8006063C[29].timer = -1;
                    D_8006063C[30].frame = 3;
                    D_8006063C[30].timer = -1;
                    break;
                case 1:
                    D_8006063C[27].frame = 3;
                    D_8006063C[27].timer = -1;
                    D_8006063C[29].frame = 3;
                    D_8006063C[29].timer = -1;
                    D_8006063C[30].frame = 3;
                    D_8006063C[30].timer = -1;
                    break;
                case 2:
                    D_8006063C[22].frame = D_8005FF9C;
                    D_8006063C[22].timer = -1;
                    D_8006063C[24].frame = 3;
                    D_8006063C[24].timer = -1;
                    D_8006063C[25].frame = 3;
                    D_8006063C[25].timer = -1;
                    break;
            }
        }
    }
}

/* Animate the audience. */
void func_80027FF0()
{
    s32 i;

    for (i = 22; i < 32; i++)
    {
        if (D_8006063C[i].visible)
        {
            D_8006063C[i].timer--;
            if (D_8006063C[i].timer == 0)
            {
                if (D_8006063C[i].frame < D_8006063C[i].anim->count - 1)
                {
                    D_8006063C[i].frame++;
                    D_8006063C[i].timer = D_8006063C[i].anim->durations[D_8006063C[i].frame];
                }
                else
                {
                    D_8006063C[i].timer = -1;
                }
            }
        }
    }
}

void func_80028080()
{
    D_8005FFC8 = 0;
    D_8006063C[23].visible = 0;
    D_8006063C[22].visible = 0;
    D_8006063C[26].visible = 1;
    D_8006063C[24].frame = 0;
    D_8006063C[24].timer = -1;
    D_8006063C[25].frame = 0;
    D_8006063C[25].timer = -1;
    D_8006063C[28].visible = 0;
    D_8006063C[27].visible = 0;
    D_8006063C[31].visible = 1;
    D_8006063C[29].frame = 0;
    D_8006063C[29].timer = -1;
    D_8006063C[30].frame = 0;
    D_8006063C[30].timer = -1;
}

s32 func_800280CC(s32 first)
{
    DVECTOR pos;
    s32 x, y;
    u32 frames;
    s32 quit;
    s32 buttons;
    s32 now;

    D_8005F6C8 = 0;
    quit = 0;
    if (!func_80025CC8())
    {
        return 0;
    }
    do
    {
        D_8005F6D4 = 0;
        func_80018998();
        func_800193C4(&pos);
        x = pos.vx;
        y = pos.vy;
        if (D_8005F6C8 == 0)
        {
            D_8005F6C8 = TIME;
            frames = 1;
        }
        else
        {
            now = TIME;
            frames = (u32)(now - D_8005F6C8) * 3 / 50;
            D_8005F6C8 = now - (now - D_8005F6C8 - frames * 50 / 3);
        }
        if (frames != 0)
        {
            if (D_80060654 == 1 && (func_800199D8() & 1))
            {
                quit = 1;
            }
            buttons = func_80019908();
            while (!quit && frames != 0)
            {
                quit = !func_80027008(x, y, buttons);
                buttons &= ~1;
                frames--;
            }
            if (!quit)
            {
                if (!func_80027528(D_8005F6D0, &D_8005F6D4))
                {
                    break;
                }
                quit = !func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378);
                if (!quit)
                {
                    func_8001A4B4();
                }
            }
        }
    } while (!quit);
    func_800193FC();
    func_80025CA0();
    func_8001A50C();
    return 1;
}

/* Wait until a sound has ended. */
s32 func_80028320(s32 sound)
{
    return func_8001A930(sound - 1);
}

s32 func_80028340(s32* sounds, u32 count)
{
    u32 i;
    s32 r = 0;

    for (i = 0; !r && i < count; i++)
    {
        r = func_80028320(sounds[i]);
    }
    return r;
}

void func_800283AC(s32 sound, s32 unused, s32 loop)
{
    func_8001AA3C(sound - 1, loop);
}

void func_800283D0(s32 sound)
{
    func_8001A97C(sound - 1);
}
