#include "minigame_a.h"
#include "psyq.h"
#include "main.h"
#include "screen.h"
#include "pad.h"
#include "pst.h"
#include "sound.h"
#include "files.h"
#include "random.h"
#include "minigame.h"
#include "minigame_b.h"

/*
 * The tennis game: shoot balls at the players.
 */

static TennisSprite* D_8006053C;
static u32 D_80060540; /* sprites */
static s32 D_80060544;
static s32 D_80060548; /* game over */
static u32 D_8006054C; /* lives */
static s32 D_80060550; /* balls in the air */
static s32 D_80060554; /* and how many can be */
static s32 D_80060558; /* times until the next sprites */
static s32 D_8006055C;
static s32 D_80060560;
static s32 D_80060564;
static s32 D_80060568; /* how much sooner they come */
static s32 D_8006056C;
static u32 D_80060570; /* score */
static u32 D_80060574; /* high score */
static s32 D_80060578; /* time between shots */
static s32 D_8006057C; /* until the next one */
static s32 D_80060580; /* shots left of faster shooting */
static s32 D_80060584;
static s32 D_80060588;
static s32 D_8006058C; /* game over sound is playing */
static s32 D_80060590; /* start sound was played */
static s32 D_80060594; /* time until the game over screen closes */
u32 D_80060724; /* screen */

/* Clickable areas */
VnmRect D_8005F800 = { -15, -11, 22, 10 };
VnmRect D_8005F808 = { -15, -12, 23, 10 };
VnmRect D_8005F810 = { -14, -11, 22, 8 };
VnmRect D_8005F818 = { -13, -11, 20, 10 };
VnmRect D_8005F820 = { -16, -3, 7, 6 };
VnmRect D_8005F828 = { -13, -8, 11, 10 };
VnmRect D_8005F830 = { -14, -12, 15, 12 };
VnmRect D_8005F838 = { -15, -10, 17, 10 };
VnmRect D_8005F840 = { -17, -10, 22, 9 };
VnmRect D_8005F848 = { -13, -12, 20, 12 };
VnmRect D_8005F850 = { -11, -14, 20, 14 };
VnmRect D_8005F858 = { -1, -14, 10, 15 };
VnmRect D_8005F860 = { 3, -9, 6, 10 };
VnmRect D_8005F868 = { 2, -5, 7, 6 };
VnmRect D_8005F870 = { -8, -12, 14, 11 };
VnmRect D_8005F878 = { -59, -43, 114, 114 };
VnmRect D_8005F880 = { -24, -13, 44, 46 };
VnmRect D_8005F888 = { -12, -5, 24, 25 };
VnmRect D_8005F890 = { -8, -3, 15, 15 };
VnmRect D_8005F898 = { -5, -3, 8, 8 };
VnmRect D_8005F8A0 = { -3, -2, 5, 5 };
VnmRect D_8005F8A8 = { -1, -1, 3, 3 };
VnmRect D_8005F8B0 = { 0, 0, 2, 2 };
VnmRect D_8005F8B8 = { -56, 25, 102, 50 };
VnmRect D_8005F8C0 = { 0, -50, 16, 47 };
VnmRect D_8005F8C8 = { 1, -49, 16, 47 };
VnmRect D_8005F8D0 = { -1, -49, 17, 46 };
VnmRect D_8005F8D8 = { 0, -47, 16, 45 };
VnmRect D_8005F8E0 = { 2, -46, 15, 46 };
VnmRect D_8005F8E8 = { 0, -48, 17, 45 };
VnmRect D_8005F8F0 = { 2, -50, 14, 49 };
VnmRect D_8005F8F8 = { -2, -46, 17, 46 };
VnmRect D_8005F900 = { 0, -57, 15, 57 };
VnmRect D_8005F908 = { -2, -56, 14, 56 };
VnmRect D_8005F910 = { -4, -56, 13, 56 };
VnmRect D_8005F918 = { -4, -56, 15, 56 };
VnmRect D_8005F920 = { 5, -51, 14, 49 };
VnmRect D_8005F928 = { 4, -52, 15, 52 };
VnmRect D_8005F930 = { -1, -57, 13, 57 };
VnmRect D_8005F938 = { 0, -55, 14, 55 };
VnmRect D_8005F940 = { -5, -50, 17, 49 };
VnmRect D_8005F948 = { -9, -50, 17, 49 };
VnmRect D_8005F950 = { -9, -48, 16, 47 };
VnmRect D_8005F958 = { -6, -49, 14, 48 };
VnmRect D_8005F960 = { -8, -50, 17, 50 };
VnmRect D_8005F968 = { -10, -48, 19, 48 };
VnmRect D_8005F970 = { -2, -50, 14, 50 };
VnmRect D_8005F978 = { 2, -47, 13, 48 };
VnmRect D_8005F980 = { 4, -55, 12, 56 };
VnmRect D_8005F988 = { 4, -58, 13, 59 };
VnmRect D_8005F990 = { 5, -58, 12, 59 };
VnmRect D_8005F998 = { 5, -57, 15, 58 };
VnmRect D_8005F9A0 = { 1, -57, 14, 57 };
VnmRect D_8005F9A8 = { -7, -51, 15, 51 };
VnmRect D_8005F9B0 = { -5, -53, 16, 53 };
VnmRect D_8005F9B8 = { 1, -55, 14, 55 };
VnmRect D_8005F9C0 = { -5, -8, 12, 6 };
VnmRect D_8005F9C8 = { -12, -17, 24, 15 };
VnmRect D_8005F9D0 = { -12, -28, 24, 28 };
VnmRect D_8005F9D8 = { -10, -36, 20, 35 };
VnmRect D_8005F9E0 = { -9, -36, 18, 37 };
VnmRect D_8005F9E8 = { -11, -37, 17, 38 };
VnmRect D_8005F9F0 = { -6, -36, 16, 34 };
VnmRect D_8005F9F8 = { -5, -35, 20, 39 };
VnmRect D_8005FA00 = { -15, -27, 23, 38 };
VnmRect D_8005FA08 = { -19, -17, 15, 17 };
VnmRect D_8005FA10 = { -21, -61, 16, 52 };
VnmRect D_8005FA18 = { -42, -76, 7, 14 };
VnmRect D_8005FA20 = { -43, -75, 13, 24 };
VnmRect D_8005FA28 = { -42, -75, 4, 42 };
VnmRect D_8005FA30 = { -42, -76, 11, 57 };
VnmRect D_8005FA38 = { -40, -74, 13, 55 };
VnmRect D_8005FA40 = { -36, -74, 11, 55 };
VnmRect D_8005FA48 = { -31, -72, 12, 56 };
VnmRect D_8005FA50 = { -27, -71, 14, 57 };
VnmRect D_8005FA58 = { -20, -69, 15, 55 };
VnmRect D_8005FA60 = { -12, -65, 15, 51 };
VnmRect D_8005FA68 = { -7, -57, 18, 44 };
VnmRect D_8005FA70 = { -3, -43, 18, 29 };
VnmRect D_8005FA78 = { 4, -27, 20, 14 };
VnmRect D_8005FA80 = { 0, -28, 13, 14 };
VnmRect D_8005FA88 = { 0, -38, 14, 24 };
VnmRect D_8005FA90 = { -1, -49, 19, 36 };
VnmRect D_8005FA98 = { 0, -61, 17, 47 };
VnmRect D_8005FAA0 = { -2, -63, 19, 49 };
VnmRect D_8005FAA8 = { -5, -64, 19, 50 };
VnmRect D_8005FAB0 = { -3, -62, 18, 48 };
VnmRect D_8005FAB8 = { 0, -61, 19, 47 };
VnmRect D_8005FAC0 = { 0, -61, 16, 47 };
VnmRect D_8005FAC8 = { -4, -48, 17, 34 };
VnmRect D_8005FAD0 = { -9, -37, 15, 23 };
VnmRect D_8005FAD8 = { -13, -26, 14, 12 };
VnmRect D_8005FAE0 = { 0, -50, 15, 36 };
VnmRect D_8005FAE8 = { 0, -39, 13, 25 };
VnmRect D_8005FAF0 = { 0, -28, 12, 14 };
VnmRect D_8005FAF8 = { 6, -61, 14, 52 };
VnmRect D_8005FB00 = { 35, -77, 7, 16 };
VnmRect D_8005FB08 = { 29, -76, 13, 24 };
VnmRect D_8005FB10 = { 38, -76, 4, 43 };
VnmRect D_8005FB18 = { 32, -75, 10, 55 };
VnmRect D_8005FB20 = { 24, -74, 16, 54 };
VnmRect D_8005FB28 = { 22, -74, 14, 53 };
VnmRect D_8005FB30 = { 18, -72, 12, 55 };
VnmRect D_8005FB38 = { 12, -71, 15, 57 };
VnmRect D_8005FB40 = { 2, -69, 17, 55 };
VnmRect D_8005FB48 = { -5, -65, 18, 51 };
VnmRect D_8005FB50 = { -13, -57, 18, 43 };
VnmRect D_8005FB58 = { -20, -43, 23, 29 };
VnmRect D_8005FB60 = { -26, -30, 25, 16 };
VnmRect D_8005FB68 = { -13, -28, 13, 14 };
VnmRect D_8005FB70 = { -16, -38, 24, 24 };
VnmRect D_8005FB78 = { -16, -49, 20, 35 };
VnmRect D_8005FB80 = { -15, -61, 17, 47 };
VnmRect D_8005FB88 = { -15, -63, 17, 49 };
VnmRect D_8005FB90 = { -13, -64, 17, 51 };
VnmRect D_8005FB98 = { -14, -62, 15, 48 };
VnmRect D_8005FBA0 = { -19, -61, 19, 47 };
VnmRect D_8005FBA8 = { -16, -61, 16, 48 };
VnmRect D_8005FBB0 = { -18, -48, 22, 34 };
VnmRect D_8005FBB8 = { -6, -37, 14, 23 };
VnmRect D_8005FBC0 = { 0, -27, 12, 14 };
VnmRect D_8005FBC8 = { -16, -50, 19, 36 };
VnmRect D_8005FBD0 = { -14, -39, 15, 25 };
VnmRect D_8005FBD8 = { -12, -28, 12, 15 };
VnmRect D_8005FBE0 = { -9, -9, 17, 15 };
VnmRect D_8005FBE8 = { -11, -10, 19, 16 };
VnmRect D_8005FBF0 = { -22, -91, 45, 93 };
VnmRect D_8005FBF8 = { -21, -92, 43, 95 };
VnmRect D_8005FC00 = { -21, -85, 38, 86 };
s32 D_8005FC08[2] = { 19, 20 };

