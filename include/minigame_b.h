#ifndef MINIGAME_B_H
#define MINIGAME_B_H

/* The spitting game. */

#include "common.h"
#include "vnm.h"
#include "pst.h"
#include "minigame.h"

/* SpitSprite.kind */
#define KIND_PLAYER 1
#define KIND_FLAG 2
#define KIND_SPIT 3
#define KIND_BIRD 4
#define KIND_PLANE 5
#define KIND_WINDOW 6
#define KIND_BALL 7
#define KIND_MARK 8     /* where the spit will land */
#define KIND_TARGET 9
#define KIND_CHOICE 11  /* on the title screen */

#define BIG_SPIT 17

typedef struct
{
    u32 kind;
    s32 x, y;
    s32 dx, dy;
    Anim* anim;
    u32 frame;
    s32 timer;
    u32 state;
    u16 type;  /* of spit: 0 or BIG_SPIT */
    u16 power;
} SpitSprite;

#define NONE 0x7F00

#define REMOVE(i)                     \
    D_80060598[i].kind = KIND_NONE;   \
    D_80060598[i].anim = &D_8004826C; \
    D_80060598[i].frame = 0;

#define ANIMATE(i)                                                                    \
    D_80060598[i].timer--;                                                            \
    if (D_80060598[i].timer == 0)                                                     \
    {                                                                                 \
        D_80060598[i].frame++;                                                        \
        if (D_80060598[i].frame >= D_80060598[i].anim->count)                         \
        {                                                                             \
            D_80060598[i].frame = 0;                                                  \
            D_80060598[i].timer = D_80060598[i].anim->durations[0];                   \
        }                                                                             \
        else                                                                          \
        {                                                                             \
            D_80060598[i].timer = D_80060598[i].anim->durations[D_80060598[i].frame]; \
        }                                                                             \
    }

/* Check for spit in some frames hitting sprite i. */
#define FOR_EACH_HIT(i, _anim, first, last)                                                                    \
    box = _anim.hitboxes[D_80060598[i].frame];                                                                 \
    ax0 = D_80060598[i].x + box->x;                                                                            \
    ax1 = ax0 + box->w;                                                                                        \
    ay0 = D_80060598[i].y + box->y;                                                                            \
    ay1 = ay0 + box->h;                                                                                        \
    do                                                                                                         \
    {                                                                                                          \
        box2 = D_8004824C.hitboxes[D_80060598[n].frame];                                                       \
        x0 = D_80060598[n].x + box2->x;                                                                        \
        x1 = x0 + box2->w;                                                                                     \
        y0 = D_80060598[n].y + box2->y;                                                                        \
        y1 = y0 + box2->h;                                                                                     \
        if (D_80060598[n].frame >= first && D_80060598[n].frame <= last && x1 >= ax0 && ax1 >= x0 && y1 >= ay0 \
            && ay1 >= y0)                                                                                      \
        {                                                                                                      \
            func_8002598C();

#define SPIT_HIT_VARS       \
    VnmRect* box;           \
    VnmRect* box2;          \
    s32 ax0, ax1, ay0, ay1; \
    s32 x0, x1, y0, y1;     \
    u32 n;

/* clang-format off */
#define END_FOR_EACH_HIT                 \
        }                                \
        n++;                             \
        n = func_800258CC(n);            \
    } while (n != NONE);
/* clang-format on */

#define WALK(i, first, last, _dx, _dy) \
    D_80060598[i].frame = first;       \
    D_800605CC = first;                \
    D_800605D0 = last;                 \
    D_80060598[i].dx = _dx;            \
    D_80060598[i].dy = _dy;            \
    D_80060598[i].timer = D_800483EC.durations[first];

