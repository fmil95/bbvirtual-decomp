#ifndef VNM_H
#define VNM_H

/*
 * VNM scene modules: ROOM/nn/GAME00nn.BIN.
 *
 * A module is data for the scene engine (src/scene.c), not machine code. All
 * pointers in the file are offsets from its start; func_80017C18 turns them
 * into addresses after loading. Linking a module at address 0 therefore gives
 * the original file.
 *
 * Field meanings come from how the engine reads them. Fields it was not seen
 * reading are named unk.
 */

#include "common.h"
#include "psyq.h" /* DVECTOR */

#define VNM_MAGIC 0x1A4D4E56 /* "VNM\x1A" */
#define VNM_VERSION 0x80000000

typedef struct {
    s16 x, y;
    u16 w, h;
} VnmRect;

/* Whether point p is in rectangle r. */
#define IN_RECT(p, r) \
    ((p)->vx >= (r)->x && (p)->vy >= (r)->y && (p)->vx < (r)->x + (r)->w && (p)->vy < (r)->y + (r)->h)

/* One screen of the scene, and where walking off it leads. */
typedef struct {
    DVECTOR scroll;
    u8 target[8];     /* background each exit leads to */
    VnmRect exit[8];
} VnmBackground;

typedef struct {
    VnmRect rect;
    u32 scene; /* scene entered when the player stands in rect */
} VnmExit;

typedef struct {
    char name[20];
    VnmRect rect;
} VnmRegion;

typedef struct {
    u32 count;
    u32* frames;     /* sprite numbers */
    u16* durations;
    VnmRect* hit;    /* clickable area of each frame */
    VnmRect* base;   /* floor area of each frame, blocks walking */
} VnmAnim;

typedef struct {
    char name[20];
    u32 speed;     /* walking speed */
    u32 anims[16]; /* standing, walking and turning animations by direction */
} VnmObject;

/* Tests of the scene state. Conditions are ANDed; COND_NONE entries are skipped. */
enum {
    COND_NONE = 0,
    COND_FALSE = 1,
    COND_VERB_OBJECT = 2,     /* verb a used on object b */
    COND_VERB_REGION = 3,     /* verb a used on region b */
    COND_ITEM_OBJECT = 4,     /* item a used on object b */
    COND_ITEM_REGION = 5,     /* item a used on region b */
    COND_HAS_ITEM = 6,        /* item a */
    COND_LACKS_ITEM = 7,      /* item a */
    COND_FLAG_SET = 8,        /* flag b */
    COND_FLAG_CLEAR = 9,      /* flag b */
    COND_FROM_SCENE = 10,     /* came from scene b */
    COND_ITEM_IS = 11,        /* item b */
    COND_ITEM_ITEM = 12,      /* on item a */
    COND_BACKGROUND = 13,     /* background a is shown */
    COND_NOT_FROM_SCENE = 14, /* scene b */
    COND_IN_REGION = 16,      /* player stands in region b */
    COND_FIRST_VISIT = 17,
    COND_VISITED = 18
};

/* What an event changes once its commands have run (func_80017B08). */
enum {
    EFFECT_NONE = 0,
    EFFECT_GIVE_ITEM = 1,  /* item a, which also becomes the selected one */
    EFFECT_TAKE_ITEM = 2,  /* item a */
    EFFECT_SET_FLAG = 3,   /* flag b */
    EFFECT_CLEAR_FLAG = 4, /* flag b */
    EFFECT_STATE_4 = 5,    /* puts the engine in state 4 */
    EFFECT_GO_TO_SCENE = 6 /* scene b */
};

typedef struct {
    u8 op;
    u8 a;
    u16 b;
} VnmCond, VnmEffect;

/* An object placed in the scene when its conditions hold. */
typedef struct {
    VnmCond cond[8];
    u32 object;
    u32 anim;
    s16 x, y;
} VnmPlacement;

/* Script commands. A list ends with CMD_END, whose time ends the event. */
enum {
    CMD_END = 0,
    CMD_MOVE = 3,       /* object, x, y, arg = duration */
    CMD_PLACE = 4,      /* object, x, y */
    CMD_ANIM = 5,       /* object, arg = animation */
    CMD_BACKGROUND = 7, /* arg = background */
    CMD_SPEECH = 8,     /* arg = line */
    CMD_SOUND = 10,     /* arg = sound */
    CMD_LOOP_START = 11, /* arg = sound */
    CMD_LOOP_STOP = 12  /* arg = sound */
};

typedef struct {
    u16 op;
    u16 object;
    u32 time; /* frame of the event it runs on */
    DVECTOR pos;
    u32 arg;
} VnmCommand;

typedef struct {
    VnmCond cond[8];
    VnmEffect effect[8];
    u32 commandCount;
    VnmCommand* commands;
} VnmEvent;

typedef struct {
    VnmCond cond[8];
    u32 sound;
} VnmLoop;

typedef struct {
    u32 magic;
    u32 version;
    u32 size;
    u32 width, height;
    u32 layerCount;
    u32* layerSprites;
    u16* layerDepths;
    VnmBackground backgrounds[4];
    u32 walkAreaCount;
    VnmRect* walkAreas;
    u32 exitCount;
    VnmExit* exits;
    u32 regionCount;
    VnmRegion* regions;
    u32 animCount;
    VnmAnim* anims;
    u32 objectCount;
    VnmObject* objects;
    u32 placementCount;
    VnmPlacement* placements;
    u32 eventCount;
    VnmEvent* events;
    u32* cursorSprites;
    u32* itemSprites;
    VnmRect* itemRects;
    u32* menuSprites;
    u32 soundCount;
    u32* sounds;
    u32 loopCount;
    VnmLoop* loops;
    s32 player; /* object the player controls, -1 = none */
} VnmModule;

#endif /* VNM_H */