VnmRect* D_80046940[34] = { NULL };
VnmRect* D_800469C8[4] = { &D_8005F800, &D_8005F808, &D_8005F810, &D_8005F818 };
VnmRect* D_800469D8[6] = { &D_8005F820, &D_8005F828, &D_8005F830, &D_8005F838, &D_8005F840, &D_8005F848 };
VnmRect* D_800469F0[6] = { &D_8005F850, &D_8005F858, &D_8005F860, &D_8005F868, &D_8005F870, &D_8005F870 };

VnmRect* D_80046A08[9] = { &D_8005F878, &D_8005F880, &D_8005F888, &D_8005F890, &D_8005F898, &D_8005F8A0, &D_8005F8A8,
    &D_8005F8B0, &D_8005F8B8 };

VnmRect* D_80046A2C[34] = { &D_8005F8C0, &D_8005F8C8, &D_8005F8D0, &D_8005F8D8, &D_8005F8E0, &D_8005F8E8, &D_8005F8F0,
    &D_8005F8F8, &D_8005F900, &D_8005F908, &D_8005F910, &D_8005F918, &D_8005F920, &D_8005F928, &D_8005F930, &D_8005F938,
    &D_8005F940, &D_8005F948, &D_8005F950, &D_8005F958, &D_8005F960, &D_8005F968, &D_8005F970, &D_8005F978, &D_8005F930,
    &D_8005F980, &D_8005F988, &D_8005F990, &D_8005F998, &D_8005F9A0, &D_8005F9A8, &D_8005F9B0, &D_8005F900,
    &D_8005F9B8 };

VnmRect* D_80046AB4[14] = { &D_8005F9C0, &D_8005F9C8, &D_8005F9D0, &D_8005F9D8, &D_8005F9E0, &D_8005F9E8, &D_8005F9F0,
    &D_8005F9F8, &D_8005F9D8, &D_8005F9D0, &D_8005F9C8, &D_8005F9C0, &D_8005FA00, &D_8005FA08 };

VnmRect* D_80046AEC[31] = { &D_8005FA10, &D_8005FA18, &D_8005FA20, &D_8005FA18, &D_8005FA28, &D_8005FA30, &D_8005FA38,
    &D_8005FA40, &D_8005FA48, &D_8005FA50, &D_8005FA58, &D_8005FA60, &D_8005FA68, &D_8005FA70, &D_8005FA78, &D_8005FA80,
    &D_8005FA88, &D_8005FA90, &D_8005FA98, &D_8005FAA0, &D_8005FAA8, &D_8005FAB0, &D_8005FAB8, &D_8005FAC0, &D_8005FAC8,
    &D_8005FAD0, &D_8005FAD8, &D_8005FAC0, &D_8005FAE0, &D_8005FAE8, &D_8005FAF0 };

VnmRect* D_80046B68[33] = { &D_8005FAF8, &D_8005FB00, &D_8005FB08, &D_8005FB00, &D_8005FB10, &D_8005FB18, &D_8005FB20,
    &D_8005FB28, &D_8005FB30, &D_8005FB38, &D_8005FB40, &D_8005FB48, &D_8005FB50, &D_8005FB58, &D_8005FB60, &D_8005FB68,
    &D_8005FB70, &D_8005FB78, &D_8005FB80, &D_8005FB88, &D_8005FB90, &D_8005FB98, &D_8005FBA0, &D_8005FBA8, &D_8005FBB0,
    &D_8005FBB8, &D_8005FBC0, &D_8005FBA8, &D_8005FBC8, &D_8005FBD0, &D_8005FBD8, &D_8005FBE0, &D_8005FBE8 };
VnmRect* D_80046BEC[6] = { &D_8005FBF0, &D_8005FBF8, &D_8005FBF8, &D_8005FBF8, &D_8005FBF8, &D_8005FBF8 };
VnmRect* D_80046C04[6] = { &D_8005FC00, &D_8005FC00, &D_8005FC00, &D_8005FC00, &D_8005FC00, &D_8005FC00 };

