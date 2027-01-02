#ifndef MINIGAME_A_H
#define MINIGAME_A_H

/* The tennis game. */

#include "common.h"
#include "vnm.h"
#include "pst.h"
#include "minigame.h"

/* TennisSprite.kind */
#define KIND_CURSOR 1
#define KIND_TENNIS_BALL 2
#define KIND_BONUS 3 /* gives faster shooting */
#define KIND_WALKER 4
#define KIND_BACK 5
#define KIND_FRONT 6
#define KIND_RETURN 7 /* ball shot back */
#define KIND_BUTTON 2 /* on the title screen */

typedef struct
{
    s32 kind;
    s32 x, y;
    s32 unkC[2];
    Anim* anim;
    u32 frame;
    s32 timer;
    u32 state;
    u16 unk24;
    s16 wait;
    f32 dx, dy;
    f32 fx, fy;
    s32 targetX, targetY;
    s32 steps; /* until the next stage */
    s32 stage;
    s32 right; /* faces right */
} TennisSprite;

/* The screens; they differ from the other games. */
#define SCREEN_OVER_A 2

/* Blink, and then disappear. */
#define BLINK(hit)                          \
    if (D_8006053C[i].state == hit)         \
    {                                       \
        D_8006053C[i].wait--;               \
        if (D_8006053C[i].wait & 1)         \
        {                                   \
            list[n].y = 600;                \
        }                                   \
        if (D_8006053C[i].wait == 0)        \
        {                                   \
            D_8006053C[i].kind = KIND_NONE; \
        }                                   \
    }

/* Move a ball. */
#define MOVE(i)                           \
    D_8006053C[i].fx -= D_8006053C[i].dx; \
    D_8006053C[i].x = D_8006053C[i].fx;   \
    D_8006053C[i].fy -= D_8006053C[i].dy; \
    D_8006053C[i].y = D_8006053C[i].fy;

#define BALL_HIT_VARS       \
    VnmRect* box;           \
    VnmRect* box2;          \
    s32 ax0, ax1, ay0, ay1; \
    s32 x0, x1, y0, y1;     \
    s32 n;

/* Look for a ball hitting sprite i. */
#define FOR_EACH_BALL(i, _hitboxes)                      \
    box = _hitboxes[D_8006053C[i].frame];                \
    ax0 = D_8006053C[i].x + box->x;                      \
    ax1 = ax0 + box->w;                                  \
    ay0 = D_8006053C[i].y + box->y;                      \
    ay1 = ay0 + box->h;                                  \
    do                                                   \
    {                                                    \
        box2 = D_800472DC.hitboxes[D_8006053C[n].frame]; \
        x0 = D_8006053C[n].x + box2->x;                  \
        x1 = x0 + box2->w;                               \
        y0 = D_8006053C[n].y + box2->y;                  \
        y1 = y0 + box2->h;

#define HIT (x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0)

/* clang-format off */
#define END_FOR_EACH_BALL                           \
        n++;                                        \
    } while (func_8002170C(&n));
/* clang-format on */

