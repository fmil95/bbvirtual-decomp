#include "minigame_b.h"
#include "psyq.h"
#include "vnm.h"
#include "main.h"
#include "screen.h"
#include "pad.h"
#include "pst.h"
#include "sound.h"
#include "files.h"
#include "random.h"
#include "minigame.h"
#include "minigame_a.h"
#include "minigame_c.h"

/*
 * The spitting game: spit from the roof of the school.
 */

static SpitSprite* D_80060598;
static u32 D_8006059C; /* sprites */
static s32 D_800605A0; /* game over sound is playing */
static s32 D_800605A4; /* time until the game over screen closes */
static s32 D_800605A8; /* hit the target with a big spit */
static s32 D_800605AC; /* played for the first time, in the story */
static s32 D_800605B0; /* times until the next sprites */
static s32 D_800605B4;
static u32 D_800605B8; /* hits */
static s32 D_800605BC;
static s32 D_800605C0;
static s32 D_800605C4;
static s32 D_800605C8; /* window to open */
static s32 D_800605CC; /* first and last frames of the target walking */
static s32 D_800605D0;
static s32 D_800605D4;
static s32 D_800605D8; /* state of the target before it was hit */
static u32 D_800605DC; /* big spits */
static s32 D_800605E0;
static s32 D_800605E4;
static s32 D_800605E8;
static s32 D_800605EC; /* type of the spit */
static u32 D_800605F0; /* high score */
static u32 D_800605F4; /* points needed for the last level */
static u32 D_800605F8; /* score */
static u32 D_800605FC; /* points needed */
static u32 D_80060600; /* level */
static s32 D_80060604; /* seconds left */
static s32 D_80060608;
static s32 D_8006060C; /* frames until the next second */
static s32 D_80060610; /* timers of the bonus screen */
static s32 D_80060614;
static s32 D_80060618;
static s32 D_8006061C; /* the game is ending */
static s32 D_80060620; /* second player was chosen */
static Anim* D_80060624; /* player */
static u32 D_80060628; /* screen */
static s32* D_8006062C; /* sounds of the player */
static s32 D_80060630;
static s32* D_80060634; /* after hitting something */
static s32 D_80060638;

/* Clickable areas */
VnmRect D_8005FC10 = { -4, -26, 14, 16 };
VnmRect D_8005FC18 = { -45, -43, 86, 38 };
VnmRect D_8005FC20 = { -24, -17, 48, 14 };
VnmRect D_8005FC28 = { -1, -11, 4, 11 };
VnmRect D_8005FC30 = { -2, -15, 6, 8 };
VnmRect D_8005FC38 = { -3, -24, 8, 8 };
VnmRect D_8005FC40 = { -3, -31, 7, 9 };
VnmRect D_8005FC48 = { -3, -33, 8, 8 };
VnmRect D_8005FC50 = { -3, -34, 8, 10 };
VnmRect D_8005FC58 = { -2, -34, 7, 8 };
VnmRect D_8005FC60 = { -1, -34, 6, 7 };
VnmRect D_8005FC68 = { -1, -34, 5, 6 };
VnmRect D_8005FC70 = { -1, -34, 4, 4 };
VnmRect D_8005FC78 = { 0, -34, 3, 4 };
VnmRect D_8005FC80 = { -1, -34, 4, 3 };
VnmRect D_8005FC88 = { 0, -33, 3, 3 };
VnmRect D_8005FC90 = { -1, -35, 5, 5 };
VnmRect D_8005FC98 = { -3, -37, 9, 9 };
VnmRect D_8005FCA0 = { -4, -39, 12, 13 };
VnmRect D_8005FCA8 = { -3, -11, 7, 8 };
VnmRect D_8005FCB0 = { -3, -15, 8, 9 };
VnmRect D_8005FCB8 = { -5, -24, 11, 13 };
VnmRect D_8005FCC0 = { -4, -31, 10, 13 };
VnmRect D_8005FCC8 = { -5, -34, 11, 13 };
VnmRect D_8005FCD0 = { -5, -34, 11, 11 };
VnmRect D_8005FCD8 = { -4, -34, 9, 10 };
VnmRect D_8005FCE0 = { -4, -34, 9, 9 };
VnmRect D_8005FCE8 = { -3, -34, 7, 8 };
VnmRect D_8005FCF0 = { -2, -34, 6, 7 };
VnmRect D_8005FCF8 = { -2, -34, 5, 6 };
VnmRect D_8005FD00 = { -2, -34, 4, 5 };
VnmRect D_8005FD08 = { -7, -38, 13, 13 };
VnmRect D_8005FD10 = { -10, -44, 22, 22 };
VnmRect D_8005FD18 = { -13, -47, 27, 27 };
VnmRect D_8005FD20 = { -17, -49, 32, 30 };
VnmRect D_8005FD28 = { -17, -50, 34, 33 };
VnmRect D_8005FD30 = { -46, -6, 7, 6 };
VnmRect D_8005FD38 = { -46, -12, 11, 12 };
VnmRect D_8005FD40 = { -47, -15, 17, 15 };
VnmRect D_8005FD48 = { -46, -14, 20, 12 };
VnmRect D_8005FD50 = { -47, -10, 24, 10 };
VnmRect D_8005FD58 = { -41, -11, 22, 11 };
VnmRect D_8005FD60 = { -33, -10, 15, 10 };
VnmRect D_8005FD68 = { -32, -10, 14, 10 };
VnmRect D_8005FD70 = { -32, -9, 13, 9 };
VnmRect D_8005FD78 = { -32, -10, 13, 10 };
VnmRect D_8005FD80 = { -34, -11, 24, 11 };
VnmRect D_8005FD88 = { -30, -12, 25, 9 };
VnmRect D_8005FD90 = { -24, -10, 24, 10 };
VnmRect D_8005FD98 = { -18, -11, 22, 11 };
VnmRect D_8005FDA0 = { -14, -11, 24, 10 };
VnmRect D_8005FDA8 = { -9, -12, 25, 9 };
VnmRect D_8005FDB0 = { -3, -10, 24, 10 };
VnmRect D_8005FDB8 = { 4, -11, 22, 11 };
VnmRect D_8005FDC0 = { 11, -10, 15, 10 };
VnmRect D_8005FDC8 = { 12, -10, 13, 10 };
VnmRect D_8005FDD0 = { 10, -11, 24, 11 };
VnmRect D_8005FDD8 = { 15, -12, 25, 9 };
VnmRect D_8005FDE0 = { 22, -16, 22, 16 };
VnmRect D_8005FDE8 = { 34, -16, 9, 16 };
VnmRect D_8005FDF0 = { 35, -12, 9, 12 };
VnmRect D_8005FDF8 = { 38, -6, 6, 6 };
VnmRect D_8005FE00 = { 38, -6, 4, 4 };
VnmRect D_8005FE08 = { 36, -6, 7, 6 };
VnmRect D_8005FE10 = { 31, -12, 12, 12 };
VnmRect D_8005FE18 = { 27, -15, 17, 15 };
VnmRect D_8005FE20 = { 24, -12, 20, 12 };
VnmRect D_8005FE28 = { 19, -11, 22, 11 };
VnmRect D_8005FE30 = { 13, -11, 24, 11 };
VnmRect D_8005FE38 = { 7, -11, 25, 9 };
VnmRect D_8005FE40 = { 4, -10, 24, 10 };
VnmRect D_8005FE48 = { 1, -11, 22, 11 };
VnmRect D_8005FE50 = { 1, -10, 15, 10 };
VnmRect D_8005FE58 = { 2, -10, 13, 10 };
VnmRect D_8005FE60 = { 2, -9, 13, 9 };
VnmRect D_8005FE68 = { -7, -11, 24, 11 };
VnmRect D_8005FE70 = { -14, -11, 25, 9 };
VnmRect D_8005FE78 = { -21, -10, 24, 11 };
VnmRect D_8005FE80 = { -27, -11, 23, 11 };
VnmRect D_8005FE88 = { -34, -12, 24, 11 };
VnmRect D_8005FE90 = { -44, -18, 22, 16 };
VnmRect D_8005FE98 = { -44, -16, 9, 16 };
VnmRect D_8005FEA0 = { -46, -12, 9, 12 };
VnmRect D_8005FEA8 = { -45, -6, 7, 6 };
VnmRect D_8005FEB0 = { -45, -4, 6, 5 };
VnmRect D_8005FEB8 = { -5, -5, 9, 9 };
VnmRect D_8005FEC0 = { -6, -5, 11, 11 };
VnmRect D_8005FEC8 = { -6, -4, 9, 9 };
VnmRect D_8005FED0 = { -5, -5, 10, 10 };
VnmRect D_8005FED8 = { -5, -3, 9, 9 };
VnmRect D_8005FEE0 = { -6, -5, 10, 10 };
VnmRect D_8005FEE8 = { -4, -4, 9, 9 };
VnmRect D_8005FEF0 = { -6, -4, 10, 10 };
VnmRect D_8005FEF8 = { -13, -16, 26, 16 };
VnmRect D_8005FF00 = { -12, -16, 24, 16 };
VnmRect D_8005FF08 = { -10, -19, 18, 20 };
VnmRect D_8005FF10 = { -8, -20, 15, 23 };
VnmRect D_8005FF18 = { -8, -20, 16, 22 };
VnmRect D_8005FF20 = { -10, -18, 19, 20 };
VnmRect D_8005FF28 = { -12, -17, 24, 16 };
VnmRect D_8005FF30 = { -10, -18, 20, 19 };
VnmRect D_8005FF38 = { -9, -19, 18, 20 };
VnmRect D_8005FF40 = { -12, -17, 24, 17 };
VnmRect D_8005FF48 = { -7, -80, 17, 81 };
VnmRect D_8005FF50 = { -22, -91, 45, 93 };
VnmRect D_8005FF58 = { -21, -92, 43, 95 };
VnmRect D_8005FF60 = { -12, -75, 21, 75 };
VnmRect D_8005FF68 = { -21, -85, 38, 86 };
VnmRect D_8005FF70 = { -9, -9, 17, 15 };
VnmRect D_8005FF78 = { -11, -10, 19, 16 };