u32 D_80046C1C[4] = { 0, 1, 2, 3 };
u32 D_80046C2C[6] = { 4, 5, 6, 7, 8, 3 };
u32 D_80046C44[4] = { 9, 10, 11, 12 };
u32 D_80046C54[8] = { 13, 14, 15, 16, 17, 18, 19, 20 };
u32 D_80046C74[13] = { 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33 };

u32 D_80046CA8[34] = { 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57,
    48, 58, 59, 60, 61, 62, 63, 64, 42, 65 };
u32 D_80046D30[14] = { 66, 67, 68, 69, 70, 71, 72, 73, 69, 68, 67, 66, 74, 75 };

u32 D_80046D68[31] = { 76, 77, 78, 77, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98,
    99, 100, 101, 98, 102, 103, 90 };

u32 D_80046DE4[31] = { 104, 105, 106, 105, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121,
    122, 123, 124, 125, 126, 127, 128, 129, 126, 130, 131, 118 };

u32 D_80046E60[31] = { 132, 133, 134, 133, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149,
    150, 151, 152, 153, 154, 155, 156, 157, 154, 158, 159, 146 };

u32 D_80046EDC[31] = { 160, 161, 162, 161, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177,
    178, 179, 180, 181, 182, 183, 184, 185, 182, 186, 187, 174 };

u32 D_80046F58[31] = { 188, 189, 190, 189, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205,
    206, 207, 208, 209, 210, 211, 212, 213, 210, 214, 215, 202 };

u32 D_80046FD4[32] = { 216, 217, 218, 217, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233,
    234, 235, 236, 237, 238, 239, 240, 241, 238, 242, 243, 230, 244 };
u32 D_80047054[15] = { 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259 };
u32 D_80047090[6] = { 260, 261, 262, 263, 264, 265 };
u32 D_800470A8[6] = { 266, 267, 268, 269, 270, 271 };

u16 D_800470C0[14] = { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 8 };
u16 D_800470DC[8] = { 8, 8, 6, 6, 6, 0, 61, 22 };

u16 D_800470EC[34] = { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 6, 6, 6, 6, 10, 10, 10, 10 };
u16 D_80047130[14] = { 10, 10, 10, 20, 10, 10, 6, 10, 20, 10, 10, 10, 8, 6 };

u16 D_8004714C[35] = { 16, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 6, 10, 10, 6,
    10, 10, 10, 10, 10, 10, 0, 1, 0, 5 };

s32 D_80047194[34] = { 0 };

Anim D_8004721C = { 0x80, 4, D_80046C1C, D_800470C0, D_80046940, D_800469C8, D_80047194, &D_8004721C };
Anim D_8004723C = { 0x80, 6, D_80046C2C, D_800470C0, D_80046940, D_800469D8, D_80047194, &D_8004723C };
Anim D_8004725C = { 0x80, 4, D_80046C44, &D_800470C0[10], D_80046940, D_800469F0, D_80047194, &D_8004725C };
Anim D_8004727C = { 0x80, 5, D_80046C54, D_800470DC, D_80046940, D_80046940, D_80047194, &D_8004727C };
Anim D_8004729C = { 0x80, 2, &D_80046C54[5], &D_800470DC[6], D_80046940, &D_800469F0[4], D_80047194, &D_8004729C };
Anim D_800472BC = { 0x80, 1, &D_80046C54[7], D_800470C0, D_80046940, D_80046940, D_80047194, &D_800472BC };
Anim D_800472DC = { 0x80, 9, D_80046C74, D_800470C0, D_80046940, D_80046A08, D_80047194, &D_800472DC };
Anim D_800472FC = { 0x80, 1, &D_80046C74[9], D_800470C0, D_80046940, D_80046940, D_80047194, &D_800472FC };
Anim D_8004731C = { 0x80, 1, &D_80046C74[10], D_800470C0, D_80046940, D_80046940, D_80047194, &D_8004731C };
Anim D_8004733C = { 0x80, 1, &D_80046C74[11], D_800470C0, D_80046940, D_80046940, D_80047194, &D_8004733C };
Anim D_8004735C = { 0x80, 1, &D_80046C74[12], D_800470C0, D_80046940, D_80046940, D_80047194, &D_8004735C };
Anim D_8004737C = { 0x80, 34, D_80046CA8, D_800470EC, D_80046940, D_80046A2C, D_80047194, &D_8004737C };
Anim D_8004739C = { 0x80, 14, D_80046D30, D_80047130, D_80046940, D_80046AB4, D_80047194, &D_8004739C };
Anim D_800473BC = { 0x80, 31, D_80046D68, D_8004714C, D_80046940, D_80046AEC, D_80047194, &D_800473BC };
Anim D_800473DC = { 0x80, 31, D_80046DE4, D_8004714C, D_80046940, D_80046B68, D_80047194, &D_800473DC };
Anim D_800473FC = { 0x80, 31, D_80046E60, D_8004714C, D_80046940, D_80046AEC, D_80047194, &D_800473FC };
Anim D_8004741C = { 0x80, 31, D_80046EDC, D_8004714C, D_80046940, D_80046B68, D_80047194, &D_8004741C };
Anim D_8004743C = { 0x80, 31, D_80046F58, D_8004714C, D_80046940, D_80046AEC, D_80047194, &D_8004743C };
Anim D_8004745C = { 0x80, 31, D_80046FD4, D_8004714C, D_80046940, D_80046B68, D_80047194, &D_8004745C };
Anim D_8004747C = { 0x80, 1, &D_80046FD4[31], D_800470C0, D_80046940, D_80046940, D_80047194, &D_8004747C };
Anim D_8004749C = { 0x80, 10, D_80047054, D_800470C0, D_80046940, D_80046940, D_80047194, &D_8004749C };
Anim D_800474BC = { 0x80, 1, &D_80047054[10], &D_8004714C[32], D_80046940, D_80046940, D_80047194, &D_800474BC };
Anim D_800474DC = { 0x80, 1, &D_80047054[11], &D_8004714C[34], D_80046940, D_80046940, D_80047194, &D_800474DC };
Anim D_800474FC = { 0x80, 1, &D_80047054[12], &D_8004714C[32], D_80046940, D_80046940, D_80047194, &D_800474FC };
Anim D_8004751C = { 0x80, 2, &D_80047054[13], D_800470C0, D_80046940, &D_80046B68[31], D_80047194, &D_8004751C };
Anim D_8004753C = { 0x80, 6, D_80047090, D_800470C0, D_80046940, D_80046BEC, D_80047194, &D_8004753C };
Anim D_8004755C = { 0x80, 6, D_800470A8, D_800470C0, D_80046940, D_80046C04, D_80047194, &D_8004755C };

