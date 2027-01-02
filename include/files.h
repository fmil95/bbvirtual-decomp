#ifndef FILES_H
#define FILES_H

/* File names, fixed point and timing. */

#include "common.h"

/* 20.12 fixed point */
typedef s32 Fixed;

extern char D_800738D8[]; /* file name buffer */

/* Defined in files.c */
extern s32 D_8005F7FC;

char* func_8001D390(s32 scene);
char* func_8001D3D4(s32 scene);
char* func_8001D418(s32 scene);
char* func_8001D45C(s32 scene);
char* func_8001D4A0(s32 movie);
char* func_8001D4E0();
char* func_8001D51C(s32 num);
void func_8001D55C(s32 value, u32* out);
void func_8001D568(u32 value, u32* out);
void func_8001D574(u32 a, u32 b, u32* out);
void func_8001D580(u32 a, u32 b, u32* out);
void func_8001D5A4(u32 a, u32 b, u32* out);
void func_8001D608(u32 value, u32* out);
void func_8001D73C(s32 time);
s32 func_8001D770();
s32 func_8001D794(s32* sounds, u32 count);
s32 func_8001D800(s32 sound);
void func_8001D820(s32 sound, s32 arg1, s32 loop);
void func_8001D844(s32 sound);

#endif /* FILES_H */