VnmRect* D_800476C0[62] = { NULL };
VnmRect* D_800477B8[6] = { &D_8005FC10, &D_8005FC10, &D_8005FC10, &D_8005FC10, &D_8005FC10, &D_8005FC10 };
VnmRect* D_800477D0[6] = { &D_8005FC18, &D_8005FC18, &D_8005FC18, &D_8005FC18, &D_8005FC18, &D_8005FC18 };

VnmRect* D_800477E8[7] = { &D_8005FC20, &D_8005FC20, &D_8005FC20, &D_8005FC20, &D_8005FC20, &D_8005FC20, &D_8005FC20 };

VnmRect* D_80047804[34] = { &D_8005FC28, &D_8005FC30, &D_8005FC38, &D_8005FC40, &D_8005FC48, &D_8005FC50, &D_8005FC58,
    &D_8005FC60, &D_8005FC68, &D_8005FC70, &D_8005FC78, &D_8005FC80, &D_8005FC78, &D_8005FC88, &D_8005FC90, &D_8005FC98,
    &D_8005FCA0, &D_8005FCA8, &D_8005FCB0, &D_8005FCB8, &D_8005FCC0, &D_8005FCC8, &D_8005FCD0, &D_8005FCD8, &D_8005FCE0,
    &D_8005FCE8, &D_8005FCF0, &D_8005FCF8, &D_8005FD00, &D_8005FD08, &D_8005FD10, &D_8005FD18, &D_8005FD20,
    &D_8005FD28 };