Scenery D_8004757C = {
    { 0x80800080, 0, 0x7f00, 0x7f00, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    &D_8004721C,
    { 272, 273, 0 },
};

s32 D_800475C0[14] = { -44, -44, -44, -44, -39, -39, -34, -26, -26, -14, -6, -6, -6, -6 };
s32 D_800475F8[14] = { -31, -31, -31, -31, -23, -23, -21, -18, -18, -14, -11, -11, -11, -11 };

Anim* D_80047630[3] = { &D_800473BC, &D_800473FC, &D_8004743C };
Anim* D_8004763C[3] = { &D_800473DC, &D_8004741C, &D_8004745C };

u8 D_80047648[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27,
    28, 29, 30, 31, 0 };

s32 D_80047668[6] = { 14, 15, 18, 22, 26, 27 };
s32 D_80047680[5] = { 16, 17, 23, 24, 28 };
s32 D_80047694[11] = { 3, 4, 7, 9, 19, 20, 16, 17, 23, 24, 28 };

/* Set up the game. */
void func_8001D864()
{
    u32 i;

    D_8006053C[0].anim = &D_800472BC;
    D_8006053C[0].frame = 0;
    D_8006053C[0].timer = D_800472BC.durations[0];
    D_8006053C[0].state = 0;
    D_8006053C[0].x = 160;
    D_8006053C[0].y = 100;
    D_8006053C[0].kind = KIND_CURSOR;
    for (i = 1; i < 256; i++)
    {
        D_8006053C[i].kind = KIND_NONE;
    }
    D_80060540 = 1;
}

/* Set up the title screen. */
void func_8001D8D0()
{
    D_8006053C[0].anim = &D_8004751C;
    D_8006053C[0].frame = 0;
    D_8006053C[0].timer = D_8004751C.durations[0];
    D_8006053C[0].x = 160;
    D_8006053C[0].y = 100;
    D_8006053C[0].kind = KIND_CURSOR;
    D_8006053C[1].anim = &D_8004753C;
    D_8006053C[1].frame = 0;
    D_8006053C[1].timer = D_8004753C.durations[0];
    D_8006053C[1].x = 40;
    D_8006053C[1].y = 240;
    D_8006053C[1].kind = KIND_BUTTON;
    D_8006053C[2].anim = &D_8004755C;
    D_8006053C[2].frame = 0;
    D_8006053C[2].timer = D_8004755C.durations[0];
    D_8006053C[2].x = 280;
    D_8006053C[2].y = 240;
    D_8006053C[2].kind = KIND_BUTTON;
    D_80060540 = 3;
}

void func_8001D984()
{
    D_80060540 = 0;
}

/* Set up the sprites of the screen. */
void func_8001D990()
{
    switch (D_80060724)
    {
        case SCREEN_TITLE:
            func_8001D8D0();
            break;
        case SCREEN_PLAY:
            func_8001D864();
            break;
        case SCREEN_OVER_A:
            func_8001D984();
            break;
    }
}

/* Start a game. */
void func_8001D9F4()
{
    D_80060548 = 0;
    D_8006054C = 15;
    D_80060558 = 500;
    D_8006055C = 300;
    D_80060560 = 400;
    D_80060564 = 340;
    D_80060568 = 0;
    D_8006056C = 0;
    D_8006057C = 1;
    D_80060578 = 10;
    D_80060550 = 0;
    D_80060554 = 5;
    D_80060580 = 0;
    D_80060570 = 0;
    D_80060584 = 0;
    D_80060588 = 0;
    D_80060590 = 0;
    D_8006058C = 0;
    func_8001D844(12);
}

void func_8001DA7C()
{
}

void func_8001DA84()
{
    if (D_80060570 > D_80060574)
    {
        D_80060574 = D_80060570;
    }
}

/* Set up the state of the screen. */
void func_8001DAA8()
{
    switch (D_80060724)
    {
        case SCREEN_TITLE:
            func_8001DA7C();
            break;
        case SCREEN_PLAY:
            func_8001D9F4();
            break;
        case SCREEN_OVER_A:
            func_8001DA84();
            break;
    }
}

s32 func_8001DB0C()
{
    func_8002BE34(VSync(-1) * 17);
    if (!func_8001A558(func_8001D390(28), D_8008DB78, sizeof(D_8008DB78)))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D3D4(28), D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    if (!func_8001A870(D_8008DB78, D_80095378))
    {
        return 0;
    }
    if (!func_8001A558(func_8001D418(28), D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    if (!func_80019C54(D_80095378, sizeof(D_80095378)))
    {
        return 0;
    }
    D_80060574 = 0;
    D_8006053C = (TennisSprite*)&D_80150BF0;
    D_80060724 = SCREEN_TITLE;
    func_8001D990();
    func_8001DAA8();
    return 1;
}

void func_8001DC18()
{
    func_8001A8E8();
}

/* Run a frame of the game. */
s32 func_8001DC38(s32 x, s32 y, s32 buttons)
{
    s32 i;
    s32 r = 1;

    D_8006053C[0].x = x;
    D_8006053C[0].y = y;
    if (!D_80060548)
    {
        if (!D_80060590)
        {
            func_8001D820(12, 0, 0);
            D_80060590 = 1;
        }
        if ((buttons & 1) || (D_80060580 != 0 && (buttons & 0x8000)))
        {
            if (D_8006057C == 0 && D_80060550 < D_80060554)
            {
                i = func_8002168C();
                D_8006053C[i].anim = &D_800472DC;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_800472DC.durations[0];
                D_8006053C[i].x = 160;
                D_8006053C[i].y = 240;
                D_8006053C[i].kind = KIND_TENNIS_BALL;
                D_8006053C[i].targetX = x;
                D_8006053C[i].targetY = y;
                D_8006053C[i].steps = 12;
                D_8006053C[i].stage = 0;
                D_8006053C[i].fx = 160;
                D_8006053C[i].fy = 240;
                D_8006053C[i].dx = (160 - x) * 0.75 / 12.0;
                D_8006053C[i].dy = (240 - y) * 0.75 / 12.0;
                D_8006057C = D_80060578;
                D_80060550++;
                func_8001D820(31, 0, 0);
                if (D_80060580 > 0)
                {
                    D_80060580--;
                    if (D_80060580 == 0)
                    {
                        D_80060578 = 10;
                        D_80060554 = 5;
                    }
                }
            }
        }
        if (D_8006057C > 0)
        {
            D_8006057C--;
        }
        D_8006056C++;
        if (D_8006056C == 30)
        {
            D_8006056C = 0;
            if (D_80060568 < 199)
            {
                D_80060568++;
            }
        }
        func_8001ECD4();
        if (!D_80060588 && D_80060570 > 3 && !func_8001D794(D_80047694, 11))
        {
            if ((u16)func_8002BE40(10) == 1)
            {
                D_80060588 = 1;
                func_8001D820(9, 0, 0);
            }
        }
    }
    else
    {
        D_80060724 = SCREEN_OVER_A;
        func_8001D990();
        func_8001DAA8();
        D_8005F6C8 = 0;
    }
    return r;
}

/* Run a frame of the title screen. */
s32 func_8001DF64(s32 x, s32 y, s32 buttons)
{
    u32 i;

    if (buttons & 1)
    {
        D_80060724 = SCREEN_PLAY;
        func_8001D990();
        func_8001DAA8();
        D_8005F6C8 = 0;
    }
    else
    {
        D_8006053C[0].x = x;
        D_8006053C[0].y = y;
        for (i = 0; i < D_80060540; i++)
        {
            if (D_8006053C[i].kind == KIND_BUTTON)
            {
                D_8006053C[i].timer--;
                if (D_8006053C[i].timer == 0)
                {
                    D_8006053C[i].frame++;
                    if (D_8006053C[i].frame >= D_8006053C[i].anim->count)
                    {
                        D_8006053C[i].frame = 0;
                        D_8006053C[i].timer = D_8006053C[i].anim->durations[0];
                    }
                    else
                    {
                        D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
                    }
                }
            }
        }
    }
    return 1;
}

/* Run a frame of the game over screen. */
s32 func_8001E05C(s32 x, s32 y, s32 buttons)
{
    if (D_8006058C)
    {
        if (!func_8001D800(21))
        {
            if (D_80060544 || --D_80060594 == 0)
            {
                func_8001D844(21);
                return 0;
            }
        }
    }
    else
    {
        func_8001D820(21, 0, 0);
        D_8006058C = 1;
        D_80060594 = 600;
    }
    return 1;
}

s32 func_8001E0E8(s32 x, s32 y, s32 buttons)
{
    s32 r;

    r = 0;
    switch (D_80060724)
    {
        case SCREEN_TITLE:
            r = func_8001DF64(x, y, buttons);
            break;
        case SCREEN_PLAY:
            r = func_8001DC38(x, y, buttons);
            break;
        case SCREEN_OVER_A:
            r = func_8001E05C(x, y, buttons);
            break;
    }
    return r;
}

/* Draw a number. */
s32 func_8001E154(DrawSprite* list, u32 value, s32 x, s32 y, u32* count)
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
                DRAW(list, n, D_8004749C.sprites[digit], x, y, 2000)
                n++;
                x += 10;
                value -= digit * unit;
                started = 1;
            }
            else if (started)
            {
                DRAW(list, n, D_8004749C.sprites[0], x, y, 2000)
                n++;
                x += 10;
            }
            unit /= 10;
        }
    }
    else
    {
        DRAW(list, n, D_8004749C.sprites[0], x, y, 2000)
        n++;
        x += 10;
    }
    *count = n;
    return x;
}

