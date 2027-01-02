#ifndef MINIGAME_D_H
#define MINIGAME_D_H

/* The bug shooter. */

#include "common.h"
#include "vnm.h"
#include "pst.h"
#include "minigame.h"

/* Insects: speed in a direction, and the food to protect. */
typedef struct
{
    s32 dx, dy;
} Speed;

typedef struct
{
    Anim* anim;
    Anim* unk4;
    Anim* carried;
    s32 x, y;
} Food;

/* InsectSprite.kind; 1 to 5 are insects */
#define KIND_TITLE 2
#define KIND_FLY 5     /* carries a bomb */
#define KIND_FOOD 6
#define KIND_SMOKE 7
#define KIND_BOMB 8
#define KIND_NEW_BOMB 9

/* InsectSprite.state */
#define STATE_ATTACK 1
#define STATE_GRAB 2
#define STATE_CARRY 3
#define STATE_BURN 4
#define STATE_BURNT 6
#define STATE_GHOST 7
#define STATE_STUNNED 8
#define STATE_FOOD 9   /* food */
#define STATE_GRABBED 10
#define STATE_CARRIED 11
#define STATE_GONE 13

typedef struct
{
    u32 kind;
    s32 x, y;       /* 16.16 */
    s32 depth;
    s32 dx, dy;
    Anim* anim;
    u32 frame;
    s32 timer;
    s32 other;      /* food it carries, or insect carrying it */
    s32 carrying;   /* 0 or 8, offset in the animations */
    s16 direction;
    u16 state;
    u16 side;       /* of the screen it came from */
    u16 heat;
    u16 smokeTimer;
    u16 stunTimer;
    s32 burning;
    Anim* oldAnim;  /* before being stunned */
    s32 oldFrame;
    s32 oldTimer;
    u16 oldState;
    s32 inCorner;
} InsectSprite;

#define FIRST_FOOD 3
#define FIRST_FREE 12

#define FIXED(n) ((n) << 16)

#define SET_ANIM(s, a) \
    (s).anim = a;      \
    (s).frame = 0;     \
    (s).timer = (s).anim->durations[0];

#define MOVE_CURSOR(_x, _y)     \
    D_80060658[0].x = _x;       \
    D_80060658[0].y = _y;       \
    if (D_80060658[0].x >= 320) \
    {                           \
        D_80060658[0].x = 319;  \
    }                           \
    if (D_80060658[0].y >= 240) \
    {                           \
        D_80060658[0].y = 239;  \
    }                           \
    if (D_80060658[0].x < 0)    \
    {                           \
        D_80060658[0].x = 0;    \
    }                           \
    if (D_80060658[0].y < 0)    \
    {                           \
        D_80060658[0].y = 0;    \
    }

extern s32 D_800779E0[5]; /* insects of each kind */
extern s32 D_800779F4[5]; /* and their limits */