/* Defined in minigame_a.c */
extern VnmRect D_8005F800;
extern VnmRect D_8005F808;
extern VnmRect D_8005F810;
extern VnmRect D_8005F818;
extern VnmRect D_8005F820;
extern VnmRect D_8005F828;
extern VnmRect D_8005F830;
extern VnmRect D_8005F838;
extern VnmRect D_8005F840;
extern VnmRect D_8005F848;
extern VnmRect D_8005F850;
extern VnmRect D_8005F858;
extern VnmRect D_8005F860;
extern VnmRect D_8005F868;
extern VnmRect D_8005F870;
extern VnmRect D_8005F878;
extern VnmRect D_8005F880;
extern VnmRect D_8005F888;
extern VnmRect D_8005F890;
extern VnmRect D_8005F898;
extern VnmRect D_8005F8A0;
extern VnmRect D_8005F8A8;
extern VnmRect D_8005F8B0;
extern VnmRect D_8005F8B8;
extern VnmRect D_8005F8C0;
extern VnmRect D_8005F8C8;
extern VnmRect D_8005F8D0;
extern VnmRect D_8005F8D8;
extern VnmRect D_8005F8E0;
extern VnmRect D_8005F8E8;
extern VnmRect D_8005F8F0;
extern VnmRect D_8005F8F8;
extern VnmRect D_8005F900;
extern VnmRect D_8005F908;
extern VnmRect D_8005F910;
extern VnmRect D_8005F918;
extern VnmRect D_8005F920;
extern VnmRect D_8005F928;
extern VnmRect D_8005F930;
extern VnmRect D_8005F938;
extern VnmRect D_8005F940;
extern VnmRect D_8005F948;
extern VnmRect D_8005F950;
extern VnmRect D_8005F958;
extern VnmRect D_8005F960;
extern VnmRect D_8005F968;
extern VnmRect D_8005F970;
extern VnmRect D_8005F978;
extern VnmRect D_8005F980;
extern VnmRect D_8005F988;
extern VnmRect D_8005F990;
extern VnmRect D_8005F998;
extern VnmRect D_8005F9A0;
extern VnmRect D_8005F9A8;
extern VnmRect D_8005F9B0;
extern VnmRect D_8005F9B8;
extern VnmRect D_8005F9C0;
extern VnmRect D_8005F9C8;
extern VnmRect D_8005F9D0;
extern VnmRect D_8005F9D8;
extern VnmRect D_8005F9E0;
extern VnmRect D_8005F9E8;
extern VnmRect D_8005F9F0;
extern VnmRect D_8005F9F8;
extern VnmRect D_8005FA00;
extern VnmRect D_8005FA08;
extern VnmRect D_8005FA10;
extern VnmRect D_8005FA18;
extern VnmRect D_8005FA20;
extern VnmRect D_8005FA28;
extern VnmRect D_8005FA30;
extern VnmRect D_8005FA38;
extern VnmRect D_8005FA40;
extern VnmRect D_8005FA48;
extern VnmRect D_8005FA50;
extern VnmRect D_8005FA58;
extern VnmRect D_8005FA60;
extern VnmRect D_8005FA68;
extern VnmRect D_8005FA70;
extern VnmRect D_8005FA78;
extern VnmRect D_8005FA80;
extern VnmRect D_8005FA88;
extern VnmRect D_8005FA90;
extern VnmRect D_8005FA98;
extern VnmRect D_8005FAA0;
extern VnmRect D_8005FAA8;
extern VnmRect D_8005FAB0;
extern VnmRect D_8005FAB8;
extern VnmRect D_8005FAC0;
extern VnmRect D_8005FAC8;
extern VnmRect D_8005FAD0;
extern VnmRect D_8005FAD8;
extern VnmRect D_8005FAE0;
extern VnmRect D_8005FAE8;
extern VnmRect D_8005FAF0;
extern VnmRect D_8005FAF8;
extern VnmRect D_8005FB00;
extern VnmRect D_8005FB08;
extern VnmRect D_8005FB10;
extern VnmRect D_8005FB18;
extern VnmRect D_8005FB20;
extern VnmRect D_8005FB28;
extern VnmRect D_8005FB30;
extern VnmRect D_8005FB38;
extern VnmRect D_8005FB40;
extern VnmRect D_8005FB48;
extern VnmRect D_8005FB50;
extern VnmRect D_8005FB58;
extern VnmRect D_8005FB60;
extern VnmRect D_8005FB68;
extern VnmRect D_8005FB70;
extern VnmRect D_8005FB78;
extern VnmRect D_8005FB80;
extern VnmRect D_8005FB88;
extern VnmRect D_8005FB90;
extern VnmRect D_8005FB98;
extern VnmRect D_8005FBA0;
extern VnmRect D_8005FBA8;
extern VnmRect D_8005FBB0;
extern VnmRect D_8005FBB8;
extern VnmRect D_8005FBC0;
extern VnmRect D_8005FBC8;
extern VnmRect D_8005FBD0;
extern VnmRect D_8005FBD8;
extern VnmRect D_8005FBE0;
extern VnmRect D_8005FBE8;
extern VnmRect D_8005FBF0;
extern VnmRect D_8005FBF8;
extern VnmRect D_8005FC00;
extern s32 D_8005FC08[2];
extern VnmRect* D_80046940[34];
extern VnmRect* D_800469C8[4];
extern VnmRect* D_800469D8[6];
extern VnmRect* D_800469F0[6];
extern VnmRect* D_80046A08[9];
extern VnmRect* D_80046A2C[34];
extern VnmRect* D_80046AB4[14];
extern VnmRect* D_80046AEC[31];
extern VnmRect* D_80046B68[33];
extern VnmRect* D_80046BEC[6];
extern VnmRect* D_80046C04[6];
extern u32 D_80046C1C[4];
extern u32 D_80046C2C[6];
extern u32 D_80046C44[4];
extern u32 D_80046C54[8];
extern u32 D_80046C74[13];
extern u32 D_80046CA8[34];
extern u32 D_80046D30[14];
extern u32 D_80046D68[31];
extern u32 D_80046DE4[31];
extern u32 D_80046E60[31];
extern u32 D_80046EDC[31];
extern u32 D_80046F58[31];
extern u32 D_80046FD4[32];
extern u32 D_80047054[15];
extern u32 D_80047090[6];
extern u32 D_800470A8[6];
extern u16 D_800470C0[14];
extern u16 D_800470DC[8];
extern u16 D_800470EC[34];
extern u16 D_80047130[14];
extern u16 D_8004714C[35];
extern s32 D_80047194[34];
extern Anim D_8004721C; /* bonus */
extern Anim D_8004723C;
extern Anim D_8004725C;
extern Anim D_8004727C;
extern Anim D_8004729C;
extern Anim D_800472BC; /* cursor */
extern Anim D_800472DC; /* ball */
extern Anim D_800472FC; /* life */
extern Anim D_8004731C;
extern Anim D_8004733C;
extern Anim D_8004735C;
extern Anim D_8004737C; /* players */
extern Anim D_8004739C;
extern Anim D_800473BC;
extern Anim D_800473DC;
extern Anim D_800473FC;
extern Anim D_8004741C;
extern Anim D_8004743C;
extern Anim D_8004745C;
extern Anim D_8004747C; /* faster shooting */
extern Anim D_8004749C; /* digits */
extern Anim D_800474BC;
extern Anim D_800474DC;
extern Anim D_800474FC;
extern Anim D_8004751C; /* title screen */
extern Anim D_8004753C;
extern Anim D_8004755C;
extern Scenery D_8004757C;
extern s32 D_800475C0[14]; /* position in each frame of the players in front */
extern s32 D_800475F8[14];
extern Anim* D_80047630[3]; /* players in front, facing right */
extern Anim* D_8004763C[3]; /* and left */
extern u8 D_80047648[32];
extern s32 D_80047668[6]; /* sounds */
extern s32 D_80047680[5];
extern s32 D_80047694[11];

