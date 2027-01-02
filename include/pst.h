#ifndef PST_H
#define PST_H

/* "PST" sprite modules: sprites made of 8x8 tiles. */

#include "common.h"
#include "psyq.h"

/* Entry of the list of sprites drawn each frame (func_8001A014). */
typedef struct
{
    s32 sprite;
    s32 x, y;
    s32 depth; /* larger is drawn first */
    u8 brightness;
} DrawSprite;

typedef struct
{
    u16 w, h; /* in tiles */
    s16 x, y; /* offset */
    s32 map;  /* first entry in the map */
} PstSprite;

typedef struct
{
    u8 u, v;
    u8 clut;
    u8 page;
} PstTile;

typedef struct
{
    char magic[5];
    u8 loaded; /* offsets are pointers */
    u8 version;
    u8 pad7;
    s32 size;           /* 08 */
    s32 spriteCount;    /* 0C */
    PstSprite* sprites; /* 10 */
    s32 mapCount;       /* 14 */
    u16* map;           /* 18: tile + 1, 0 = empty */
    s32 tileCount;      /* 1C */
    PstTile* tiles;     /* 20 */
    u32 pageCount;      /* 24 */
    u8* pages;          /* 28: 128x256 pairs of texture pages */
    u16 cluts256;       /* 2C */
    u16 cluts16;        /* 2E */
    u32* cluts;         /* 30 */
} PstModule;

typedef struct
{
    SPRT_8 sprt;
    DR_TPAGE tpage;
} PstPrim;

typedef struct
{
    u32 ot;
    PstPrim* prims;
    u32 count;
} PstBuffer;

typedef void (*PstPrint)(char* fmt, ...);

extern PstBuffer D_8006E178[2];
extern u16 D_8006E190[][2]; /* texture page of each page: 4 bit, 8 bit */
extern s16 D_8006E1E8[];    /* CLUT ids */

/* Defined in pst.c */
extern PstBuffer* D_8005F7C8;
extern s32 D_8005F7CC;
extern PstPrint D_8005F7D0;
extern s32 D_80060728;

void func_80019BE0(char* fmt, ...);
s32 func_80019BF8(PstModule* a, PstModule* b);
s32 func_80019C08(PstModule* module);
s32 func_80019C54(void* ptr, s32 size);
void func_80019DE0(PstModule* module);
void func_80019EFC(PstModule* module);
s32 func_8001A014(DrawSprite* list, u32 count, void* ptr);
void func_8001A4B4();
void func_8001A4DC();
void func_8001A50C();
void func_8001A54C(s32 arg0);
u32* func_8001A558(char* name, void* buf, u32 size);

#endif /* PST_H */