/* Defined in minigame_b.c */
extern VnmRect D_8005FC10;
extern VnmRect D_8005FC18;
extern VnmRect D_8005FC20;
extern VnmRect D_8005FC28;
extern VnmRect D_8005FC30;
extern VnmRect D_8005FC38;
extern VnmRect D_8005FC40;
extern VnmRect D_8005FC48;
extern VnmRect D_8005FC50;
extern VnmRect D_8005FC58;
extern VnmRect D_8005FC60;
extern VnmRect D_8005FC68;
extern VnmRect D_8005FC70;
extern VnmRect D_8005FC78;
extern VnmRect D_8005FC80;
extern VnmRect D_8005FC88;
extern VnmRect D_8005FC90;
extern VnmRect D_8005FC98;
extern VnmRect D_8005FCA0;
extern VnmRect D_8005FCA8;
extern VnmRect D_8005FCB0;
extern VnmRect D_8005FCB8;
extern VnmRect D_8005FCC0;
extern VnmRect D_8005FCC8;
extern VnmRect D_8005FCD0;
extern VnmRect D_8005FCD8;
extern VnmRect D_8005FCE0;
extern VnmRect D_8005FCE8;
extern VnmRect D_8005FCF0;
extern VnmRect D_8005FCF8;
extern VnmRect D_8005FD00;
extern VnmRect D_8005FD08;
extern VnmRect D_8005FD10;
extern VnmRect D_8005FD18;
extern VnmRect D_8005FD20;
extern VnmRect D_8005FD28;
extern VnmRect D_8005FD30;
extern VnmRect D_8005FD38;
extern VnmRect D_8005FD40;
extern VnmRect D_8005FD48;
extern VnmRect D_8005FD50;
extern VnmRect D_8005FD58;
extern VnmRect D_8005FD60;
extern VnmRect D_8005FD68;
extern VnmRect D_8005FD70;
extern VnmRect D_8005FD78;
extern VnmRect D_8005FD80;
extern VnmRect D_8005FD88;
extern VnmRect D_8005FD90;
extern VnmRect D_8005FD98;
extern VnmRect D_8005FDA0;
extern VnmRect D_8005FDA8;
extern VnmRect D_8005FDB0;
extern VnmRect D_8005FDB8;
extern VnmRect D_8005FDC0;
extern VnmRect D_8005FDC8;
extern VnmRect D_8005FDD0;
extern VnmRect D_8005FDD8;
extern VnmRect D_8005FDE0;
extern VnmRect D_8005FDE8;
extern VnmRect D_8005FDF0;
extern VnmRect D_8005FDF8;
extern VnmRect D_8005FE00;
extern VnmRect D_8005FE08;
extern VnmRect D_8005FE10;
extern VnmRect D_8005FE18;
extern VnmRect D_8005FE20;
extern VnmRect D_8005FE28;
extern VnmRect D_8005FE30;
extern VnmRect D_8005FE38;
extern VnmRect D_8005FE40;
extern VnmRect D_8005FE48;
extern VnmRect D_8005FE50;
extern VnmRect D_8005FE58;
extern VnmRect D_8005FE60;
extern VnmRect D_8005FE68;
extern VnmRect D_8005FE70;
extern VnmRect D_8005FE78;
extern VnmRect D_8005FE80;
extern VnmRect D_8005FE88;
extern VnmRect D_8005FE90;
extern VnmRect D_8005FE98;
extern VnmRect D_8005FEA0;
extern VnmRect D_8005FEA8;
extern VnmRect D_8005FEB0;
extern VnmRect D_8005FEB8;
extern VnmRect D_8005FEC0;
extern VnmRect D_8005FEC8;
extern VnmRect D_8005FED0;
extern VnmRect D_8005FED8;
extern VnmRect D_8005FEE0;
extern VnmRect D_8005FEE8;
extern VnmRect D_8005FEF0;
extern VnmRect D_8005FEF8;
extern VnmRect D_8005FF00;
extern VnmRect D_8005FF08;
extern VnmRect D_8005FF10;
extern VnmRect D_8005FF18;
extern VnmRect D_8005FF20;
extern VnmRect D_8005FF28;
extern VnmRect D_8005FF30;
extern VnmRect D_8005FF38;
extern VnmRect D_8005FF40;
extern VnmRect D_8005FF48;
extern VnmRect D_8005FF50;
extern VnmRect D_8005FF58;
extern VnmRect D_8005FF60;
extern VnmRect D_8005FF68;
extern VnmRect D_8005FF70;
extern VnmRect D_8005FF78;
extern VnmRect* D_800476C0[62];
extern VnmRect* D_800477B8[6];
extern VnmRect* D_800477D0[6];
extern VnmRect* D_800477E8[7];
extern VnmRect* D_80047804[34];
extern VnmRect* D_8004788C[62];
extern VnmRect* D_80047984[8];
extern VnmRect* D_800479A4[50];
extern VnmRect* D_80047A6C[7];
extern VnmRect* D_80047A88[8];
extern u32 D_80047AA8[37];
extern u32 D_80047B3C[37];
extern u32 D_80047BD0[6];
extern u32 D_80047BE8[7];
extern u32 D_80047C04[8];
extern u32 D_80047C24[35];
extern u32 D_80047CB0[63];
extern u32 D_80047DAC[17];
extern u32 D_80047DF0[10];
extern u32 D_80047E18[52];
extern u32 D_80047EE8[7];
extern u32 D_80047F04[8];
extern u16 D_80047F24[37];
extern u16 D_80047F70[34];
extern u16 D_80047FB4[9];
extern u16 D_80047FC8[63];
extern u16 D_80048048[53];
extern s32 D_800480B4[62];
extern Anim D_800481AC; /* players */
extern Anim D_800481CC;
extern Anim D_800481EC; /* bird */
extern Anim D_8004820C; /* plane */
extern Anim D_8004822C; /* flag */
extern Anim D_8004824C; /* spit */
extern Anim D_8004826C; /* empty */
extern Anim D_8004828C; /* window */
extern Anim D_800482AC;
extern Anim D_800482CC; /* digits */
extern Anim D_800482EC;
extern Anim D_8004830C;
extern Anim D_8004832C;
extern Anim D_8004834C;
extern Anim D_8004836C;
extern Anim D_8004838C;
extern Anim D_800483AC; /* ball */
extern Anim D_800483CC; /* mark */
extern Anim D_800483EC; /* target */
extern Anim D_8004840C; /* big spit */
extern Anim D_8004842C;
extern Anim D_8004844C; /* title screen */
extern Anim D_8004846C;
extern Anim D_8004848C;
extern Anim D_800484AC;
extern Anim D_800484CC;
extern Scenery D_800484EC;
extern s32 D_80048530[15]; /* speed of the spit */
extern s32 D_8004856C[8]; /* speed of the ball in each direction */
extern s32 D_8004858C[8];
extern s32 D_800485AC[54]; /* position in each frame of the window */
extern u8 D_80048684[28]; /* sound of each voice, of the spitting game */
extern s32 D_800486A0[13]; /* sounds */
extern s32 D_800486D4[10];
extern s32 D_800486FC[4];
extern s32 D_8004870C[8];
extern s32 D_8004872C[5];
extern s32 D_80048740[10]; /* points needed in each level */
extern s32 D_80048768[10]; /* and seconds */