/* Add the sprites of the game to a list. */
s32 func_8001E2AC(DrawSprite* list, u32* count)
{
    u32 n;
    u32 i;
    s32 x;
    u32 left;

    n = 0;
    for (i = 0; i < 256; i++)
    {
        if (D_8006053C[i].kind != KIND_NONE)
        {
            DRAW(list, n, D_8006053C[i].anim->sprites[D_8006053C[i].frame], D_8006053C[i].x, D_8006053C[i].y,
                D_8006053C[i].y + 16)
            switch (D_8006053C[i].kind)
            {
                case KIND_CURSOR:
                    list[n].depth = 3000;
                    break;
                case KIND_TENNIS_BALL:
                    list[n].depth = 550;
                    if (D_8006053C[i].frame == 0)
                    {
                        n++;
                        DRAW(list, n, D_8006053C[i].anim->sprites[8], D_8006053C[i].x, D_8006053C[i].y, 550)
                    }
                    break;
                case KIND_FRONT:
                    if (D_8006053C[i].frame == 31)
                    {
                        list[n].y = 640;
                        list[n].sprite = D_8006053C[i].anim->sprites[26];
                    }
                    BLINK(4)
                    break;
                case KIND_RETURN:
                    list[n].depth = 540;
                    if (D_8006053C[i].frame == 0)
                    {
                        n++;
                        DRAW(list, n, D_8006053C[i].anim->sprites[8], D_8006053C[i].x, D_8006053C[i].y, 550)
                    }
                    break;
                case KIND_WALKER:
                    BLINK(8)
                    break;
            }
            n++;
        }
    }
    if (D_80060580 != 0)
    {
        DRAW(list, n, D_8004747C.sprites[0], 24, 208, 990)
        n++;
        DRAW(list, n, D_8004749C.sprites[D_80060580 / 10 % 10], 19, 198, 2000)
        n++;
        DRAW(list, n, D_8004749C.sprites[D_80060580 % 10], 29, 198, 2000)
        n++;
    }
    if (D_8004757C.backgrounds[0] != 0)
    {
        DRAW(list, n, D_8004757C.backgrounds[0], 0, 0, 0)
        n++;
    }
    DRAW(list, n, D_8004731C.sprites[0], 9, 53, 500)
    n++;
    DRAW(list, n, D_8004733C.sprites[0], 256, 52, 500)
    n++;
    DRAW(list, n, D_8004735C.sprites[0], 60, 162, 500)
    n++;
    DRAW(list, n, D_800474BC.sprites[0], 36, 32, 2000)
    n++;
    func_8001E154(list, D_80060570, 70, 32, &n);
    x = 20;
    if (D_8006054C != 0)
    {
        for (left = D_8006054C; left != 0; left--)
        {
            DRAW(list, n, D_800472FC.sprites[0], x, 236, 990)
            n++;
            x += 20;
        }
    }
    *count = n;
    return 1;
}

/* Add the sprites of the title screen to a list. */
s32 func_8001E8D8(DrawSprite* list, u32* count)
{
    u32 n;
    u32 i;

    n = 0;
    DRAW(list, n, D_8006053C[0].anim->sprites[D_8006053C[0].frame], D_8006053C[0].x, D_8006053C[0].y, 2000)
    n++;
    for (i = 1; i < D_80060540; i++)
    {
        if (D_8006053C[i].kind != KIND_NONE)
        {
            DRAW(list, n, D_8006053C[i].anim->sprites[D_8006053C[i].frame], D_8006053C[i].x, D_8006053C[i].y,
                D_8006053C[i].y + 16)
            n++;
        }
    }
    if (D_8004757C.backgrounds[1] != 0)
    {
        DRAW(list, n, D_8004757C.backgrounds[1], 0, 0, 0)
        n++;
    }
    *count = n;
    return 1;
}

/* Add the sprites of the game over screen to a list. */
s32 func_8001EA0C(DrawSprite* list, u32* count)
{
    u32 n;
    u32 i;

    n = 0;
    for (i = 0; i < D_80060540; i++)
    {
        if (D_8006053C[i].kind != KIND_NONE)
        {
            DRAW(list, n, D_8006053C[i].anim->sprites[D_8006053C[i].frame], D_8006053C[i].x, D_8006053C[i].y,
                D_8006053C[i].y + 16)
            n++;
        }
    }
    if (D_8004757C.backgrounds[0] != 0)
    {
        DRAW(list, n, D_8004757C.backgrounds[0], 0, 0, 0)
        n++;
    }
    DRAW(list, n, D_800474BC.sprites[0], 36, 32, 2000)
    n++;
    func_8001E154(list, D_80060570, 70, 32, &n);
    DRAW(list, n, D_800474DC.sprites[0], 120, 70, 2000)
    n++;
    DRAW(list, n, D_800474FC.sprites[0], 95, 95, 2000)
    n++;
    func_8001E154(list, D_80060574, 210, 109, &n);
    *count = n;
    return 1;
}

s32 func_8001EC68(DrawSprite* list, u32* count)
{
    s32 r;

    r = 0;
    switch (D_80060724)
    {
        case SCREEN_TITLE:
            r = func_8001E8D8(list, count);
            break;
        case SCREEN_PLAY:
            r = func_8001E2AC(list, count);
            break;
        case SCREEN_OVER_A:
            r = func_8001EA0C(list, count);
            break;
    }
    return r;
}

