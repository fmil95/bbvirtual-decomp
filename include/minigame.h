#ifndef MINIGAME_H
#define MINIGAME_H

#include "common.h"
#include "psyq.h"
#include "vnm.h"

/* What the four minigames share. */

typedef struct Anim {
    s32 unk0;
    u32 count; /* frames */
    u32* sprites;
    u16* durations;
    VnmRect** unk10; /* always empty */
    VnmRect** hitboxes;
    s32* unk18; /* always empty */
    struct Anim* unk1C;
} Anim;

/* Every minigame has one of these after its animations. */
typedef struct {
    u32 unk0[13];
    Anim* anim;
    s32 backgrounds[3]; /* sprites */
} Scenery;

/* The time in milliseconds. */
#define TIME (VSync(-1) * 50 / 3)

/* Set an entry of a list of sprites. */
#define DRAW(list, n, _sprite, _x, _y, _depth) \
    (list)[n].sprite = _sprite;                \
    (list)[n].x = _x;                          \
    (list)[n].y = _y;                          \
    (list)[n].depth = _depth;                  \
    (list)[n].brightness = 128;

/* The kind of a free sprite. */
#define KIND_NONE 0

/* The screens of a minigame. */
#define SCREEN_TITLE 0
#define SCREEN_PLAY 1
#define SCREEN_BONUS 2
#define SCREEN_OVER 3

/* The current screen; the tennis game and the bug shooter share it. */
extern u32 D_80060724;

#endif /* MINIGAME_H */
