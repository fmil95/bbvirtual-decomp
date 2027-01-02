#ifndef MINIGAME_C_DATA_H
#define MINIGAME_C_DATA_H

/* Data of the air guitar: its animations, scenery and tables. */

#include "common.h"
#include "psyq.h"
#include "vnm.h"
#include "minigame.h"

/* Air guitar: where to draw a pressed key, and the hand that plays it. */
typedef struct {
    s32 x, y, frame;
} KeySprite;

typedef struct {
    s32 frame;
    s32 flash;
} HandSprite;

typedef struct {
    s32 note;
    VnmRect rect;
} Key;

/* Defined in minigame_c_data.c */
extern VnmRect* D_80048790[18];
extern u32 D_800487D8[9];
extern u32 D_800487FC[3];
extern u32 D_80048808[7];
extern u32 D_80048824[9];
extern u32 D_80048848[24];
extern u32 D_800488A8[13];
extern u32 D_800488DC[3];
extern u32 D_800488E8[4];
extern u32 D_800488F8[4];
extern u32 D_80048908[5];
extern u32 D_8004891C[4];
extern u32 D_8004892C[4];
extern u32 D_8004893C[4];
extern u32 D_8004894C[7];
extern u32 D_80048968[18];
extern u32 D_800489B0[19];
extern u16 D_800489FC[9];
extern u16 D_80048A10[6];
extern u16 D_80048A1C[30];
extern u16 D_80048A58[18];
extern s32 D_80048A7C[18];
extern Anim D_80048AC4;
extern Anim D_80048AE4;
extern Anim D_80048B04;
extern Anim D_80048B24;
extern Anim D_80048B44;
extern Anim D_80048B64;
extern Anim D_80048B84;
extern Anim D_80048BA4;
extern Anim D_80048BC4;
extern Anim D_80048BE4;
extern Anim D_80048C04;
extern Anim D_80048C24;
extern Anim D_80048C44;
extern Anim D_80048C64;
extern Anim D_80048C84;
extern Anim D_80048CA4;
extern Anim D_80048CC4;
extern Anim D_80048CE4;
extern Anim D_80048D04;
extern Anim D_80048D24;
extern Anim D_80048D44;
extern Anim D_80048D64;
extern Anim D_80048D84;
extern Anim D_80048DA4;
extern Anim D_80048DC4;
extern Anim D_80048DE4;
extern Anim D_80048E04;
extern Anim D_80048E24;
extern Anim D_80048E44;
extern Anim D_80048E64;
extern Anim D_80048E84;
extern Anim D_80048EA4;
extern Anim D_80048EC4;
extern Anim D_80048EE4;
extern Anim D_80048F04;
extern Anim D_80048F24;
extern Anim D_80048F44;
extern Anim D_80048F64;
extern Anim D_80048F84;
extern Scenery D_80048FA4;
extern Key D_80048FE8[13];
extern VnmRect D_80049084[11]; /* buttons */
extern DVECTOR D_800490DC[56]; /* positions of the sprites */
extern KeySprite D_800491BC[13]; /* pressed keys */
extern HandSprite D_80049258[13]; /* hand on the guitar for each key */

#endif /* MINIGAME_C_DATA_H */
