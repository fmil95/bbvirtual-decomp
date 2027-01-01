#ifndef MINIGAME_H
#define MINIGAME_H

#include "game.h"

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

/* Insects: speed in a direction, and the food to protect. */
typedef struct {
    s32 dx, dy;
} Speed;

typedef struct {
    Anim* anim;
    Anim* unk4;
    Anim* carried;
    s32 x, y;
} Food;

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
