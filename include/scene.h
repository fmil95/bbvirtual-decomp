#ifndef SCENE_H
#define SCENE_H

/* The scene engine: actors, path finding and event scripts. */

#include "common.h"
#include "psyq.h"
#include "vnm.h"
#include "pst.h"

/* An object of the scene. */
typedef struct
{
    u8 direction;
    u8 turn;  /* direction it is turning to */
    u8 delay;
    s32 x, y;   /* 16.16 */
    s32 dx, dy;
    DVECTOR target; /* where it walks to */
    s32 steps;  /* left to the target */
    VnmObject* object;
    u32 anim;   /* index in object->anims */
    VnmAnim* animPtr;
    u32 frame;
    u32 timer;
    s32 unk30[4];
} Actor;

/* A line between two floor rectangles the player can cross. */
typedef struct
{
    s16 x, y;
    s16 length;
    u8 vertical;
    DVECTOR middle;
} Edge;

/* A floor rectangle and its neighbours. */
typedef struct Area
{
    VnmRect rect;
    u8 visited;
    u32 linkCount;
    struct Area* links[16];
    Edge* near[32]; /* lines to the links on this side */
    Edge* far[32];  /* and on the other side */
} Area;

/* State of the adventure (saved to the memory card). */
typedef struct
{
    s32 unk0[9];
    u32 state;          /* 24 */
    u32 scene;          /* 28 */
    s32 lastScene;      /* 2C */
    s32 nextScene;      /* 30: scene to change to */
    u32 cursorSprite;   /* 34 */
    DVECTOR cursor;     /* 38: position in the scene */
    u32 verb;           /* 3C: 4 = use item */
    u32 targetKind;     /* 40: what the cursor points at */
    u32 target;         /* 44 */
    DVECTOR menuPos;    /* 48: center of the verb menu */
    s32 pointedItem;    /* 4C */
    s32 item;           /* 50: selected item */
    s32 item2;          /* 54 */
    u32 background;     /* 58 */
    DVECTOR scroll;     /* 5C */
    DVECTOR scrollTarget; /* 60 */
    s32 speech[4];      /* 64 */
    u32 eventFrame;     /* 74 */
    VnmEvent* event;    /* 78 */
    VnmCommand* command; /* 7C */
    u32 commandIndex;   /* 80 */
    Actor* player;      /* 84 */
    Actor* beavis;      /* 88 */
    DVECTOR walkTarget; /* 8C: floor under the cursor */
    u32 autoEventCount; /* 90: events that run without the player */
    VnmEvent* autoEvents[8]; /* 94 */
    u8 loops[8];        /* B4: loops that are playing */
    Actor actors[256];  /* BC */
    u8 items[50];       /* 40BC */
    u8 shownItems[50];  /* 40EE */
    u8 flags[2000];     /* 4120 */
    u8 visited[52];     /* 48F0 */
    s32 time;           /* 4924 */
} GameState;

#define LIST_SPRITE(_sprite, _x, _y, _depth) \
    list[n].sprite = _sprite;                \
    list[n].x = _x;                          \
    list[n].y = _y;                          \
    list[n].depth = _depth;                  \
    list[n].brightness = brightness;         \
    n++

#define RELOCATE(p) (p) = (void*)((u32)(p) + base)

extern GameState D_80088D20;
extern VnmRect D_80061C78[128]; /* floor rectangles */
extern VnmRect D_80062078[128];
extern VnmRect D_80062478[128];
extern Area D_80062878[]; /* the floor as a graph */
extern Edge D_8006D078[];
extern Edge* D_8006DC78[];              /* lines crossed on the way to the target */
extern u32 D_8008DB58[];                /* the actors, */
extern DVECTOR D_80150B78[];            /* where they have to be */
extern VnmAnim* D_80164BF8[];           /* and with which animation */
extern u32 D_8016AF38[];                /* and its index */
extern s32 D_80150BC8[4];               /* minigames that have been played */
extern GameState D_80164DE8;            /* copy of the state, what gets saved */

/* Defined in scene.c */
extern s32 D_8006072C;
extern DVECTOR D_80045BB0[50];
extern VnmRect D_80045C78[3];
extern VnmRect D_80045C90[6];
extern s8 D_80045CC0[8][8];
extern u8 D_80045D00[12];
extern s32 D_80045D1C[13];
extern s32 D_8005F6EC;
extern u8 D_8005F6F0[8];
extern u8 D_8005F6F8[8];
extern u8 D_8005F700[4];
extern u8 D_8005F70C[8];
extern u8 D_8005F714[4];
extern u8 D_8005F718[4];

void func_80012270(u32 sound, s32 unused, s32 loop);
void func_800122EC(u32 sound);
void func_80012364(s32 top);
void func_8001239C();
s32 func_800123CC(GameState* saved);
s32 func_80012630();
s32 func_80012670(GameState* saved);
s32 func_80012960(s32 x, s32 y, s32 a, s32 b, s32 c, GameState* saved);
s32 func_80012D10(DrawSprite* list, u32* count, u8 brightness);
void func_80013388();
void func_80013538(s32 click);
void func_80013734(s32 click);
void func_80013CF4(s32 click);
s32 func_8001473C(DVECTOR unused);
Area* func_800147F8(DVECTOR pos);
s32 func_8001488C(VnmRect* a, VnmRect* b, VnmRect* out);
s32 func_800149B0(VnmRect* a, VnmRect* b, VnmRect* out);
void func_80014B78();
void func_80014D58(Actor* actor);
s32 func_80015400(DVECTOR a, DVECTOR b, Edge* edge);
s32 func_80015548(DVECTOR a, DVECTOR b);
void func_800155C0(u32 count);
void func_80015864(Area* area, u32 count);
void func_80015968(Actor* actor, DVECTOR target, s32 speed);
void func_80015BB8(Actor* actor);
void func_80015D3C(Area* area, u32 count);
s32 func_80015E18(DVECTOR target);
s32 func_80015EBC(VnmCommand* command);
void func_800161AC(Actor* actor);
void func_800162E4(Actor* actor);
void func_800163F4();
s32 func_80016484();
void func_80016978();
void func_800171C4();
void func_800172C4();
s32 func_80017394(VnmCond* conds);
s32 func_8001769C(VnmCond* conds, s32 background);
s32 func_800177F4(VnmCond* conds);
void func_80017B08(VnmEffect* effects);
void func_80017C18(VnmModule* module);
s32 func_80017DB8(s32 loops);
void func_800184EC(s32 game);
s32 func_80018568();
s32 func_8001873C();

#endif /* SCENE_H */