void func_80021B3C();
void func_80021B64();
void func_80021C00();
void func_80021D24();
void func_80021D2C();
void func_80021DB8();
void func_80021E34();
void func_80021E8C();
void func_80021EC0();
void func_80021F10();
void func_80021F64();
s32 func_80021FE0();
void func_80022124();
s32 func_80022144();
void func_800221A8(s32 points);
s32 func_800221DC(s32 x, s32 y, s32 buttons);
s32 func_80022318(s32 x, s32 y, s32 buttons);
s32 func_80022470(s32 i);
s32 func_80022534(s32 x, s32 y, s32 buttons);
s32 func_80022898(s32 x, s32 y, s32 buttons);
s32 func_80022A8C(s32 x, s32 y, s32 buttons);
s32 func_80022B0C(DrawSprite* list, u32 value, s32 x, s32 y, u32* count);
s32 func_80022C64(DrawSprite* list, u32 value, s32 x, s32 y, s32 n);
s32 func_80022D34(DrawSprite* list, u32* count);
s32 func_80023194(DrawSprite* list, u32* count);
s32 func_800232C8(DrawSprite* list, u32* count);
s32 func_80023624(DrawSprite* list, u32* count);
s32 func_800237D8(DrawSprite* list, u32* count);
s32 func_80023858(s32 buttons);
void func_80023CD0();
void func_80023CD8(s32 player, s32 buttons);
void func_80024024(s32 i);
void func_800240A8(s32 i);
void func_80024158(s32 i);
void func_800243FC(s32 i);
void func_8002469C(s32 i);
void func_80024968(s32 i);
void func_80024BEC(s32 i);
s32 func_80024D30(s32 i);
u32 func_800258CC(u32 i);
u32 func_8002593C();
void func_8002598C();
void func_800259FC();
s32 func_80025A58(s32 first);
void func_80025CA0();

#endif /* MINIGAME_B_H */