/* Run a frame of the sprites. */
void func_8001ECD4()
{
    u32 i;
    s32 n;
    s32 side;
    s32 sound;

    for (i = 0; i < 256; i++)
    {
        switch (D_8006053C[i].kind)
        {
            case KIND_TENNIS_BALL:
                func_8001F288(i);
                break;
            case KIND_BONUS:
                func_8001F5A0(i);
                break;
            case KIND_WALKER:
                func_8001FB40(i);
                break;
            case KIND_BACK:
                func_8002041C(i);
                break;
            case KIND_FRONT:
                func_800207FC(i);
                break;
            case KIND_RETURN:
                func_800213E4(i);
                break;
        }
    }
    if (D_80060580 == 0 && --D_80060558 == 0)
    {
        n = func_8002168C();
        D_8006053C[n].kind = KIND_BONUS;
        D_8006053C[n].x = 100;
        D_8006053C[n].y = 69;
        D_8006053C[n].anim = &D_8004723C;
        D_8006053C[n].frame = 0;
        D_8006053C[n].timer = D_8004723C.durations[0];
        D_8006053C[n].state = 0;
        D_8006053C[n].wait = (rand() & 0x7F) + 10;
        D_80060558 = (rand() & 0x1FF) + 1000;
    }
    if (--D_8006055C == 0)
    {
        side = rand() & 1;
        n = func_8002168C();
        D_8006053C[n].kind = KIND_WALKER;
        D_8006053C[n].x = side == 1 ? 40 : 274;
        D_8006053C[n].y = 146;
        D_8006053C[n].anim = &D_8004737C;
        D_8006053C[n].frame = side == 1 ? 0 : 16;
        D_8006053C[n].timer = D_8004737C.durations[0];
        D_8006053C[n].state = side == 1 ? 0 : 4;
        D_8006053C[n].wait = (rand() & 0x3F) + 60;
        D_8006055C = (rand() & 0x7F) + 400 - D_80060568;
        if (func_8002BE40(10) == 1)
        {
            sound = D_8005FC08[func_8002BE40(2)];
            if (!func_8001D794(D_80047694, 11))
            {
                func_8001D820(sound, 0, 0);
            }
        }
    }
    if (--D_80060560 == 0)
    {
        n = func_8002168C();
        D_8006053C[n].kind = KIND_BACK;
        D_8006053C[n].x = 50;
        D_8006053C[n].y = 62;
        D_8006053C[n].anim = &D_8004739C;
        D_8006053C[n].frame = 0;
        D_8006053C[n].timer = D_8004739C.durations[0];
        D_8006053C[n].state = 0;
        D_80060560 = (rand() & 0x7F) + 200 - D_80060568;
        if (func_8002BE40(10) == 1)
        {
            sound = D_80047680[func_8002BE40(2)];
            if (!func_8001D794(D_80047694, 11))
            {
                func_8001D820(sound, 0, 0);
            }
        }
    }
    if (--D_80060564 == 0)
    {
        side = rand() & 1;
        n = func_8002168C();
        D_8006053C[n].kind = KIND_FRONT;
        D_8006053C[n].x = side == 1 ? 110 : 216;
        D_8006053C[n].y = 176;
        if (side == 1)
        {
            D_8006053C[n].right = 1;
            D_8006053C[n].anim = D_80047630[func_8002BE40(3)];
        }
        else
        {
            D_8006053C[n].right = 0;
            D_8006053C[n].anim = D_8004763C[func_8002BE40(3)];
        }
        D_8006053C[n].frame = 1;
        D_8006053C[n].timer = D_8006053C[n].anim->durations[1];
        D_8006053C[n].state = 0;
        D_8006053C[n].wait = 1;
        D_80060564 = (rand() & 0x7F) + 250 - D_80060568;
        if (func_8002BE40(10) == 1)
        {
            sound = D_80047680[func_8002BE40(2)];
            if (!func_8001D794(D_80047694, 11))
            {
                func_8001D820(sound, 0, 0);
            }
        }
    }
}

/* Run a frame of a ball. */
void func_8001F288(s32 i)
{
    D_8006053C[i].timer--;
    if (D_8006053C[i].timer == 0)
    {
        D_8006053C[i].frame++;
        if (D_8006053C[i].frame == 7)
        {
            D_8006053C[i].kind = KIND_NONE;
            D_80060550--;
            if (D_80060584 != 0)
            {
                D_80060584--;
                if (D_80060584 == 0)
                {
                    if (func_8002BE40(8) == 1 && !func_8001D794(D_80047694, 11))
                    {
                        func_8001D820(3, 0, 0);
                    }
                }
            }
            else
            {
                if (func_8002BE40(10) == 1 && !func_8001D794(D_80047694, 11))
                {
                    func_8001D820(3, 0, 0);
                }
            }
            return;
        }
        D_8006053C[i].timer = D_800472DC.durations[D_8006053C[i].frame];
    }
    D_8006053C[i].steps--;
    if (D_8006053C[i].steps == 0)
    {
        D_8006053C[i].steps = 12;
        D_8006053C[i].stage++;
        switch (D_8006053C[i].stage)
        {
            case 1:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) * 0.75 / 12.0;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) * 0.75 / 12.0;
                break;
            case 2:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) / 12;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) / 12;
                break;
            default:
                D_8006053C[i].dx = 0;
                D_8006053C[i].dy = 0;
                break;
        }
    }
    MOVE(i)
}

/* Run a frame of the bonus. */
void func_8001F5A0(s32 i)
{
    BALL_HIT_VARS

    switch (D_8006053C[i].state)
    {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4)
                {
                    D_8006053C[i].anim = &D_8004721C;
                    D_8006053C[i].frame = 0;
                    D_8006053C[i].timer = D_8004721C.durations[0];
                    D_8006053C[i].y += 2;
                    D_8006053C[i].state++;
                    break;
                }
                D_8006053C[i].timer = D_8004723C.durations[D_8006053C[i].frame];
            }
            D_80060558++;
            break;
        case 1:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4)
                {
                    D_8006053C[i].frame = 0;
                }
                D_8006053C[i].timer = D_8004721C.durations[D_8006053C[i].frame];
            }
            D_8006053C[i].x++;
            if (D_8006053C[i].x >= 230)
            {
                D_8006053C[i].anim = &D_8004725C;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004725C.durations[0];
                D_8006053C[i].y -= 2;
                D_8006053C[i].state++;
                break;
            }
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0)
            {
                D_8006053C[i].anim = &D_8004729C;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004729C.durations[0];
                D_8006053C[i].state = 3;
            }
            D_80060558++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4)
                {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004725C.durations[0];
            }
            D_80060558++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 2)
                {
                    D_8006053C[i].anim = &D_8004721C;
                    D_8006053C[i].frame = 0;
                    D_8006053C[i].timer = D_8004721C.durations[0];
                    D_8006053C[i].state = 1;
                    D_8006053C[i].wait = (rand() & 0x7F) + 10;
                    break;
                }
                D_8006053C[i].timer = D_8004729C.durations[D_8006053C[i].frame];
            }
            D_80060558++;
            break;
        case 4:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 5)
                {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004727C.durations[D_8006053C[i].frame];
            }
            D_80060558++;
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state != 4)
    {
        FOR_EACH_BALL(i, D_8006053C[i].anim->hitboxes)
        if (D_8006053C[n].frame >= 6 && HIT)
        {
            func_800216DC();
            D_8006053C[n].kind = KIND_NONE;
            D_80060550--;
            D_8006053C[i].state = 4;
            D_8006053C[i].anim = &D_8004727C;
            D_8006053C[i].frame = 0;
            D_8006053C[i].timer = D_8004727C.durations[0];
            D_80060580 = 50;
            D_80060554 = 10;
            D_80060578 = 6;
            if (!func_8001D794(D_80047694, 11))
            {
                func_8001D820(4, 0, 0);
            }
            break;
        }
        END_FOR_EACH_BALL
    }
}

