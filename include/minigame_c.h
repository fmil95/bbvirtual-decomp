#ifndef MINIGAME_C_H
#define MINIGAME_C_H

/* The air guitar. */

#include "common.h"
#include "vnm.h"
#include "pst.h"
#include "minigame.h"

typedef struct {
    s32 visible;
    s32 x, y;
    s32 unkC, unk10;
    Anim* anim;
    u32 frame;
    s32 timer;
    s32 unk20[2];
} GuitarSprite;

typedef struct {
    u8 note; /* NOTE_OFF, NOTE_END or key */
    u16 time; /* until the next one */
} Note;

typedef struct {
    s32 magic; /* "AIRG" */
    Note notes[2049];
} Song;

#define NOTE_OFF 0xFE
#define NOTE_END 0xFF
#define SONG_LENGTH 15000

/* D_8005FF80 */
enum {
    MODE_STOP,
    MODE_PLAY,
    MODE_RECORD,
    MODE_OVERDUB
};

#define MOVE_LEVEL(level, target)                 \
    if (level < target - 2) {                     \
        level++;                                  \
    } else if (level > target + 1) {              \
        level--;                                  \
    } else {                                      \
        step = rand() & 3;                        \
        if (step > 2) {                           \
            step = 2;                             \
        }                                         \
        step--;                                   \
        if (step < 0 && level == 0) {             \
            step = -step;                         \
        }                                         \
        if (step > 0 && level == 11) {            \
            step = -step;                         \
        }                                         \
        level += step;                            \
    }

extern Song D_800739D8;

/* Defined in minigame_c.c */
extern u8 D_8005FF80;
extern s32 D_8005FF84;
extern VnmRect D_8005FF88;
extern VnmRect D_8005FF90;
extern s32 D_8005FF98;
extern u8 D_8005FF9C;
extern s32 D_8005FFA0;
extern u8 D_8005FFA4;
extern s32 D_8005FFA8;
extern u32* D_8005FFAC;
extern VnmRect* D_8005FFB0;
extern u16 D_8005FFB4;
extern u16 D_8005FFB6;
extern u16 D_8005FFB8;
extern u16 D_8005FFBA;
extern s32 D_8005FFBC;
extern u16 D_8005FFC0;
extern u16 D_8005FFC2;
extern u16 D_8005FFC4;
extern u8 D_8005FFC6;
extern s32 D_8005FFC8;
extern u8 D_8005FFCC;
extern u8 D_8005FFCD;
extern u8 D_8005FFCE;
extern u8 D_8005FFCF;
extern s32 D_8005FFD0;
extern u32 D_8005FFD4;

s32 func_80025CC8();
void func_80025DB8();
void func_80025E6C();
void func_80026468();
s32 func_800264B4(s32 x, s32 y, s32 buttons);
s32 func_80026EC4(s32 x, s32 y, s32 buttons);
s32 func_80027008(s32 x, s32 y, s32 buttons);
s32 func_80027058(DrawSprite* list, u32* count);
s32 func_800273FC(DrawSprite* list, u32* count);
s32 func_80027528(DrawSprite* list, u32* count);
void func_80027574();
void func_80027624();
void func_8002764C();
void func_80027674();
void func_80027728();
void func_800277B0(u8 guitar);
void func_80027818();
void func_80027910();
void func_80027958();
s32 func_800279BC(u8 guitar, u8 note);
void func_800279E8(u8 note);
void func_80027D6C(u8 note);
void func_80027FF0();
void func_80028080();
s32 func_800280CC(s32 first);
s32 func_80028320(s32 sound);
s32 func_80028340(s32* sounds, u32 count);
void func_800283AC(s32 sound, s32 unused, s32 loop);
void func_800283D0(s32 sound);

#endif /* MINIGAME_C_H */