VnmRect* D_8004788C[62] = { &D_8005FD30, &D_8005FD38, &D_8005FD40, &D_8005FD48, &D_8005FD50, &D_8005FD58, &D_8005FD60,
    &D_8005FD68, &D_8005FD70, &D_8005FD70, &D_8005FD70, &D_8005FD78, &D_8005FD80, &D_8005FD88, &D_8005FD90, &D_8005FD98,
    &D_8005FDA0, &D_8005FDA8, &D_8005FDB0, &D_8005FDB8, &D_8005FDC0, &D_8005FDC8, &D_8005FDD0, &D_8005FDD8, &D_8005FDE0,
    &D_8005FDE8, &D_8005FDF0, &D_8005FDF8, &D_8005FE00, &D_8005FE08, &D_8005FE10, &D_8005FE18, &D_8005FE20, &D_8005FE28,
    &D_8005FE30, &D_8005FE38, &D_8005FE40, &D_8005FE48, &D_8005FE50, &D_8005FE58, &D_8005FE58, &D_8005FE60, &D_8005FE58,
    &D_8005FE58, &D_8005FE68, &D_8005FE70, &D_8005FE78, &D_8005FE80, &D_8005FE88, &D_8005FE90, &D_8005FE98, &D_8005FEA0,
    &D_8005FEA8, &D_8005FEB0, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

VnmRect* D_80047984[8] = { &D_8005FEB8, &D_8005FEC0, &D_8005FEC8, &D_8005FED0, &D_8005FED8, &D_8005FEE0, &D_8005FEE8,
    &D_8005FEF0 };

VnmRect* D_800479A4[50] = { &D_8005FEF8, &D_8005FF00, &D_8005FF00, &D_8005FF00, &D_8005FF00, &D_8005FF00, &D_8005FF00,
    &D_8005FF00, &D_8005FF08, &D_8005FF10, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18,
    &D_8005FF18, &D_8005FF20, &D_8005FF28, &D_8005FF00, &D_8005FF00, &D_8005FF00, &D_8005FF00, &D_8005FF00, &D_8005FF00,
    &D_8005FF00, &D_8005FF30, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18, &D_8005FF18,
    &D_8005FF18, &D_8005FF38, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40,
    &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF40, &D_8005FF48 };

VnmRect* D_80047A6C[7] = { &D_8005FF50, &D_8005FF58, &D_8005FF58, &D_8005FF58, &D_8005FF58, &D_8005FF58, &D_8005FF60 };

VnmRect* D_80047A88[8] = { &D_8005FF68, &D_8005FF68, &D_8005FF68, &D_8005FF68, &D_8005FF68, &D_8005FF68, &D_8005FF70,
    &D_8005FF78 };

u32 D_80047AA8[37] = { 0, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4, 0, 5, 6, 7, 0, 0, 5, 6, 7, 8, 0, 4, 3, 2, 1, 4, 3, 2, 1,
    4, 3, 2, 1, 0 };

u32 D_80047B3C[37] = { 9, 10, 11, 12, 13, 10, 11, 12, 13, 10, 11, 12, 13, 9, 14, 15, 16, 9, 9, 14, 15, 16, 17, 9, 13,
    12, 11, 10, 13, 12, 11, 10, 13, 12, 11, 10, 9 };
u32 D_80047BD0[6] = { 18, 19, 20, 18, 21, 22 };
u32 D_80047BE8[7] = { 23, 24, 25, 26, 27, 28, 27 };
u32 D_80047C04[8] = { 29, 30, 31, 32, 33, 34, 35, 36 };

u32 D_80047C24[35] = { 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60,
    61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71 };

u32 D_80047CB0[63] = { 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 80, 79, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93,
    94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 110, 109, 112, 113, 114, 115,
    116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130 };
u32 D_80047DAC[17] = { 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147 };
u32 D_80047DF0[10] = { 148, 149, 150, 151, 152, 153, 154, 155, 156, 157 };

u32 D_80047E18[52] = { 158, 159, 160, 161, 160, 162, 163, 162, 164, 165, 166, 167, 168, 167, 169, 170, 169, 171, 172,
    173, 174, 175, 174, 176, 177, 176, 178, 179, 180, 181, 182, 181, 183, 184, 183, 185, 186, 187, 188, 189, 190, 188,
    189, 191, 188, 190, 189, 187, 186, 192, 193, 194 };
u32 D_80047EE8[7] = { 195, 196, 197, 198, 199, 200, 201 };
u32 D_80047F04[8] = { 202, 203, 204, 205, 206, 207, 208, 209 };

u16 D_80047F24[37] = { 22, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 20, 8, 8, 10, 10, 10, 8, 22, 6, 12, 20, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 22 };

u16 D_80047F70[34] = { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6 };
u16 D_80047FB4[9] = { 6, 6, 6, 6, 6, 7, 6, 0, 1 };

u16 D_80047FC8[63] = { 6, 6, 6, 6, 6, 6, 6, 30, 6, 20, 6, 30, 6, 6, 6, 6, 6, 6, 6, 6, 6, 30, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 30, 6, 20, 6, 30, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 2 };

u16 D_80048048[53] = { 10, 20, 8, 8, 8, 8, 8, 8, 6, 10, 20, 8, 8, 8, 8, 8, 8, 6, 10, 20, 8, 8, 8, 8, 8, 8, 6, 10, 20, 8,
    8, 8, 8, 8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0, 8, 0, 5 };

s32 D_800480B4[62] = { 0 };

Anim D_800481AC = { 0x80, 37, D_80047AA8, D_80047F24, D_800476C0, D_800476C0, D_800480B4, &D_800481AC };
Anim D_800481CC = { 0x80, 37, D_80047B3C, D_80047F24, D_800476C0, D_800476C0, D_800480B4, &D_800481CC };
Anim D_800481EC = { 0x80, 6, D_80047BD0, D_80047F70, D_800477B8, D_800477D0, D_800480B4, &D_800481EC };
Anim D_8004820C = { 0x80, 7, D_80047BE8, D_80047FB4, D_800476C0, D_800477E8, D_800480B4, &D_8004820C };
Anim D_8004822C = { 0x80, 8, D_80047C04, D_80047F70, D_800476C0, D_800476C0, D_800480B4, &D_8004822C };
Anim D_8004824C = { 0x80, 34, D_80047C24, D_80047F70, D_800476C0, D_80047804, D_800480B4, &D_8004824C };
Anim D_8004826C = { 0x80, 1, &D_80047C24[34], &D_80047FB4[8], D_800476C0, D_800476C0, D_800480B4, &D_8004826C };
Anim D_8004828C = { 0x80, 62, D_80047CB0, D_80047FC8, D_800476C0, D_8004788C, D_800480B4, &D_8004828C };
Anim D_800482AC = { 0x80, 1, &D_80047CB0[62], D_80047F70, D_800476C0, D_800476C0, D_800480B4, &D_800482AC };
Anim D_800482CC = { 0x80, 11, D_80047DAC, D_80047F70, D_800476C0, D_800476C0, D_800480B4, &D_800482CC };
Anim D_800482EC = { 0x80, 1, &D_80047DAC[11], &D_80047FC8[62], D_800476C0, D_800476C0, D_800480B4, &D_800482EC };
Anim D_8004830C = { 0x80, 1, &D_80047DAC[12], &D_80047FB4[8], D_800476C0, D_800476C0, D_800480B4, &D_8004830C };
Anim D_8004832C = { 0x80, 1, &D_80047DAC[13], &D_80047FB4[8], D_800476C0, D_800476C0, D_800480B4, &D_8004832C };
Anim D_8004834C = { 0x80, 1, &D_80047DAC[14], &D_80047FB4[8], D_800476C0, D_800476C0, D_800480B4, &D_8004834C };
Anim D_8004836C = { 0x80, 1, &D_80047DAC[15], &D_80047FB4[8], D_800476C0, D_800476C0, D_800480B4, &D_8004836C };
Anim D_8004838C = { 0x80, 1, &D_80047DAC[16], &D_80047FB4[8], D_800476C0, D_800476C0, D_800480B4, &D_8004838C };
Anim D_800483AC = { 0x80, 8, D_80047DF0, D_80047F70, D_800476C0, D_80047984, D_800480B4, &D_800483AC };
Anim D_800483CC = { 0x80, 2, &D_80047DF0[8], D_80047F70, D_800476C0, D_800476C0, D_800480B4, &D_800483CC };
Anim D_800483EC = { 0x80, 49, D_80047E18, D_80048048, D_800476C0, D_800479A4, D_800480B4, &D_800483EC };
Anim D_8004840C = { 0x80, 1, &D_80047E18[49], &D_80048048[50], D_800476C0, D_800476C0, D_800480B4, &D_8004840C };
Anim D_8004842C = { 0x80, 1, &D_80047E18[50], &D_80048048[52], D_800476C0, D_800476C0, D_800480B4, &D_8004842C };
Anim D_8004844C = { 0x80, 1, &D_80047E18[51], D_80047F70, D_800476C0, &D_800479A4[49], D_800480B4, &D_8004844C };
Anim D_8004846C = { 0x80, 6, D_80047EE8, D_80047F70, D_800476C0, D_80047A6C, D_800480B4, &D_8004846C };
Anim D_8004848C = { 0x80, 1, &D_80047EE8[6], D_80047F70, D_800476C0, &D_80047A6C[6], D_800480B4, &D_8004848C };
Anim D_800484AC = { 0x80, 6, D_80047F04, D_80047F70, D_800476C0, D_80047A88, D_800480B4, &D_800484AC };
Anim D_800484CC = { 0x80, 2, &D_80047F04[6], D_80047F70, D_800476C0, &D_80047A88[6], D_800480B4, &D_800484CC };

Scenery D_800484EC = {
    { 0x80800080, 0, 0x7f00, 0x7f00, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    &D_800481AC,
    { 210, 211, 0 },
};

s32 D_80048530[15] = { 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7 };
s32 D_8004856C[8] = { 0, -1, -1, -1, 0, 1, 1, 1 };
s32 D_8004858C[8] = { -1, -1, 0, 1, 1, 1, 0, -1 };

s32 D_800485AC[54] = { -43, -43, -38, -33, -33, -27, -23, -23, -23, -23, -23, -23, -18, -14, -8, -4, 2, 8, 12, 18, 20,
    20, 26, 31, 37, 37, 37, 37, 37, 37, 37, 32, 29, 26, 21, 14, 10, 6, 6, 6, 6, 6, 6, 6, 0, -6, -15, -20, -27, -37, -41,
    -41, -41, -41 };

u8 D_80048684[28] = { 1, 3, 4, 5, 7, 11, 14, 15, 16, 19, 20, 21, 22, 23, 24, 26, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37,
    38, 0 };

s32 D_800486A0[13] = { 9, 3, 4, 5, 7, 14, 15, 19, 20, 22, 23, 24, 26 };
s32 D_800486D4[10] = { 9, 3, 4, 5, 7, 16, 14, 15, 22, 23 };
s32 D_800486FC[4] = { 3, 4, 5, 7 };
s32 D_8004870C[8] = { 14, 15, 19, 20, 22, 23, 24, 26 };
s32 D_8004872C[5] = { 16, 14, 15, 22, 23 };
s32 D_80048740[10] = { 20, 50, 90, 140, 200, 270, 350, 440, 540, 10000 };
s32 D_80048768[10] = { 120, 110, 100, 90, 80, 70, 60, 50, 40, 30 };

/* Remove all sprites. */
void func_80021B3C()
{
    u32 i;

    for (i = 0; i < 256; i++)
    {
        D_80060598[i].kind = KIND_NONE;
    }
}

/* Set up the game. */
void func_80021B64()
{
    func_80021B3C();
    D_80060598[0].anim = D_80060624;
    D_80060598[0].frame = 0;
    D_80060598[0].timer = D_80060624->durations[0];
    D_80060598[0].x = 160;
    D_80060598[0].y = 240;
    D_80060598[0].kind = KIND_PLAYER;
    D_80060598[0].state = 0;
    D_80060598[1].anim = &D_8004822C;
    D_80060598[1].frame = 0;
    D_80060598[1].timer = D_8004822C.durations[0];
    D_80060598[1].x = 248;
    D_80060598[1].y = 24;
    D_80060598[1].kind = KIND_FLAG;
    D_8006059C = 2;
}

/* Set up the title screen. */
void func_80021C00()
{
    func_80021B3C();
    D_80060598[0].anim = &D_800484CC;
    D_80060598[0].frame = 0;
    D_80060598[0].timer = D_800484CC.durations[0];
    D_80060598[0].x = 160;
    D_80060598[0].y = 120;
    D_80060598[0].kind = 1;
    D_80060598[1].anim = &D_8004844C;
    D_80060598[1].frame = 0;
    D_80060598[1].timer = D_8004844C.durations[0];
    D_80060598[1].x = 40;
    D_80060598[1].y = 240;
    D_80060598[1].kind = 1;
    D_80060598[2].anim = &D_8004848C;
    D_80060598[2].frame = 0;
    D_80060598[2].timer = D_8004848C.durations[0];
    D_80060598[2].x = 280;
    D_80060598[2].y = 240;
    D_80060598[2].kind = 1;
    D_80060598[3].anim = &D_8004846C;
    D_80060598[3].frame = 0;
    D_80060598[3].timer = D_8004846C.durations[0];
    D_80060598[3].x = 40;
    D_80060598[3].y = 240;
    D_80060598[3].kind = 0;
    D_80060598[4].anim = &D_800484AC;
    D_80060598[4].frame = 0;
    D_80060598[4].timer = D_800484AC.durations[0];
    D_80060598[4].x = 280;
    D_80060598[4].y = 240;
    D_80060598[4].kind = 0;
    D_8006059C = 5;
}

void func_80021D24()
{
}

void func_80021D2C()
{
    func_80021B3C();
    D_80060598[0].anim = D_80060624;
    D_80060598[0].frame = 0;
    D_80060598[0].timer = D_80060624->durations[0];
    D_80060598[0].kind = KIND_PLAYER;
    D_80060598[0].state = 0;
    D_80060598[1].anim = &D_8004822C;
    D_80060598[1].frame = 0;
    D_80060598[1].timer = D_8004822C.durations[0];
    D_80060598[1].x = 248;
    D_80060598[1].y = 24;
    D_80060598[1].kind = KIND_FLAG;
    D_8006059C = 2;
}

/* Set up the sprites of the screen. */
void func_80021DB8()
{
    switch (D_80060628)
    {
        case SCREEN_TITLE:
            func_80021C00();
            break;
        case SCREEN_PLAY:
            func_80021B64();
            break;
        case SCREEN_BONUS:
            func_80021D24();
            break;
        case SCREEN_OVER:
            func_80021D2C();
            break;
    }
}

void func_80021E34()
{
    D_80060608 = D_80060604;
    D_80060604 = D_80048768[D_80060600];
    D_800605FC = D_800605F8 + D_80048740[D_80060600];
    D_8006060C = 58;
    D_80060610 = 60;
    D_80060614 = 0;
    D_80060618 = 0;
}

void func_80021E8C()
{
    D_800605B0 = 120;
    D_800605B4 = 250;
    D_800605BC = 40;
    D_800605C8 = 0;
    D_800605C4 = 1750;
    D_800605B8 = 0;
    D_800605DC = 0;
}

/* Start a game. */
void func_80021EC0()
{
    D_8006061C = 0;
    D_800605B0 = 120;
    D_800605B4 = 250;
    D_800605BC = 40;
    D_800605C8 = 0;
    D_800605C4 = 1750;
    D_800605B8 = 0;
    D_800605DC = 0;
    D_8006060C = 58;
    D_80060600 = 0;
    D_80060604 = 0;
    D_800605F8 = 0;
    D_800605F4 = 0;
}

void func_80021F10()
{
    if (D_800605F8 > D_800605F0)
    {
        D_800605F0 = D_800605F8;
    }
    if (D_80060620)
    {
        func_80021A88(11, 0, 0);
    }
    else
    {
        func_80021A88(21, 0, 0);
    }
    D_800605A0 = 1;
}

/* Set up the state of the screen. */
void func_80021F64()
{
    switch (D_80060628)
    {
        case SCREEN_TITLE:
            func_80021EC0();
            break;
        case SCREEN_PLAY:
            func_80021E8C();
            break;
        case SCREEN_BONUS:
            func_80021E34();
            break;
        case SCREEN_OVER:
            func_80021F10();
            break;
    }
}

s32 func_80021FE0()
{
    D_800605F0 = 0;
    func_8002BE34(TIME);
    if (!func_8001A558(func_8001D390(27), D_8008DB78, sizeof(D_8008DB78)))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D3D4(27), D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    if (!func_8001A870(D_8008DB78, D_80095378))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D418(27), D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    if (!func_80019C54(D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    D_80060598 = (SpitSprite*)&D_80150BF0;
    D_80060628 = SCREEN_TITLE;
    D_800605A8 = 0;
    func_80021DB8();
    func_80021F64();
    func_80019908();
    func_8001993C();
    return 1;
}

void func_80022124()
{
    func_8001A8E8();
}

s32 func_80022144()
{
    if (func_800237D8(D_8005F6D0, &D_8005F6D4))
    {
        if (func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378))
        {
            return 1;
        }
    }
    return 0;
}

/* Add to the score; big spits count twice. */
void func_800221A8(s32 points)
{
    if (D_800605EC == 0)
    {
        D_800605F8 += points;
    }
    else
    {
        D_800605F8 += points * 2;
    }
}

/* Run a frame of the bonus screen. */
s32 func_800221DC(s32 x, s32 y, s32 buttons)
{
    if (x != NONE)
    {
        D_80060598[0].x = x;
    }
    if (D_80060610 != 0)
    {
        D_80060610--;
        if (D_80060610 == 0)
        {
            D_80060614 = 60;
            if (D_80060608 != 0)
            {
                func_80021A88(33, 0, 1);
            }
        }
    }
    else if (D_80060614 != 0)
    {
        D_80060614--;
        if (D_80060614 == 0)
        {
            D_80060618 = 150;
            func_80021A88(38, 0, 0);
        }
        else if (D_80060608 != 0)
        {
            D_80060614++;
            D_80060604++;
            D_80060608--;
            if (D_80060608 == 0)
            {
                func_80021AE4(33);
            }
        }
    }
    else if (D_80060618 != 0)
    {
        if ((buttons & 0xC) || --D_80060618 == 0)
        {
            D_800605F4 = D_800605FC;
            func_80019908();
            func_8001993C();
            D_80060628 = SCREEN_PLAY;
            D_8005F6C8 = 0;
        }
    }
    return 1;
}

/* Run a frame of the game over screen. */
s32 func_80022318(s32 x, s32 y, s32 buttons)
{
    u32 i;

    if (x != NONE)
    {
        D_80060598[0].x = x;
    }
    for (i = 0; i < D_8006059C; i++)
    {
        if (D_80060598[i].kind == KIND_FLAG)
        {
            ANIMATE(i)
        }
    }
    if (D_800605A0)
    {
        if ((D_80060620 && !func_800219C0(11)) || (!D_80060620 && !func_800219C0(21)))
        {
            D_800605A0 = 0;
            D_800605A4 = 600;
        }
    }
    else
    {
        D_800605A4--;
        if (D_800605A4 <= 0)
        {
            return 0;
        }
    }
    return 1;
}

/* Is the cursor of the title screen on a sprite? */
s32 func_80022470(s32 i)
{
    VnmRect* box;
    VnmRect* box2;
    s32 ax0, ax1, ay0, ay1;
    s32 x0, x1, y0, y1;
    s32 r;

    r = 0;
    box = D_80060598[0].anim->hitboxes[0];
    ax0 = D_80060598[0].x + box->x;
    ax1 = ax0 + box->w;
    ay0 = D_80060598[0].y + box->y;
    ay1 = ay0 + box->h;
    box2 = D_80060598[i].anim->hitboxes[D_80060598[i].frame];
    x0 = D_80060598[i].x + box2->x;
    x1 = x0 + box2->w;
    y0 = D_80060598[i].y + box2->y;
    y1 = y0 + box2->h;
    if (x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0)
    {
        r = 1;
    }
    return r;
}

/* Run a frame of the title screen. */
s32 func_80022534(s32 x, s32 y, s32 buttons)
{
    u32 i;

    if (x != NONE || y != NONE)
    {
        D_80060598[0].x = x;
        D_80060598[0].y = y;
    }
    if (D_80060598[1].kind != KIND_NONE && func_80022470(1))
    {
        D_80060598[0].frame = 1;
        D_80060598[1].kind = KIND_NONE;
        D_80060598[3].kind = KIND_CHOICE;
        D_80060598[3].frame = 0;
        D_80060598[3].timer = D_80060598[3].anim->durations[0];
    }
    else if (!func_80022470(3))
    {
        if (D_80060598[4].kind == KIND_NONE)
        {
            D_80060598[0].frame = 0;
        }
        D_80060598[3].kind = KIND_NONE;
        D_80060598[1].kind = 1;
    }
    if (D_80060598[2].kind != KIND_NONE && func_80022470(2))
    {
        D_80060598[0].frame = 1;
        D_80060598[2].kind = KIND_NONE;
        D_80060598[4].kind = KIND_CHOICE;
        D_80060598[4].frame = 0;
        D_80060598[4].timer = D_80060598[4].anim->durations[0];
    }
    else if (!func_80022470(4))
    {
        if (D_80060598[3].kind == KIND_NONE)
        {
            D_80060598[0].frame = 0;
        }
        D_80060598[4].kind = KIND_NONE;
        D_80060598[2].kind = 1;
    }
    for (i = 0; i < D_8006059C; i++)
    {
        if (D_80060598[i].kind == KIND_CHOICE)
        {
            ANIMATE(i)
        }
    }
    if ((buttons & 4) && (D_80060598[3].kind != KIND_NONE || D_80060598[4].kind != KIND_NONE))
    {
        if (D_80060598[4].kind != KIND_NONE)
        {
            D_80060620 = 0;
            D_80060624 = &D_800481AC;
            D_80060634 = D_8004870C;
            D_80060638 = 8;
            D_8006062C = D_800486A0;
            D_80060630 = 13;
            func_80021A88(15, 0, 0);
            while (func_800219C0(15))
            {
            }
        }
        else
        {
            D_80060620 = 1;
            D_80060624 = &D_800481CC;
            D_80060634 = D_8004872C;
            D_80060638 = 5;
            D_8006062C = D_800486D4;
            D_80060630 = 10;
            func_80021A88(23, 0, 0);
            while (func_800219C0(23))
            {
            }
        }
        func_80019908();
        func_8001993C();
        if (D_800605AC)
        {
            D_80060628 = SCREEN_PLAY;
        }
        else
        {
            D_80060628 = SCREEN_BONUS;
        }
        func_80021B64();
        func_80021DB8();
        func_80021F64();
        D_8005F6C8 = 0;
    }
    return 1;
}

/* Run a frame of the game. */
s32 func_80022898(s32 x, s32 y, s32 buttons)
{
    s32 r;
    u32 i;

    r = 1;
    D_8006060C--;
    if (D_8006060C == 0)
    {
        D_8006060C = 58;
        D_80060604--;
    }
    if (D_800605AC || D_80060604 != 0)
    {
        if (D_800605AC || D_800605F8 < D_800605FC)
        {
            if (x != NONE)
            {
                if (x < 0)
                {
                    x = 0;
                }
                if (x > 320)
                {
                    x = 319;
                }
                D_80060598[0].x = x;
                D_80060598[0].y = 240;
            }
            if (!D_8006061C && ((buttons & 4) || ((buttons & 8) && D_800605DC != 0)) && D_80060598[0].state == 0
                && x != NONE && y != NONE)
            {
                D_80060598[0].timer = D_80060624->durations[13];
                D_80060598[0].frame = 14;
                D_80060598[0].state = 1;
                D_80060598[0].power = 0;
                i = func_8002593C();
                D_80060598[i].frame = 0;
                D_80060598[i].anim = &D_800483CC;
                D_80060598[i].timer = 1;
                D_80060598[i].x = 0;
                D_80060598[i].y = 140;
                D_80060598[i].kind = KIND_MARK;
                if (buttons & 4)
                {
                    D_800605EC = 0;
                    func_80021A88(28, 0, 0);
                }
                else
                {
                    D_800605EC = BIG_SPIT;
                    func_80021A88(30, 0, 0);
                }
            }
            r = func_80023858(buttons);
        }
        else
        {
            D_80060628 = SCREEN_BONUS;
            D_80060600++;
            func_80021DB8();
            func_80021F64();
        }
    }
    else
    {
        D_80060628 = SCREEN_OVER;
        func_80021DB8();
        func_80021F64();
    }
    return r;
}

s32 func_80022A8C(s32 x, s32 y, s32 buttons)
{
    s32 r;

    switch (D_80060628)
    {
        case SCREEN_TITLE:
            r = func_80022534(x, y, buttons);
            break;
        case SCREEN_PLAY:
            r = func_80022898(x, y, buttons);
            break;
        case SCREEN_BONUS:
            r = func_800221DC(x, y, buttons);
            break;
        case SCREEN_OVER:
            r = func_80022318(x, y, buttons);
            break;
    }
    return r;
}

/* Draw a number. */
s32 func_80022B0C(DrawSprite* list, u32 value, s32 x, s32 y, u32* count)
{
    u32 n;
    u32 unit;
    u32 digit;
    s32 started;

    unit = 100000;
    value %= unit;
    n = *count;
    started = 0;
    if (value != 0)
    {
        while (unit != 0)
        {
            digit = value / unit;
            if (digit != 0)
            {
                DRAW(list, n, D_800482CC.sprites[digit], x, y, 2000)
                n++;
                x += 10;
                value -= digit * unit;
                started = 1;
            }
            else if (started)
            {
                DRAW(list, n, D_800482CC.sprites[0], x, y, 2000)
                n++;
                x += 10;
            }
            unit /= 10;
        }
    }
    else
    {
        DRAW(list, n, D_800482CC.sprites[0], x, y, 2000)
        n++;
        x += 10;
    }
    *count = n;
    return x;
}

/* Draw a number aligned to the right. */
s32 func_80022C64(DrawSprite* list, u32 value, s32 x, s32 y, s32 n)
{
    if (value != 0)
    {
        while (value != 0)
        {
            DRAW(list, n, D_800482CC.sprites[value % 10], x, y, 2000)
            n++;
            x -= 10;
            value /= 10;
        }
    }
    else
    {
        DRAW(list, n, D_800482CC.sprites[0], x, y, 2000)
        n++;
    }
    return n;
}

/* Add the sprites of the game to a list. */
s32 func_80022D34(DrawSprite* list, u32* count)
{
    u32 n;
    u32 i;
    s32 x;
    u32 left;

    n = 0;
    for (i = 0; i < 256; i++)
    {
        if (D_80060598[i].kind != KIND_NONE)
        {
            DRAW(list, n, D_80060598[i].anim->sprites[D_80060598[i].frame], D_80060598[i].x, D_80060598[i].y,
                D_80060598[i].y + 16)
            switch (D_80060598[i].kind)
            {
                case KIND_FLAG:
                    list[n].depth = 400;
                    break;
                case KIND_BALL:
                    list[n].depth = 390;
                    break;
                case KIND_SPIT:
                    list[n].sprite = D_80060598[i].anim->sprites[D_80060598[i].frame + D_80060598[i].type];
                    if (D_80060598[i].frame < 4)
                    {
                        list[n].depth = 380;
                    }
                    else
                    {
                        list[n].depth = 395;
                    }
                case KIND_MARK:
                    list[n].depth = 1000;
                    break;
            }
            n++;
        }
    }
    if (D_800484EC.backgrounds[0] != 0)
    {
        DRAW(list, n, D_800484EC.backgrounds[0], 0, 0, 0)
        n++;
    }
    if (D_800605AC)
    {
        DRAW(list, n, D_800482AC.sprites[0], 8, 18, 2000)
        n++;
        func_80022B0C(list, D_800605B8, 56, 32, &n);
    }
    else
    {
        DRAW(list, n, D_800482EC.sprites[0], 230, 18, 2000)
        n++;
        func_80022B0C(list, D_80060604, 280, 32, &n);
        DRAW(list, n, D_8004838C.sprites[0], 5, 18, 2000)
        n++;
        x = func_80022B0C(list, D_800605F8, 68, 32, &n);
        DRAW(list, n, D_800482CC.sprites[10], x, 32, 2000)
        n++;
        func_80022B0C(list, D_800605F4, x + 10, 32, &n);
    }
    x = 20;
    if (D_800605DC != 0)
    {
        for (left = D_800605DC; left != 0; left--)
        {
            DRAW(list, n, D_8004840C.sprites[0], x, 236, 2000)
            n++;
            x += 25;
        }
    }
    *count = n;
    return 1;
}

/* Add the sprites of the title screen to a list. */
s32 func_80023194(DrawSprite* list, u32* count)
{
    u32 n;
    u32 i;

    n = 0;
    DRAW(list, n, D_80060598[0].anim->sprites[D_80060598[0].frame], D_80060598[0].x, D_80060598[0].y, 2000)
    n++;
    for (i = 1; i < D_8006059C; i++)
    {
        if (D_80060598[i].kind != KIND_NONE)
        {
            DRAW(list, n, D_80060598[i].anim->sprites[D_80060598[i].frame], D_80060598[i].x, D_80060598[i].y,
                D_80060598[i].y + 16)
            n++;
        }
    }
    if (D_800484EC.backgrounds[1] != 0)
    {
        DRAW(list, n, D_800484EC.backgrounds[1], 0, 0, 0)
        n++;
    }
    *count = n;
    return 1;
}

/* Add the sprites of the game over screen to a list. */
s32 func_800232C8(DrawSprite* list, u32* count)
{
    u32 n;
    u32 i;
    s32 x;

    n = 0;
    for (i = 0; i < D_8006059C; i++)
    {
        if (D_80060598[i].kind != KIND_NONE)
        {
            DRAW(list, n, D_80060598[i].anim->sprites[D_80060598[i].frame], D_80060598[i].x, D_80060598[i].y,
                D_80060598[i].y + 16)
            if (D_80060598[i].kind == KIND_FLAG)
            {
                list[n].depth = 400;
            }
            n++;
        }
    }
    if (D_800484EC.backgrounds[0] != 0)
    {
        DRAW(list, n, D_800484EC.backgrounds[0], 0, 0, 0)
        n++;
    }
    DRAW(list, n, D_800482EC.sprites[0], 230, 18, 2000)
    n++;
    func_80022B0C(list, D_80060604, 280, 32, &n);
    DRAW(list, n, D_8004838C.sprites[0], 5, 18, 2000)
    n++;
    x = func_80022B0C(list, D_800605F8, 68, 32, &n);
    DRAW(list, n, D_800482CC.sprites[10], x, 32, 2000)
    n++;
    func_80022B0C(list, D_800605F4, x + 10, 32, &n);
    DRAW(list, n, D_8004842C.sprites[0], 120, 70, 2000)
    n++;
    DRAW(list, n, D_8004834C.sprites[0], 95, 95, 2000)
    n++;
    func_80022B0C(list, D_800605F0, 210, 109, &n);
    *count = n;
    return 1;
}

/* Add the sprites of the bonus screen to a list. */
s32 func_80023624(DrawSprite* list, u32* count)
{
    u32 n;
    s32 x;

    n = 0;
    func_80022D34(list, &n);
    if (D_80060600 != 0 && (D_80060610 != 0 || D_80060614 != 0))
    {
        DRAW(list, n, D_8004832C.sprites[0], 100, 80, 2000)
        n++;
        func_80022B0C(list, D_80060608, 212, 94, &n);
    }
    if (D_80060618 != 0)
    {
        DRAW(list, n, D_8004836C.sprites[0], 65, 80, 2000)
        n++;
        x = func_80022B0C(list, D_800605FC, 170, 92, &n);
        DRAW(list, n, D_8004830C.sprites[0], x, 80, 2000)
        n++;
    }
    *count = n;
    return 1;
}

s32 func_800237D8(DrawSprite* list, u32* count)
{
    s32 r;

    switch (D_80060628)
    {
        case SCREEN_TITLE:
            r = func_80023194(list, count);
            break;
        case SCREEN_PLAY:
            r = func_80022D34(list, count);
            break;
        case SCREEN_BONUS:
            r = func_80023624(list, count);
            break;
        case SCREEN_OVER:
            r = func_800232C8(list, count);
            break;
    }
    return r;
}

/* Run a frame of the sprites. */
s32 func_80023858(s32 buttons)
{
    s32 r;
    u32 i;
    s32 n;

    r = 1;
    for (i = 0; i < 256; i++)
    {
        switch (D_80060598[i].kind)
        {
            case KIND_PLAYER:
                func_80023CD8(i, buttons);
                break;
            case KIND_FLAG:
                func_80024024(i);
                break;
            case KIND_SPIT:
                func_800240A8(i);
                break;
            case KIND_BIRD:
                func_80024158(i);
                break;
            case KIND_PLANE:
                func_800243FC(i);
                break;
            case KIND_WINDOW:
                func_8002469C(i);
                break;
            case KIND_BALL:
                func_80024968(i);
                break;
            case KIND_MARK:
                func_80024BEC(i);
                break;
            case KIND_TARGET:
                r = func_80024D30(i);
                break;
        }
    }
    if (D_800605B0-- == 0)
    {
        D_800605B0 = (rand() & 0xFF) + 800;
        i = func_8002593C();
        D_80060598[i].anim = &D_800481EC;
        D_80060598[i].x = 379;
        D_80060598[i].y = 22;
        D_80060598[i].dx = -2;
        D_80060598[i].dy = 0;
        D_80060598[i].frame = 0;
        D_80060598[i].kind = KIND_BIRD;
    }
    if (D_800605B4-- == 0)
    {
        D_800605B4 = (rand() & 0x1FF) + 500;
        i = func_8002593C();
        D_80060598[i].anim = &D_8004820C;
        D_80060598[i].x = 360;
        D_80060598[i].y = (rand() & 0x1F) + 82;
        D_80060598[i].dx = -1;
        D_80060598[i].dy = 0;
        D_80060598[i].frame = 0;
        D_80060598[i].kind = KIND_PLANE;
    }
    if (D_800605BC-- == 0)
    {
        D_800605BC = (rand() & 0x1FF) + 300;
        i = func_8002593C();
        D_80060598[i].anim = &D_8004828C;
        D_80060598[i].x = 160;
        D_80060598[i].y = 36;
        D_80060598[i].dx = 0;
        D_80060598[i].dy = 0;
        D_80060598[i].frame = D_800605C8 ? 29 : 0;
        D_80060598[i].kind = KIND_WINDOW;
        D_800605C8 = !D_800605C8;
        if (func_8002BE40(5) == 1 && !func_80021A1C(D_8006062C, D_80060630))
        {
            func_80021A88(9, 0, 0);
        }
    }
    if (D_800605C0-- == 0)
    {
        D_800605C0 = 400;
        i = func_8002593C();
        D_80060598[i].anim = &D_800483AC;
        D_80060598[i].x = 86;
        D_80060598[i].y = 187;
        D_80060598[i].kind = KIND_BALL;
        D_80060598[i].dy = -1;
        D_80060598[i].dx = 0;
        D_80060598[i].frame = 0;
        if ((n = rand() & 3) == 1 || n == 2)
        {
            D_80060598[i].frame = n == 1 ? 1 : 7;
            D_80060598[i].dx = n == 1 ? -1 : 1;
        }
    }
    if (D_800605C4 >= 0)
    {
        if (D_800605C4-- == 0)
        {
            i = func_8002593C();
            D_80060598[i].anim = &D_800483EC;
            D_80060598[i].x = -20;
            D_80060598[i].y = 130;
            D_80060598[i].kind = KIND_TARGET;
            D_80060598[i].dx = 1;
            D_80060598[i].dy = 0;
            D_80060598[i].state = 0;
            D_80060598[i].type = 0;
            D_80060598[i].power = (rand() & 0xFF) + 100;
            D_80060598[i].frame = 11;
            D_800605CC = 11;
            D_800605D0 = 16;
            D_800605D4 = 0;
        }
    }
    return r;
}

void func_80023CD0()
{
}

/* Run a frame of the player. */
void func_80023CD8(s32 player, s32 buttons)
{
    u32 i;
    u32 frame;

    switch (D_80060598[0].state)
    {
        case 1:
            if (D_80060598[0].timer-- == 0)
            {
                if (D_80060598[0].frame != 15)
                {
                    D_80060598[0].frame++;
                    D_80060598[0].timer = D_80060624->durations[D_80060598[0].frame];
                }
            }
            if (((buttons & 4) && D_800605EC == 0) || ((buttons & 8) && D_800605EC == BIG_SPIT))
            {
                if (D_80060598[0].power != 61)
                {
                    D_80060598[0].power++;
                    break;
                }
            }
            D_80060598[0].state = 2;
            D_80060598[0].frame = 16;
            D_80060598[0].timer = D_80060624->durations[16];
            if (D_80060598[0].power >= 30)
            {
                D_80060598[0].state = 3;
                D_80060598[0].frame = 21;
                D_80060598[0].timer = D_80060624->durations[21];
            }
            if (D_80060598[0].power < 30)
            {
                i = func_8002593C();
                D_80060598[i].kind = KIND_SPIT;
                D_80060598[i].anim = &D_8004824C;
                D_80060598[i].frame = 0;
                D_80060598[i].timer = D_8004824C.durations[0];
                D_80060598[i].x = D_80060598[0].x;
                D_80060598[i].y = 172;
                D_80060598[i].power = D_80060598[0].power;
                D_80060598[i].type = D_800605EC;
                if (D_800605EC != 0)
                {
                    D_800605DC--;
                }
            }
            if (D_800605EC != 0)
            {
                func_80021AE4(30);
                func_80021A88(31, 0, 0);
            }
            else
            {
                func_80021AE4(28);
                func_80021A88(29, 0, 0);
            }
            break;
        case 2:
            if (D_80060598[0].timer-- == 0)
            {
                frame = D_80060598[0].frame++;
                if (frame != 17)
                {
                    D_80060598[0].timer = D_80060624->durations[D_80060598[0].frame];
                }
                else
                {
                    D_80060598[0].frame = 0;
                    D_80060598[0].state = 0;
                }
            }
            break;
        case 3:
            if (D_80060598[0].timer-- == 0)
            {
                frame = D_80060598[0].frame++;
                if (frame != 23)
                {
                    D_80060598[0].timer = D_80060624->durations[D_80060598[0].frame];
                    if (D_80060598[0].frame == 22)
                    {
                        i = func_8002593C();
                        D_80060598[i].kind = KIND_SPIT;
                        D_80060598[i].anim = &D_8004824C;
                        D_80060598[i].frame = 0;
                        D_80060598[i].timer = D_8004824C.durations[0];
                        D_80060598[i].x = D_80060598[0].x;
                        D_80060598[i].y = 154;
                        D_80060598[i].power = D_80060598[0].power;
                        D_80060598[i].type = D_800605EC;
                        if (D_800605EC != 0)
                        {
                            D_800605DC--;
                        }
                    }
                }
                else
                {
                    D_80060598[0].frame = 0;
                    D_80060598[0].state = 0;
                }
            }
            break;
    }
}

/* Run a frame of the flag. */
void func_80024024(s32 i)
{
    if (D_80060598[i].timer-- == 0)
    {
        D_80060598[i].timer = D_8004822C.durations[0];
        if (D_80060598[i].frame >= 8)
        {
            D_80060598[i].frame = 1;
        }
        if (D_80060598[i].frame++ >= 7)
        {
            D_80060598[i].frame = 0;
        }
    }
}

/* Run a frame of the spit. */
void func_800240A8(s32 i)
{
    u16 power;

    power = D_80060598[i].power;
    if (power != 0)
    {
        D_80060598[i].power--;
        D_80060598[i].y -= D_80048530[power >> 3];
    }
    if (D_80060598[i].timer-- == 0)
    {
        D_80060598[i].timer = D_8004824C.durations[0];
        D_80060598[i].frame++;
        if (D_80060598[i].frame > 16)
        {
            REMOVE(i)
        }
    }
}

/* Run a frame of the bird. */
void func_80024158(s32 i)
{
    SPIT_HIT_VARS
    u32 frame;

    D_80060598[i].x += D_80060598[i].dx;
    if (D_80060598[i].timer-- == 0)
    {
        frame = D_80060598[i].frame++;
        if (frame == 3 || D_80060598[i].frame == 6)
        {
            D_80060598[i].frame = 0;
        }
        D_80060598[i].timer = D_800481EC.durations[D_80060598[i].frame];
    }
    if (D_80060598[i].x < -59)
    {
        REMOVE(i)
    }
    else if (!D_8006061C)
    {
        n = func_800258CC(0);
        if (n != NONE && D_80060598[i].frame < 4)
        {
            FOR_EACH_HIT(i, D_800481EC, 8, 10)
            func_800221A8(7);
            D_80060598[n].frame = 13;
            D_80060598[n].timer = D_8004824C.durations[12];
            D_80060598[i].frame = 4;
            D_80060598[i].timer = D_800481EC.durations[4];
            func_80021A88(34, 0, 0);
            func_800259FC();
            END_FOR_EACH_HIT
        }
    }
}

/* Run a frame of the plane. */
void func_800243FC(s32 i)
{
    SPIT_HIT_VARS
    u32 frame;

    D_80060598[i].x += D_80060598[i].dx;
    if (D_80060598[i].timer-- == 0)
    {
        frame = D_80060598[i].frame++;
        if (frame == 3 || D_80060598[i].frame == 7)
        {
            D_80060598[i].frame = 0;
        }
        D_80060598[i].timer = D_8004820C.durations[D_80060598[i].frame];
    }
    if (D_80060598[i].x == -40)
    {
        REMOVE(i)
    }
    else if (!D_8006061C)
    {
        n = func_800258CC(0);
        if (n != NONE && D_80060598[i].frame < 4)
        {
            FOR_EACH_HIT(i, D_8004820C, 7, 11)
            func_800221A8(2);
            D_80060598[n].frame = 13;
            D_80060598[n].timer = D_8004824C.durations[12];
            D_80060598[i].frame = 4;
            D_80060598[i].timer = D_8004820C.durations[4];
            func_80021A88(35, 0, 0);
            func_800259FC();
            END_FOR_EACH_HIT
        }
    }
}

/* Run a frame of the window. */
void func_8002469C(s32 i)
{
    SPIT_HIT_VARS
    s32 frame;

    if (D_80060598[i].timer-- == 0)
    {
        D_80060598[i].frame++;
        if (D_80060598[i].frame == 29 || D_80060598[i].frame == 54 || D_80060598[i].frame == 58
            || D_80060598[i].frame == 62)
        {
            REMOVE(i)
        }
        D_80060598[i].timer = D_8004828C.durations[D_80060598[i].frame];
    }
    if (!D_8006061C)
    {
        n = func_800258CC(0);
        if (n != NONE && D_80060598[i].frame < 54)
        {
            FOR_EACH_HIT(i, D_8004828C, 7, 9)
            func_800221A8(10);
            D_80060598[n].frame = 13;
            D_80060598[n].timer = D_8004824C.durations[12];
            D_80060598[i].x += D_800485AC[D_80060598[i].frame];
            frame = 54;
            if (D_80060598[i].frame >= 29)
            {
                frame = 58;
            }
            D_80060598[i].frame = frame;
            D_80060598[i].timer = D_8004828C.durations[frame];
            func_80021A88(36, 0, 0);
            func_800259FC();
            END_FOR_EACH_HIT
        }
    }
}

/* Run a frame of the ball. */
void func_80024968(s32 i)
{
    SPIT_HIT_VARS
    u32 frame;

    D_80060598[i].x += D_80060598[i].dx;
    D_80060598[i].y += D_80060598[i].dy;
    if (D_80060598[i].x == -16 || D_80060598[i].x == 336 || D_80060598[i].y == -16)
    {
        REMOVE(i)
    }
    if (!D_8006061C)
    {
        n = func_800258CC(0);
        if (n != NONE && D_80060598[i].frame < 54)
        {
            FOR_EACH_HIT(i, D_800483AC, 4, 7)
            func_800221A8(5);
            D_80060598[n].frame = 13;
            D_80060598[n].timer = D_8004824C.durations[12];
            D_80060598[i].frame = (D_80060598[i].frame + 1) & 7;
            D_80060598[i].dx = D_8004856C[D_80060598[i].frame];
            D_80060598[i].dy = D_8004858C[D_80060598[i].frame];
            func_80021A88(37, 0, 0);
            func_800259FC();
            END_FOR_EACH_HIT
        }
    }
}

/* Run a frame of the mark. */
void func_80024BEC(s32 i)
{
    s32 distance;
    u16 j;

    if (D_80060598[i].timer-- == 0)
    {
        D_80060598[i].frame = (D_80060598[i].frame + 1) & 1;
        D_80060598[i].timer = D_800483CC.durations[0];
    }
    if (D_80060598[0].state != 0)
    {
        distance = 0;
        if (D_80060598[0].power >> 3 != 0)
        {
            for (j = 1; j != D_80060598[0].power >> 3; j++)
            {
                distance += D_80048530[j] * 8;
            }
        }
        distance += D_80048530[D_80060598[0].power >> 3] * ((D_80060598[0].power & 7) + 1);
        if (D_80060598[0].power >= 30)
        {
            distance += 18;
        }
        D_80060598[i].y = 140 - distance;
    }
    else
    {
        D_80060598[i].kind = KIND_NONE;
        D_80060598[i].anim = &D_8004826C;
    }
}

/* Run a frame of the target. */
s32 func_80024D30(s32 i)
{
    SPIT_HIT_VARS
    s32 r;
    s32 frame;

    r = 1;
    switch (D_80060598[i].state)
    {
        case 0:
            if (D_80060598[i].power-- == 0)
            {
                D_80060598[i].power = (rand() & 0x3F) + 20;
                D_80060598[i].state++;
                if (rand() & 1)
                {
                    D_80060598[i].frame = D_800605CC == 11 ? 17 : 26;
                    D_800605CC = 19;
                }
                else
                {
                    D_80060598[i].frame = D_800605CC == 11 ? 8 : 35;
                    D_800605CC = 1;
                }
                D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
            }
            else
            {
                if (D_80060598[i].timer-- == 0)
                {
                    D_80060598[i].frame++;
                    if (D_80060598[i].frame == D_800605D0)
                    {
                        D_80060598[i].frame = D_800605CC;
                    }
                    D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
                }
                if (D_800605D4++ & 1)
                {
                    D_80060598[i].x += D_80060598[i].dx;
                    D_80060598[i].y += D_80060598[i].dy;
                    if (D_80060598[i].dx > 0 && D_80060598[i].x == 340)
                    {
                        D_80060598[i].dx = -1;
                        D_800605D0 = 34;
                        D_800605CC = 29;
                        D_80060598[i].frame = 29;
                        D_80060598[i].state = 2;
                        D_80060598[i].timer = (rand() & 0xFF) + 60;
                    }
                    if (D_80060598[i].dx < 0 && D_80060598[i].x == -20)
                    {
                        D_80060598[i].dx = 1;
                        D_800605D0 = 16;
                        D_800605CC = 11;
                        D_80060598[i].frame = 11;
                        D_80060598[i].state = 2;
                        D_80060598[i].timer = (rand() & 0xFF) + 60;
                    }
                }
            }
            break;
        case 1:
            if (D_80060598[i].power-- == 0)
            {
                D_80060598[i].power = (rand() & 0xFF) + 100;
                D_80060598[i].state++;
                if (rand() & 1)
                {
                    D_800605CC = 11;
                    D_800605D0 = 16;
                    frame = 17;
                    if (D_80060598[i].frame == 1)
                    {
                        frame = 8;
                    }
                    D_80060598[i].frame = frame;
                    D_80060598[i].timer = D_800483EC.durations[frame];
                    D_80060598[i].dx = 1;
                }
                else
                {
                    D_800605CC = 29;
                    D_800605D0 = 34;
                    frame = 26;
                    if (D_80060598[i].frame == 1)
                    {
                        frame = 35;
                    }
                    D_80060598[i].frame = frame;
                    D_80060598[i].timer = D_800483EC.durations[frame];
                    D_80060598[i].dx = -1;
                }
            }
            else if (D_80060598[i].timer-- == 0)
            {
                D_80060598[i].frame = D_800605CC;
            }
            break;
        case 2:
            if (D_80060598[i].timer-- == 0)
            {
                D_80060598[i].state = 0;
                D_80060598[i].frame = D_800605CC;
                D_80060598[i].timer = D_800483EC.durations[D_800605CC];
            }
            break;
        case 3:
            if (D_80060598[i].timer-- == 0)
            {
                D_80060598[i].state = D_800605D8;
                D_80060598[i].frame = D_800605CC;
                D_80060598[i].timer = D_800483EC.durations[D_800605CC];
            }
            break;
        case 4:
            if (D_80060598[i].timer-- == 0)
            {
                switch (D_80060598[i].frame)
                {
                    case 36:
                        D_80060598[i].state = 5;
                        D_80060598[i].frame++;
                        break;
                    case 35:
                        D_80060598[i].frame++;
                        break;
                    case 26:
                        D_80060598[i].frame = 28;
                        break;
                    case 28:
                        D_80060598[i].frame = 35;
                        break;
                    case 8:
                        D_80060598[i].frame = 36;
                        break;
                }
                D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
            }
            break;
        case 5:
            if (D_80060598[i].timer-- == 0)
            {
                D_80060598[i].frame++;
                if (D_80060598[i].frame == 48)
                {
                    D_80060598[i].frame = 36;
                }
                D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
            }
            if (!func_800219C0(1))
            {
                D_800605A8 = 1;
                if (D_800605AC)
                {
                    D_8006061C = 1;
                    if (D_80060598[i].x > 140 && D_80060598[i].x < 165)
                    {
                        D_80060598[i].state = 7;
                        D_80060598[i].frame = 2;
                        D_800605CC = 2;
                        D_800605D0 = 7;
                        D_80060598[i].timer = D_800483EC.durations[2];
                        D_80060598[i].dx = 0;
                        D_80060598[i].dy = 1;
                    }
                    else
                    {
                        D_80060598[i].state = 6;
                        if (D_80060598[i].x < 160)
                        {
                            D_80060598[i].frame = 11;
                            D_800605CC = 11;
                            D_800605D0 = 16;
                            D_80060598[i].timer = D_800483EC.durations[11];
                            D_80060598[i].dx = 1;
                        }
                        else
                        {
                            D_80060598[i].frame = 29;
                            D_800605CC = 29;
                            D_800605D0 = 34;
                            D_80060598[i].timer = D_800483EC.durations[29];
                            D_80060598[i].dx = -1;
                        }
                    }
                }
                else
                {
                    D_80060598[i].state = D_800605D8;
                    D_80060598[i].frame = D_800605CC;
                    D_80060598[i].timer = D_800483EC.durations[D_800605CC];
                }
            }
            break;
        case 6:
            D_80060598[i].x += D_80060598[i].dx;
            D_80060598[i].y += D_80060598[i].dy;
            if (D_80060598[i].timer-- == 0)
            {
                D_80060598[i].frame++;
                if (D_80060598[i].frame == D_800605D0)
                {
                    D_80060598[i].frame = D_800605CC;
                }
                D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
            }
            if (D_80060598[i].x > 145 && D_80060598[i].x < 160)
            {
                D_80060598[i].state = 7;
                D_80060598[i].frame = 2;
                D_800605CC = 2;
                D_800605D0 = 7;
                D_80060598[i].timer = D_800483EC.durations[2];
                D_80060598[i].dx = 0;
                D_80060598[i].dy = 1;
            }
            break;
        case 7:
            D_80060598[i].x += D_80060598[i].dx;
            D_80060598[i].y += D_80060598[i].dy;
            if (D_80060598[i].timer-- == 0)
            {
                D_80060598[i].frame++;
                if (D_80060598[i].frame == D_800605D0)
                {
                    D_80060598[i].frame = D_800605CC;
                }
                D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
            }
            if (D_80060598[i].y >= 176)
            {
                r = 0;
            }
            break;
    }
    if (!D_8006061C)
    {
        n = func_800258CC(0);
        if (n != NONE)
        {
            FOR_EACH_HIT(i, D_800483EC, 7, 12)
            func_800221A8(1);
            D_80060598[n].frame = 13;
            D_80060598[n].timer = D_8004824C.durations[12];
            if (D_80060598[i].state != 3 && D_80060598[i].state != 4 && D_80060598[i].state != 5)
            {
                D_800605D8 = D_80060598[i].state;
                D_80060598[i].state = 3;
                if (D_800605CC == 1 || D_800605CC == 19)
                {
                    D_80060598[i].frame = D_800605CC - 1;
                }
                else
                {
                    D_80060598[i].frame = D_800605CC - 2;
                }
                D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
                if (D_80060598[n].type != 0)
                {
                    D_80060598[i].state = 4;
                    if (D_80060598[i].frame == 0)
                    {
                        D_80060598[i].frame = 36;
                    }
                    else if (D_80060598[i].frame == 9)
                    {
                        D_80060598[i].frame = 8;
                    }
                    else if (D_80060598[i].frame == 27)
                    {
                        D_80060598[i].frame = 35;
                    }
                    else if (D_80060598[i].frame == 18)
                    {
                        D_80060598[i].frame = 26;
                    }
                    D_80060598[i].timer = D_800483EC.durations[D_80060598[i].frame];
                    func_80021A88(1, 0, 0);
                }
                else
                {
                    if (!func_80021A1C(D_8006062C, D_80060630))
                    {
                        func_80021A88(D_800486FC[func_8002BE40(4)], 0, 0);
                    }
                    func_800259FC();
                }
            }
            END_FOR_EACH_HIT
        }
    }
    return r;
}

/* Find spit, starting at sprite i. */
u32 func_800258CC(u32 i)
{
    while (D_80060598[i].kind != KIND_SPIT && i < D_8006059C)
    {
        i++;
    }
    if (i >= D_8006059C)
    {
        i = NONE;
    }
    return i;
}

/* Find a free sprite. */
u32 func_8002593C()
{
    u32 i;

    for (i = 0; i < 256; i++)
    {
        if (i != D_8006059C)
        {
            if (D_80060598[i].kind == KIND_NONE)
            {
                return i;
            }
        }
        else
        {
            D_8006059C++;
            break;
        }
    }
    return i;
}

/* Count a hit; every 10 give a big spit. */
void func_8002598C()
{
    D_800605B8++;
    if (D_800605B8 == 1000)
    {
        D_800605B8 = 0;
    }
    if (D_800605B8 % 10 == 0)
    {
        D_800605DC++;
        if (D_800605DC > 10)
        {
            D_800605DC = 11;
        }
    }
}

/* Say something after a hit. */
void func_800259FC()
{
    if (!func_80021A1C(D_8006062C, D_80060630))
    {
        func_80021A88(D_80060634[func_8002BE40(D_80060638)], 0, 0);
    }
}

s32 func_80025A58(s32 first)
{
    DVECTOR pos;
    s32 x, y;
    u32 frames;
    s32 quit;
    s32 buttons;
    s32 buttons2;
    s32 now;

    quit = 0;
    if (!func_80021FE0())
    {
        return 0;
    }
    D_8005F6C8 = 0;
    D_800605AC = first;
    func_80021A88(32, 0, 1);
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
            buttons = func_80019908() | func_800199D8();
            buttons2 = func_8001993C();
            buttons = (u32)(buttons & 0x8000) >> 13 | (buttons & 1);
            buttons |= (u32)(buttons2 & 0x8000) >> 12 | (buttons2 & 1) * 2;
            while (!quit && frames != 0 && D_8005F6C8 != 0)
            {
                quit = !func_80022A8C(x, y, buttons);
                buttons &= ~3;
                frames--;
            }
            if (!quit)
            {
                quit = !func_80022144();
                func_8001A4B4();
            }
        }
    } while (!quit);
    func_800193FC();
    func_80022124();
    func_8001A50C();
    return D_800605A8;
}

void func_80025CA0()
{
    func_8001A8E8();
    func_800277B0(255);
}