/* Run a frame of a player walking. */
void func_8001FB40(s32 i)
{
    BALL_HIT_VARS

    switch (D_8006053C[i].state)
    {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 6)
                {
                    D_8006053C[i].frame = 0;
                }
                D_8006053C[i].timer = D_8004737C.durations[0];
            }
            D_8006053C[i].x++;
            if (D_8006053C[i].x == 280)
            {
                D_8006053C[i].kind = KIND_NONE;
            }
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0)
            {
                D_8006053C[i].frame = 6;
                D_8006053C[i].timer = D_8004737C.durations[6];
                D_8006053C[i].state++;
            }
            D_8006055C++;
            break;
        case 1:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 9)
                {
                    D_8006053C[i].frame = D_8006053C[i].x >= 210 ? 15 : 9;
                    D_8006053C[i].state = D_8006053C[i].x >= 210 ? 3 : 2;
                    D_8006053C[i].wait = (rand() & 0x3F) + 40;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
            }
            if ((D_8006053C[i].timer & 1) && D_8006053C[i].frame != 8)
            {
                D_8006053C[i].x++;
                if (D_8006053C[i].x == 280)
                {
                    D_8006053C[i].kind = KIND_NONE;
                }
            }
            D_8006055C++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 15)
                {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 13)
                {
                    func_80020EA4(D_8006053C[i].x, D_8006053C[i].y - 31, 4);
                }
            }
            D_8006055C++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame = 16;
                D_8006053C[i].state++;
                D_8006053C[i].timer = D_8004737C.durations[16];
            }
            if (D_8006053C[i].timer & 1)
            {
                D_8006053C[i].x--;
                if (D_8006053C[i].x < 41)
                {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
            }
            D_8006055C++;
            break;
        case 4:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 22)
                {
                    D_8006053C[i].frame = 16;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
            }
            D_8006053C[i].x--;
            if (D_8006053C[i].x < 41)
            {
                D_8006053C[i].kind = KIND_NONE;
                break;
            }
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0)
            {
                D_8006053C[i].frame = 22;
                D_8006053C[i].state++;
                D_8006053C[i].timer = D_8004737C.durations[22];
            }
            D_8006055C++;
            break;
        case 5:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 25)
                {
                    D_8006053C[i].frame = D_8006053C[i].x <= 70 ? 33 : 25;
                    D_8006053C[i].state = D_8006053C[i].x <= 70 ? 7 : 6;
                    D_8006053C[i].wait = (rand() & 0x3F) + 40;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
            }
            if ((D_8006053C[i].timer & 1) && D_8006053C[i].frame != 24)
            {
                D_8006053C[i].x--;
                if (D_8006053C[i].x < 41)
                {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
            }
            D_8006055C++;
            break;
        case 6:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 33)
                {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 31)
                {
                    func_80020EA4(D_8006053C[i].x + 8, D_8006053C[i].y - 49, 4);
                }
            }
            D_8006055C++;
            break;
        case 7:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004737C.durations[0];
                D_8006053C[i].state = 0;
            }
            if (D_8006053C[i].timer & 1)
            {
                D_8006053C[i].x++;
                if (D_8006053C[i].x == 280)
                {
                    D_8006053C[i].kind = KIND_NONE;
                }
            }
            D_8006055C++;
            break;
        case 8:
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state != 8)
    {
        FOR_EACH_BALL(i, D_8004737C.hitboxes)
        if (D_8006053C[n].frame >= 6 && HIT)
        {
            func_800216DC();
            D_8006053C[n].kind = KIND_NONE;
            D_80060550--;
            D_8006053C[i].state = 8;
            D_8006053C[i].wait = 20;
            func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
            break;
        }
        END_FOR_EACH_BALL
    }
}

/* Run a frame of a player at the back. */
void func_8002041C(s32 i)
{
    BALL_HIT_VARS

    switch (D_8006053C[i].state)
    {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4)
                {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
            }
            D_80060560++;
            break;
        case 1:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 8)
                {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 7)
                {
                    func_80020EA4(D_8006053C[i].x - 10, D_8006053C[i].y - 10, 3);
                }
            }
            D_80060560++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 12)
                {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
            }
            D_80060560++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 14)
                {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
            }
            D_80060560++;
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state != 3)
    {
        FOR_EACH_BALL(i, D_8004739C.hitboxes)
        if (D_8006053C[n].frame >= 5 && D_8006053C[n].frame <= 7 && HIT)
        {
            func_800216DC();
            D_8006053C[n].kind = KIND_NONE;
            D_80060550--;
            D_8006053C[i].state = 3;
            D_8006053C[i].frame = 12;
            D_8006053C[i].timer = D_8004739C.durations[12];
            func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
            break;
        }
        END_FOR_EACH_BALL
    }
}

/* Run a frame of a player in front. */
void func_800207FC(s32 i)
{
    BALL_HIT_VARS

    switch (D_8006053C[i].state)
    {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 15)
                {
                    D_8006053C[i].wait = (rand() & 0x1F) + 10;
                    D_8006053C[i].frame = 31;
                    D_8006053C[i].state++;
                    break;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
            }
            D_80060564++;
            break;
        case 1:
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0)
            {
                D_8006053C[i].frame = 15;
                D_8006053C[i].state++;
                D_8006053C[i].timer = D_8006053C[i].anim->durations[15];
                D_8006053C[i].x = (rand() & 0x7F) + 100;
            }
            D_80060564++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 24)
                {
                    D_8006053C[i].frame = 28;
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 23)
                {
                    func_80020EA4(D_8006053C[i].x - 8, D_8006053C[i].y - 40, 3);
                }
            }
            D_80060564++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 31)
                {
                    D_8006053C[i].state = 1;
                    D_8006053C[i].frame = 31;
                    D_8006053C[i].wait = (rand() & 0x1F) + 10;
                    break;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
            }
            D_80060564++;
            break;
        case 5:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0)
            {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 27)
                {
                    D_8006053C[i].kind = KIND_NONE;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
            }
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state < 4 && D_8006053C[i].frame != 31)
    {
        FOR_EACH_BALL(i, D_8006053C[i].anim->hitboxes)
        if (D_8006053C[i].state == 0 && D_8006053C[n].frame >= 3 && D_8006053C[n].frame <= 6 && HIT)
        {
            func_800216DC();
            D_8006053C[n].kind = KIND_NONE;
            D_80060550--;
            if (D_8006053C[i].right)
            {
                D_8006053C[i].x += 10 + D_800475C0[D_8006053C[i].frame];
                D_8006053C[i].y += 10 + D_800475F8[D_8006053C[i].frame];
            }
            else
            {
                D_8006053C[i].x -= 12 + D_800475C0[D_8006053C[i].frame];
                D_8006053C[i].y += 10 + D_800475F8[D_8006053C[i].frame];
            }
            D_8006053C[i].state = 4;
            D_8006053C[i].frame = 0;
            D_8006053C[i].wait = 20;
            func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
            break;
        }
        if ((D_8006053C[i].state == 2 || D_8006053C[i].state == 3)
            && (D_8006053C[n].frame == 3 || D_8006053C[n].frame == 4) && HIT)
        {
            func_800216DC();
            D_8006053C[n].kind = KIND_NONE;
            D_80060550--;
            D_8006053C[i].state = 5;
            D_8006053C[i].frame = 24;
            D_8006053C[i].timer = D_8006053C[i].anim->durations[24];
            func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
            break;
        }
        END_FOR_EACH_BALL
    }
}

