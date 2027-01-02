#ifndef SOUND_H
#define SOUND_H

/* Sound effects and XA sounds. */

#include "common.h"
#include "psyq.h"

/* Entry of XALIST.BIN; the first one holds the number of entries. */
typedef struct
{
    u16 length; /* in units of 32 sectors */
    u8 file;
    u8 channel;
} XaEntry;

typedef struct
{
    s32 sound; /* -1 = free */
    s32 loop;
    s32 delay; /* frames before its state is looked at */
} Voice;

extern Voice D_8006E368[24];
extern DslFILE D_8006E488[24];

/* Defined in sound.c */
extern s32 D_8005F7E4;
extern s32 D_8005F7E8;
extern XaEntry* D_8005F7EC;
extern XaEntry* D_8005F7F0;

s32 func_8001A65C(u32 num);
s32 func_8001A7AC();
s32 func_8001A828();
s32 func_8001A870(u8* vh, u8* vb);
void func_8001A8E8();
s32 func_8001A930(s32 sound);
void func_8001A97C(s32 sound);
void func_8001A9F4();
void func_8001AA3C(s32 sound, s32 loop);
void func_8001AAD8(u8 status, u8* result);
void func_8001AB10();
s32 func_8001AC9C(void* list);
void func_8001AD40(void);
void func_8001AD48();
void func_8001AD84();
void func_8001ADC0();

#endif /* SOUND_H */
