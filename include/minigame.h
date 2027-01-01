#ifndef MINIGAME_H
#define MINIGAME_H

#include "game.h"

typedef struct {
    s32 unk0;
    u32 count; /* frames */
    u32* sprites;
    u16* durations;
    s32 unk10;
    VnmRect** hitboxes;
    s32 unk18[2];
} Anim;

/* The time in milliseconds. */
#define TIME (VSync(-1) * 50 / 3)

/* Set an entry of a list of sprites. */
#define DRAW(list, n, _sprite, _x, _y, _depth) \
    (list)[n].sprite = _sprite;                \
    (list)[n].x = _x;                          \
    (list)[n].y = _y;                          \
    (list)[n].depth = _depth;                  \
    (list)[n].brightness = 128;

/* The screens of a minigame. */
#define SCREEN_TITLE 0
#define SCREEN_PLAY 1
#define SCREEN_BONUS 2
#define SCREEN_OVER 3

#endif /* MINIGAME_H */