/* Defined in minigame_d.c */
extern VnmRect D_8005FFD8;
extern VnmRect D_8005FFE0;
extern VnmRect D_8005FFE8;
extern VnmRect D_8005FFF0;
extern VnmRect D_8005FFF8;
extern VnmRect D_80060000;
extern VnmRect D_80060008;
extern VnmRect D_80060010;
extern VnmRect D_80060018;
extern VnmRect D_80060020;
extern VnmRect D_80060028;
extern VnmRect D_80060030;
extern VnmRect D_80060038;
extern VnmRect D_80060040;
extern VnmRect D_80060048;
extern VnmRect D_80060050;
extern VnmRect D_80060058;
extern VnmRect D_80060060;
extern VnmRect D_80060068;
extern VnmRect D_80060070;
extern VnmRect D_80060078;
extern VnmRect D_80060080;
extern VnmRect D_80060088;
extern VnmRect D_80060090;
extern VnmRect D_80060098;
extern VnmRect D_800600A0;
extern VnmRect D_800600A8;
extern VnmRect D_800600B0;
extern VnmRect D_800600B8;
extern VnmRect D_800600C0;
extern VnmRect D_800600C8;
extern VnmRect D_800600D0;
extern VnmRect D_800600D8;
extern VnmRect D_800600E0;
extern VnmRect D_800600E8;
extern VnmRect D_800600F0;
extern VnmRect D_800600F8;
extern VnmRect D_80060100;
extern VnmRect D_80060108;
extern VnmRect D_80060110;
extern VnmRect D_80060118;
extern VnmRect D_80060120;
extern VnmRect D_80060128;
extern VnmRect D_80060130;
extern VnmRect D_80060138;
extern VnmRect D_80060140;
extern VnmRect D_80060148;
extern VnmRect D_80060150;
extern VnmRect D_80060158;
extern VnmRect D_80060160;
extern VnmRect D_80060168;
extern VnmRect D_80060170;
extern VnmRect D_80060178;
extern VnmRect D_80060180;
extern VnmRect D_80060188;
extern VnmRect D_80060190;
extern VnmRect D_80060198;
extern VnmRect D_800601A0;
extern VnmRect D_800601A8;
extern VnmRect D_800601B0;
extern VnmRect D_800601B8;
extern VnmRect D_800601C0;
extern VnmRect D_800601C8;
extern VnmRect D_800601D0;
extern VnmRect D_800601D8;
extern VnmRect D_800601E0;
extern VnmRect D_800601E8;
extern VnmRect D_800601F0;
extern VnmRect D_800601F8;
extern VnmRect D_80060200;
extern VnmRect D_80060208;
extern VnmRect D_80060210;
extern VnmRect D_80060218;
extern VnmRect D_80060220;
extern VnmRect D_80060228;
extern VnmRect D_80060230;
extern VnmRect D_80060238;
extern VnmRect D_80060240;
extern VnmRect D_80060248;
extern VnmRect D_80060250;
extern VnmRect D_80060258;
extern VnmRect D_80060260;
extern VnmRect D_80060268;
extern VnmRect D_80060270;
extern VnmRect D_80060278;
extern VnmRect D_80060280;
extern VnmRect D_80060288;
extern VnmRect D_80060290;
extern VnmRect D_80060298;
extern VnmRect D_800602A0;
extern VnmRect D_800602A8;
extern VnmRect D_800602B0;
extern VnmRect D_800602B8;
extern VnmRect D_800602C0;
extern VnmRect D_800602C8;
extern VnmRect D_800602D0;
extern VnmRect D_800602D8;
extern VnmRect D_800602E0;
extern VnmRect D_800602E8;
extern VnmRect D_800602F0;
extern VnmRect D_800602F8;
extern VnmRect D_80060300;
extern VnmRect D_80060308;
extern VnmRect D_80060310;
extern VnmRect D_80060318;
extern VnmRect D_80060320;
extern VnmRect D_80060328;
extern VnmRect D_80060330;
extern VnmRect D_80060338;
extern VnmRect D_80060340;
extern VnmRect D_80060348;
extern VnmRect D_80060350;
extern VnmRect D_80060358;
extern VnmRect D_80060360;
extern VnmRect D_80060368;
extern VnmRect D_80060370;
extern VnmRect D_80060378;
extern VnmRect D_80060380;
extern VnmRect D_80060388;
extern VnmRect D_80060390;
extern VnmRect D_80060398;
extern VnmRect D_800603A0;
extern VnmRect D_800603A8;
extern VnmRect D_800603B0;
extern VnmRect D_800603B8;
extern VnmRect D_800603C0;
extern VnmRect D_800603C8;
extern VnmRect D_800603D0;
extern VnmRect D_800603D8;
extern VnmRect D_800603E0;
extern VnmRect D_800603E8;
extern VnmRect D_800603F0;
extern VnmRect D_800603F8;
extern VnmRect D_80060400;
extern VnmRect D_80060408;
extern VnmRect D_80060410;
extern VnmRect D_80060418;
extern VnmRect D_80060420;
extern VnmRect D_80060428;
extern VnmRect D_80060430;
extern VnmRect D_80060438;
extern VnmRect D_80060440;
extern VnmRect D_80060448;
extern VnmRect D_80060450;
extern VnmRect D_80060458;
extern VnmRect D_80060460;
extern VnmRect D_80060468;
extern VnmRect D_80060470;
extern VnmRect D_80060478;
extern VnmRect D_80060480;
extern VnmRect D_80060488;
extern VnmRect D_80060490;
extern VnmRect D_80060498;
extern VnmRect D_800604A0;
extern VnmRect D_800604A8;
extern VnmRect D_800604B0;
extern VnmRect D_800604B8;
extern VnmRect* D_800492C0[14];
extern VnmRect* D_800492F8[3];
extern VnmRect* D_80049304[3];
extern VnmRect* D_80049310[3];
extern VnmRect* D_8004931C[3];
extern VnmRect* D_80049328[3];
extern VnmRect* D_80049334[3];
extern VnmRect* D_80049340[3];
extern VnmRect* D_8004934C[11];
extern VnmRect* D_80049378[14];
extern VnmRect* D_800493B0[14];
extern VnmRect* D_800493E8[3];
extern VnmRect* D_800493F4[3];
extern VnmRect* D_80049400[3];
extern VnmRect* D_8004940C[3];
extern VnmRect* D_80049418[3];
extern VnmRect* D_80049424[3];
extern VnmRect* D_80049430[3];
extern VnmRect* D_8004943C[11];
extern VnmRect* D_80049468[14];
extern VnmRect* D_800494A0[14];
extern VnmRect* D_800494D8[3];
extern VnmRect* D_800494E4[3];
extern VnmRect* D_800494F0[3];
extern VnmRect* D_800494FC[3];
extern VnmRect* D_80049508[3];
extern VnmRect* D_80049514[3];
extern VnmRect* D_80049520[3];
extern VnmRect* D_8004952C[11];
extern VnmRect* D_80049558[14];
extern VnmRect* D_80049590[14];
extern VnmRect* D_800495C8[4];
extern VnmRect* D_800495D8[4];
extern VnmRect* D_800495E8[4];
extern VnmRect* D_800495F8[4];
extern VnmRect* D_80049608[4];
extern VnmRect* D_80049618[4];
extern VnmRect* D_80049628[4];
extern VnmRect* D_80049638[4];
extern VnmRect* D_80049648[4];
extern VnmRect* D_80049658[7];
extern VnmRect* D_80049674[6];
extern VnmRect* D_8004968C[8];
extern u32 D_800496AC[3];
extern u32 D_800496B8[3];
extern u32 D_800496C4[3];
extern u32 D_800496D0[3];
extern u32 D_800496DC[3];
extern u32 D_800496E8[3];
extern u32 D_800496F4[3];
extern u32 D_80049700[11];
extern u32 D_8004972C[14];
extern u32 D_80049764[14];
extern u32 D_8004979C[3];
extern u32 D_800497A8[3];
extern u32 D_800497B4[3];
extern u32 D_800497C0[3];
extern u32 D_800497CC[3];
extern u32 D_800497D8[3];
extern u32 D_800497E4[3];
extern u32 D_800497F0[11];
extern u32 D_8004981C[14];
extern u32 D_80049854[14];
extern u32 D_8004988C[3];
extern u32 D_80049898[3];
extern u32 D_800498A4[3];
extern u32 D_800498B0[3];
extern u32 D_800498BC[3];
extern u32 D_800498C8[3];
extern u32 D_800498D4[3];
extern u32 D_800498E0[11];
extern u32 D_8004990C[14];
extern u32 D_80049944[14];
extern u32 D_8004997C[3];
extern u32 D_80049988[3];
extern u32 D_80049994[3];
extern u32 D_800499A0[3];
extern u32 D_800499AC[3];
extern u32 D_800499B8[3];
extern u32 D_800499C4[3];
extern u32 D_800499D0[11];
extern u32 D_800499FC[14];
extern u32 D_80049A34[14];
extern u32 D_80049A6C[3];
extern u32 D_80049A78[3];
extern u32 D_80049A84[3];
extern u32 D_80049A90[3];
extern u32 D_80049A9C[3];
extern u32 D_80049AA8[3];
extern u32 D_80049AB4[3];
extern u32 D_80049AC0[11];
extern u32 D_80049AEC[14];
extern u32 D_80049B24[15];
extern u32 D_80049B60[4];
extern u32 D_80049B70[4];
extern u32 D_80049B80[4];
extern u32 D_80049B90[4];
extern u32 D_80049BA0[4];
extern u32 D_80049BB0[4];
extern u32 D_80049BC0[4];
extern u32 D_80049BD0[4];
extern u32 D_80049BE0[4];
extern u32 D_80049BF0[6];
extern u32 D_80049C08[10];
extern u32 D_80049C30[15];
extern u32 D_80049C6C[6];
extern u32 D_80049C84[8];
extern u16 D_80049CA4[5];
extern u16 D_80049CB0[14];
extern u16 D_80049CCC[13];
extern u16 D_80049CE8[13];
extern s32 D_80049D04[14];
extern Anim D_80049D3C;
extern Anim D_80049D5C;
extern Anim D_80049D7C;
extern Anim D_80049D9C;
extern Anim D_80049DBC;
extern Anim D_80049DDC;
extern Anim D_80049DFC;
extern Anim D_80049E1C;
extern Anim D_80049E3C;
extern Anim D_80049E5C;
extern Anim D_80049E7C;
extern Anim D_80049E9C;
extern Anim D_80049EBC;
extern Anim D_80049EDC;
extern Anim D_80049EFC;
extern Anim D_80049F1C;
extern Anim D_80049F3C;
extern Anim D_80049F5C;
extern Anim D_80049F7C;
extern Anim D_80049F9C;
extern Anim D_80049FBC;
extern Anim D_80049FDC;
extern Anim D_80049FFC;
extern Anim D_8004A01C;
extern Anim D_8004A03C;
extern Anim D_8004A05C;
extern Anim D_8004A07C;
extern Anim D_8004A09C;
extern Anim D_8004A0BC;
extern Anim D_8004A0DC;
extern Anim D_8004A0FC;
extern Anim D_8004A11C;
extern Anim D_8004A13C;
extern Anim D_8004A15C;
extern Anim D_8004A17C;
extern Anim D_8004A19C;
extern Anim D_8004A1BC;
extern Anim D_8004A1DC;
extern Anim D_8004A1FC;
extern Anim D_8004A21C;
extern Anim D_8004A23C;
extern Anim D_8004A25C;
extern Anim D_8004A27C;
extern Anim D_8004A29C;
extern Anim D_8004A2BC;
extern Anim D_8004A2DC;
extern Anim D_8004A2FC;
extern Anim D_8004A31C;
extern Anim D_8004A33C;
extern Anim D_8004A35C;
extern Anim D_8004A37C;
extern Anim D_8004A39C;
extern Anim D_8004A3BC;
extern Anim D_8004A3DC;
extern Anim D_8004A3FC;
extern Anim D_8004A41C;
extern Anim D_8004A43C;
extern Anim D_8004A45C;
extern Anim D_8004A47C;
extern Anim D_8004A49C;
extern Anim D_8004A4BC;
extern Anim D_8004A4DC;
extern Anim D_8004A4FC;
extern Anim D_8004A51C;
extern Anim D_8004A53C;
extern Anim D_8004A55C;
extern Anim D_8004A57C;
extern Anim D_8004A59C;
extern Anim D_8004A5BC;
extern Anim D_8004A5DC;
extern Anim D_8004A5FC;
extern Anim D_8004A61C;
extern Anim D_8004A63C;
extern Anim D_8004A65C;
extern Anim D_8004A67C;
extern Anim D_8004A69C;
extern Anim D_8004A6BC;
extern Anim D_8004A6DC;
extern Anim D_8004A6FC;
extern Anim D_8004A71C;
extern Anim D_8004A73C;
extern Anim D_8004A75C;
extern Anim D_8004A77C;
extern Anim D_8004A79C;
extern Anim D_8004A7BC;
extern Anim D_8004A7DC;
extern Anim D_8004A7FC;
extern Anim D_8004A81C;
extern Anim D_8004A83C;
extern Anim D_8004A85C;
extern Anim D_8004A87C;
extern Anim D_8004A89C;
extern Anim D_8004A8BC;
extern Anim D_8004A8DC;
extern Anim D_8004A8FC;
extern Anim D_8004A91C;
extern Anim D_8004A93C;
extern Anim D_8004A95C;
extern Anim D_8004A97C;
extern Anim D_8004A99C;
extern Anim D_8004A9BC;
extern Anim D_8004A9DC;
extern Anim D_8004A9FC;
extern Anim D_8004AA1C;
extern Anim D_8004AA3C;
extern Anim D_8004AA5C;
extern Anim D_8004AA7C;
extern Anim D_8004AA9C;
extern Anim D_8004AABC;
extern Anim D_8004AADC;
extern Anim D_8004AAFC;
extern Anim D_8004AB1C;
extern Anim D_8004AB3C;
extern Anim D_8004AB5C;
extern Anim D_8004AB7C;
extern Anim D_8004AB9C;
extern Anim D_8004ABBC;
extern Anim D_8004ABDC;
extern Anim D_8004ABFC;
extern Anim D_8004AC1C;
extern Anim D_8004AC3C;
extern Anim D_8004AC5C;
extern Anim D_8004AC7C;
extern Anim D_8004AC9C;
extern Anim D_8004ACBC;
extern Anim D_8004ACDC;
extern Anim D_8004ACFC;
extern Anim D_8004AD1C;
extern Anim D_8004AD3C;
extern Anim D_8004AD5C;
extern Anim D_8004AD7C; /* bomb */
extern Anim D_8004AD9C;
extern Anim D_8004ADBC;
extern Anim D_8004ADDC;
extern Anim D_8004ADFC;
extern Anim D_8004AE1C;
extern Anim D_8004AE3C;
extern Anim D_8004AE5C;
extern Anim D_8004AE7C;
extern Anim D_8004AE9C;
extern Anim D_8004AEBC;
extern Anim D_8004AEDC;
extern Anim D_8004AEFC;
extern Anim D_8004AF1C;
extern Anim D_8004AF3C;
extern Anim D_8004AF5C;
extern Anim D_8004AF7C;
extern Anim D_8004AF9C;
extern Anim D_8004AFBC;
extern Anim D_8004AFDC;
extern Anim D_8004AFFC;
extern Anim D_8004B01C;
extern Anim D_8004B03C;
extern Anim D_8004B05C;
extern Anim D_8004B07C;
extern Anim D_8004B09C;
extern Anim D_8004B0BC;
extern Anim D_8004B0DC;
extern Anim D_8004B0FC; /* smoke */
extern Anim D_8004B11C; /* magnifying glass */
extern Anim D_8004B13C;
extern Anim D_8004B15C;
extern Anim D_8004B17C;
extern Anim D_8004B19C;
extern Anim D_8004B1BC;
extern Anim D_8004B1DC;
extern Anim D_8004B1FC;
extern Anim D_8004B21C; /* digits */
extern Anim D_8004B23C;
extern Anim D_8004B25C;
extern Anim D_8004B27C;
extern Anim D_8004B29C;
extern Anim D_8004B2BC;
extern Scenery D_8004B2DC;
extern Speed D_8004B320[16]; /* speed in each direction, then while carrying */
extern Food D_8004B3A0[9]; /* food */
extern Anim* D_8004B454[18];
extern Anim* D_8004B49C[18];
extern Anim* D_8004B4E4[18];
extern Anim* D_8004B52C[18];
extern Anim* D_8004B574[18];
extern Anim** D_8004B5BC[6]; /* animations of each insect */
extern s32 D_8004B5D4[6]; /* points for each insect */
extern s32 D_8004B5EC[4]; /* sounds */
extern s32 D_8004B5FC[3];
extern s32 D_8004B608[3];
extern s32 D_8004B614[10];

