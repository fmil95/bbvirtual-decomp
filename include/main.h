#ifndef MAIN_H
#define MAIN_H

/* Startup, loading scenes and the main loop. */

#include "common.h"
#include "vnm.h"
#include "scene.h"
#include "pst.h"

/* Add a sprite to the list drawn this frame. */
#define ADD_SPRITE(_sprite, _x, _y, _depth, _brightness)      \
    D_8005F6D0[D_8005F6D4].sprite = _sprite;                  \
    D_8005F6D0[D_8005F6D4].x = _x;                            \
    D_8005F6D0[D_8005F6D4].y = _y;                            \
    D_8005F6D0[D_8005F6D4].depth = _depth;                    \
    D_8005F6D0[D_8005F6D4].brightness = _brightness;          \
    D_8005F6D4++

/* Buffers scenes are loaded into. */
extern u8 D_8007E778[0xA000];  /* XALIST.BIN */
extern u8 D_8008DB78[0x7800];  /* SNDnnnn.VH */
extern u8 D_80095378[0xBB800]; /* SNDnnnn.VB, then SPRTnnnn.PST, or the movie buffers */
extern VnmModule D_80150BF0;   /* GAMEnnnn.BIN */
extern DrawSprite D_80060738[];

/* Defined in main.c */
extern char D_80045A88[256];
extern char D_80045B88[20];
extern char D_80045B9C[20];
extern s32 D_8005F6C8;
extern s32 D_8005F6CC;
extern DrawSprite* D_8005F6D0;
extern u32 D_8005F6D4;
extern s32 D_8005F6D8;
extern s32 D_8005F6DC;
extern s32 D_8005F6E0;
extern GameState* D_80060734; /* game that was loaded */

void func_80011B98();
void func_80011BA0(char* fmt, ...);
s32 func_80011BB8(s32 scene);
s32 func_80011C50(s32 scene);
s32 func_80011CB0(s32 scene);
void func_80011D04();
VnmModule* func_80011D0C(u32 scene);
void func_80011DC8();
void func_80011E1C(s32 brightness);
void func_80011E68();
void func_80011EC0();
s32 func_80011EE8();

#endif /* MAIN_H */
