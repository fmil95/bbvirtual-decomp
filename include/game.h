#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "psyq.h"
#include "vnm.h"

/* Entry of the list of sprites drawn each frame (func_8001A014). */
typedef struct {
    s32 sprite;
    s32 x, y;
    s32 depth; /* larger is drawn first */
    u8 brightness;
} DrawSprite;

/* A frame buffer. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} DrawBuffer;

/* Menus; item 0 is the title. */
typedef struct {
    u16 x, y;
    u16 sprite;
    s32 enabled;
    s32 visible;
} MenuItem;

typedef struct {
    s32 count; /* not counting the title */
    MenuItem* items;
    void (*draw)();
} Menu;

typedef struct {
    Menu* menu;
    void (*select)(Menu* menu, s32 item);
    s32 selected;
} MenuState;

/* Area the cursor can move in. */
typedef struct {
    s16 x, y;
    u16 w, h;
} Bounds;

/* Buffers scenes are loaded into. */
extern u8 D_8007E778[0xA000];  /* XALIST.BIN */
extern u8 D_8008DB78[0x7800];  /* SNDnnnn.VH */
extern u8 D_80095378[0xBB800]; /* SNDnnnn.VB, then SPRTnnnn.PST, or the movie buffers */
extern VnmModule D_80150BF0;   /* GAMEnnnn.BIN */

/* An object of the scene. */
typedef struct {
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
typedef struct {
    s16 x, y;
    s16 length;
    u8 vertical;
    DVECTOR middle;
} Edge;

/* A floor rectangle and its neighbours. */
typedef struct Area {
    VnmRect rect;
    u8 visited;
    u32 linkCount;
    struct Area* links[16];
    Edge* near[32]; /* lines to the links on this side */
    Edge* far[32];  /* and on the other side */
} Area;

/* State of the adventure (saved to the memory card). */
typedef struct {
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

extern GameState D_80088D20;
extern GameState* D_80060734; /* game that was loaded */

extern s32 D_8005F6C8;
extern DrawSprite* D_8005F6D0;
extern u32 D_8005F6D4;
extern DrawBuffer* D_8005F71C;

/* main.c */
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

/* scene.c */
s32 func_800123CC(GameState* saved);
s32 func_80012630();
void func_80017C18(VnmModule* module);
s32 func_8001873C();

/* screen.c */
void func_80018774(s32 x0, s32 y0, s32 x1, s32 y1, s32 w, s32 h);
void func_80018958(u8 r, u8 g, u8 b);
void func_80018998();
void func_80018A64(RECT* rect);

/* pad.c */
s32 func_800192BC();
void func_800192EC(Bounds bounds);
void func_80019350(DVECTOR pos);
void func_800193C4(DVECTOR* pos);
void func_800193D8(DVECTOR speed);
void func_800193FC();
void func_8001942C();
void func_80019438();
void func_80019448();
s32 func_80019908();
s32 func_800199A4();
s32 func_800199D8();
s32 func_80019B10();
s32 func_80019B44();

/* pst.c */
s32 func_80019C54(void* module, s32 size);
s32 func_8001A014(DrawSprite* list, u32 count, void* module);
void func_8001A4B4();
void func_8001A4DC();
void func_8001A50C();
u32* func_8001A558(char* name, u32* buf, u32 size);

/* sound.c */
s32 func_8001A7AC();
s32 func_8001A870(u8* vh, u8* vb);
void func_8001A8E8();
s32 func_8001A930(s32 sound);
void func_8001A97C(s32 sound);
void func_8001A9F4();
void func_8001AA3C(s32 sound, s32 loop);
void func_8001AB10();
s32 func_8001AC9C(void* list);
void func_8001AD48();
void func_8001AD84();
void func_8001ADC0();

/* xa.c */
s32 func_8001ADF4(u8* buf, u32 size);
void func_8001AE48();
void func_8001AE50(u32 movie);

/* files.c, screen.c */
void func_8001D73C(s32 time);
void func_80018D30();
void func_80018E70(Menu* menu, void (*select)(Menu* menu, s32 item));
void func_80018F4C();
void func_80019174();
void func_80019184();

/* memcard.c */
void func_8001B3B8();
void func_8001B3D4();
void func_8001B550();
void func_8001D368();

/* files.c */
char* func_8001D390(s32 scene);
char* func_8001D3D4(s32 scene);
char* func_8001D418(s32 scene);
char* func_8001D45C(s32 scene);
char* func_8001D4A0(s32 movie);
char* func_8001D4E0();
char* func_8001D51C(s32 num);
s32 func_8001D770();
s32 func_8001D800(s32 sound);

/* random.c */
void func_8002BE34(u16 seed);
u16 func_8002BE40(u16 range);

#endif /* GAME_H */