void func_800283F0();
void func_800284C0();
void func_80028674();
void func_8002867C();
void func_800286E8();
void func_800286F0();
void func_800287C4();
void func_80028808();
void func_80028844();
void func_800288C0();
s32 func_800288E0();
s32 func_80028A10(u32* sprite);
void func_80028A90(s32* x, s32* y, u16* direction, u16* side);
s32 func_80028BB0(s32 x, s32 y, s32 insect);
s32 func_80028D28(s32 x, s32 y);
void func_80028DE4(s32 i);
s32 func_80028E00(s32 x, s32 y);
void func_80028F08(s32 i);
s32 func_80028F34(s32 kind, u16 direction, s32 carrying, s32 x, s32 y, u16 side, u16 state);
void func_800290F8(s32 i);
void func_80029144(s32 i);
void func_80029244(s32 i);
void func_800293B8(s32 kind);
s32 func_8002941C(s32 i);
void func_80029470(s32 i);
void func_80029554(s32 i);
void func_80029C08(s32 i);
void func_80029C28(s32 i);
void func_80029C48(s32 i);
void func_80029C68(s32 i);
void func_80029C94(s32 i);
void func_80029CFC(s32 i);
void func_80029DA4(s32 bomb);
s32 func_8002A160(s32 insect, u32* food);
s32 func_8002A288(s32 i);
s32 func_8002A364(s32 i);
s32 func_8002A428(s32 i);
void func_8002A4B4(s32 buttons);
s32 func_8002A750(s32 x, s32 y, s32 buttons);
s32 func_8002AAE4(s32 x, s32 y, s32 buttons);
s32 func_8002ADB8(s32 x, s32 y, s32 buttons);
s32 func_8002AF3C();
s32 func_8002AF9C(s32 x, s32 y, s32 buttons);
s32 func_8002B01C(DrawSprite* list, u32 value, s32 x, s32 y, u32* count);
s32 func_8002B174(DrawSprite* list, u32* count);
s32 func_8002B404(DrawSprite* list, u32* count);
s32 func_8002B664(DrawSprite* list, u32* count);
s32 func_8002B7A0(DrawSprite* list, u32* count);
s32 func_8002B88C(DrawSprite* list, u32* count);
s32 func_8002B97C();
s32 func_8002BA18();
s32 func_8002BAB4();
s32 func_8002BB0C();
s32 func_8002BB64();
s32 func_8002BC04(s32 first);

#endif /* MINIGAME_D_H */