/* Shoot a ball back. */
void func_80020EA4(s32 x, s32 y, u32 frame)
{
    s32 i;

    i = func_8002168C();
    D_8006053C[i].kind = KIND_RETURN;
    D_8006053C[i].x = x;
    D_8006053C[i].y = y;
    D_8006053C[i].anim = &D_800472DC;
    D_8006053C[i].frame = frame;
    D_8006053C[i].timer = D_800472DC.durations[frame];
    D_8006053C[i].targetX = 160;
    D_8006053C[i].targetY = 180;
    D_8006053C[i].fx = x;
    D_8006053C[i].fy = y;
    switch (frame)
    {
        case 6:
            D_8006053C[i].steps = 18;
            D_8006053C[i].stage = 3;
            D_8006053C[i].dx = 0;
            D_8006053C[i].dy = 0;
            break;
        case 5:
            D_8006053C[i].steps = 12;
            D_8006053C[i].stage = 3;
            D_8006053C[i].dx = (x - 160) * 0.07 / 12.0;
            D_8006053C[i].dy = (y - 180) * 0.07 / 12.0;
            break;
        case 4:
            D_8006053C[i].steps = 6;
            D_8006053C[i].stage = 3;
            D_8006053C[i].dx = (x - 160) * 0.07 / 6.0;
            D_8006053C[i].dy = (y - 180) * 0.07 / 6.0;
            break;
        case 3:
            D_8006053C[i].steps = 12;
            D_8006053C[i].stage = 2;
            D_8006053C[i].dx = (x - 160) * 0.18 / 12.0;
            D_8006053C[i].dy = (y - 180) * 0.18 / 12.0;
            break;
        case 2:
            D_8006053C[i].steps = 6;
            D_8006053C[i].stage = 2;
            D_8006053C[i].dx = (x - 160) * 0.18 / 6.0;
            D_8006053C[i].dy = (y - 180) * 0.18 / 6.0;
            break;
        case 1:
            D_8006053C[i].steps = 12;
            D_8006053C[i].stage = 1;
            D_8006053C[i].dx = (x - 160) / 12;
            D_8006053C[i].dy = (y - 180) / 12;
            break;
        case 0:
            D_8006053C[i].steps = 6;
            D_8006053C[i].stage = 1;
            D_8006053C[i].dx = (x - 160) / 6;
            D_8006053C[i].dy = (y - 180) / 6;
            break;
    }
}

/* Run a frame of a ball shot back. */
void func_800213E4(s32 i)
{
    D_8006053C[i].timer--;
    if (D_8006053C[i].timer == 0)
    {
        D_8006053C[i].frame--;
        D_8006053C[i].timer = D_800472DC.durations[D_8006053C[i].frame];
    }
    D_8006053C[i].steps--;
    if (D_8006053C[i].steps == 0)
    {
        D_8006053C[i].steps = 12;
        D_8006053C[i].stage--;
        switch (D_8006053C[i].stage)
        {
            case 1:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) / 12;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) / 12;
                break;
            case 2:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) * 0.18 / 12.0;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) * 0.18 / 12.0;
                break;
            default:
                D_8006053C[i].kind = KIND_NONE;
                if (D_8006054C != 0)
                {
                    D_8006054C--;
                    if (D_8006054C == 0)
                    {
                        D_80060548 = 1;
                    }
                }
                break;
        }
    }
    MOVE(i)
}

/* Find a free sprite. */
s32 func_8002168C()
{
    u32 i;

    for (i = 0; i < 256; i++)
    {
        if (i != D_80060540)
        {
            if (D_8006053C[i].kind == KIND_NONE)
            {
                return i;
            }
        }
        else
        {
            D_80060540++;
            break;
        }
    }
    return i;
}

/* Count a hit. */
void func_800216DC()
{
    if (D_80060584 < 15)
    {
        D_80060584 += 3;
    }
    D_80060570++;
}

/* Find a ball, starting at sprite i. */
s32 func_8002170C(s32* i)
{
    while (D_8006053C[*i].kind != KIND_TENNIS_BALL && *i != D_80060540)
    {
        (*i)++;
    }
    return *i != D_80060540;
}

s32 func_800217A0()
{
    if (func_8001EC68(D_8005F6D0, &D_8005F6D4))
    {
        if (func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378))
        {
            return 1;
        }
    }
    return 0;
}

s32 func_80021804(s32 arg0)
{
    DVECTOR pos;
    s32 x, y;
    u32 frames;
    s32 quit;
    s32 buttons;
    s32 now;

    quit = 0;
    D_8005F6C8 = 0;
    D_80060544 = arg0;
    if (!func_8001DB0C())
    {
        return 0;
    }
    func_8001D820(29, 0, 1);
    do
    {
        D_8005F6D4 = 0;
        func_80018998();
        func_800193C4(&pos);
        x = pos.vx;
        y = pos.vy;
        if (D_8005F6C8 == 0)
        {
            D_8005F6C8 = VSync(-1) * 17;
            frames = 1;
        }
        else
        {
            now = VSync(-1) * 17;
            frames = (u32)(now - D_8005F6C8) * 3 / 50;
            D_8005F6C8 = now - (now - D_8005F6C8 - frames * 50 / 3);
        }
        if (frames != 0)
        {
            buttons = func_80019908() | func_800199D8();
            while (!quit && frames != 0)
            {
                quit = !func_8001E0E8(x, y, buttons);
                buttons &= ~1;
                frames--;
            }
        }
        if (!quit)
        {
            quit = !func_800217A0();
            func_8001A4B4();
        }
    } while (!quit);
    func_800193FC();
    func_8001DC18();
    func_8001A50C();
    return 1;
}

/* Is a sound of the spitting game playing? */
s32 func_800219C0(s32 sound)
{
    s32 i;
    s32 r;

    r = 0;
    for (i = 0; i < 28; i++)
    {
        if (D_80048684[i] == sound)
        {
            r = func_8001A930(i);
            break;
        }
    }
    return r;
}

s32 func_80021A1C(s32* sounds, u32 count)
{
    u32 i;
    s32 r = 0;

    for (i = 0; !r && i < count; i++)
    {
        r = func_800219C0(sounds[i]);
    }
    return r;
}

void func_80021A88(s32 sound, s32 unused, s32 loop)
{
    s32 i;

    for (i = 0; i < 28; i++)
    {
        if (D_80048684[i] == sound)
        {
            func_8001AA3C(i, loop);
            break;
        }
    }
}

void func_80021AE4(s32 sound)
{
    s32 i;

    for (i = 0; i < 28; i++)
    {
        if (D_80048684[i] == sound)
        {
            func_8001A97C(i);
            break;
        }
    }
}