void func_8001D864();
void func_8001D8D0();
void func_8001D984();
void func_8001D990();
void func_8001D9F4();
void func_8001DA7C();
void func_8001DA84();
void func_8001DAA8();
s32 func_8001DB0C();
void func_8001DC18();
s32 func_8001DC38(s32 x, s32 y, s32 buttons);
s32 func_8001DF64(s32 x, s32 y, s32 buttons);
s32 func_8001E05C(s32 x, s32 y, s32 buttons);
s32 func_8001E0E8(s32 x, s32 y, s32 buttons);
s32 func_8001E154(DrawSprite* list, u32 value, s32 x, s32 y, u32* count);
s32 func_8001E2AC(DrawSprite* list, u32* count);
s32 func_8001E8D8(DrawSprite* list, u32* count);
s32 func_8001EA0C(DrawSprite* list, u32* count);
s32 func_8001EC68(DrawSprite* list, u32* count);
void func_8001ECD4();
void func_8001F288(s32 i);
void func_8001F5A0(s32 i);
void func_8001FB40(s32 i);
void func_8002041C(s32 i);
void func_800207FC(s32 i);
void func_80020EA4(s32 x, s32 y, u32 frame);
void func_800213E4(s32 i);
s32 func_8002168C();
void func_800216DC();
s32 func_8002170C(s32* i);
s32 func_800217A0();
s32 func_80021804(s32 arg0);
s32 func_800219C0(s32 sound);
s32 func_80021A1C(s32* sounds, u32 count);
void func_80021A88(s32 sound, s32 unused, s32 loop);
void func_80021AE4(s32 sound);

#endif /* MINIGAME_A_H */
