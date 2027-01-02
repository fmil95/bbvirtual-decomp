#ifndef MEMCARD_H
#define MEMCARD_H

/* Saving and loading, and the main menus. */

#include "common.h"
#include "scene.h"
#include "screen.h"

#define SAVE_FILES 3
#define SAVE_BLOCKS 3
#define MAX_RETRIES 10

/* What memcard.mode is */
enum {
    MODE_NONE,
    MODE_TITLE,
    MODE_MAIN,      /* new game, load, minigames, ... */
    MODE_MINIGAMES,
    MODE_MINIGAMES2,
    MODE_PAUSE,
    MODE_LOAD,      /* from the main menu */
    MODE_LOAD_GAME, /* from the pause menu */
    MODE_SAVE
};

/* What memcard.step and memcard.message are */
enum {
    STEP_ACCEPT,
    STEP_LIST,
    STEP_LIST_WAIT,
    STEP_CHOOSE,
    STEP_CHOOSE2,
    STEP_LOAD,
    STEP_LOAD_WAIT,
    STEP_CHOOSE_SAVE,
    STEP_CREATE,
    STEP_WRITE,
    STEP_WRITE_WAIT,
    STEP_OVERWRITE,
    STEP_UNFORMATTED,
    STEP_FORMAT_START,
    STEP_FORMAT,
    MSG_15,
    MSG_FORMAT_FAILED,
    MSG_READ_FAILED,
    MSG_WRITE_FAILED,
    MSG_NO_FILES,
    MSG_20,
    MSG_FULL,
    MSG_NO_CARD,
    MSG_NOT_FORMATTED
};

/* Header of a file in the memory card */
typedef struct {
    char magic[2];
    u8 type;
    u8 blocks;
    u8 title[64]; /* Shift-JIS */
    u32 reserved[7];
    u16 clut[16];
    u8 icon[3][128];
} SaveHeader;

typedef struct {
    SaveHeader header;
    GameState state;
    u8 pad[0x4980 - sizeof(GameState)];
} SaveFile;

typedef struct {
    char name[20];
    s32 attr;
    s32 size;
    void* next;
    s32 head;
    char system[4];
} DIRENTRY;

typedef struct {
    s32 menu; /* mode to go back to */
    s16 selected;
    s32 next; /* step after the card has been accepted */
    s32 message;
    s32 step;
    s32 mode;
    u8 file;
    s32 count;                       /* files found */
    SaveHeader headers[SAVE_FILES];  /* and their headers */
    char names[SAVE_FILES][21];      /* and names */
    SaveFile save;
    DIRENTRY entry;
    s32 retries;
} MemCard;

#define SET_STEP(_step) D_8006E6C8.step = D_8006E6C8.next = D_8006E6C8.message = _step
#define SET_STEP3(_step) D_8006E6C8.next = D_8006E6C8.step = D_8006E6C8.message = _step
#define SET_STEP2(_step) D_8006E6C8.step = D_8006E6C8.message = D_8006E6C8.next = _step

extern MemCard D_8006E6C8;

/* Defined in memcard.c */
extern MenuItem D_80045D90[8];
extern MenuItem D_80045E10[8];
extern MenuItem D_80045E90[8];
extern MenuItem D_80045F10[8];
extern MenuItem D_80045F90[8];
extern MenuItem D_80046010[8];
extern MenuItem D_80046090[8];
extern MenuItem D_80046110[8];
extern MenuItem D_80046190[8];
extern MenuItem D_80046210[8];
extern MenuItem D_80046290[8];
extern MenuItem D_80046310[8];
extern MenuItem D_80046390[8];
extern MenuItem D_80046410[8];
extern MenuItem D_80046490[8];
extern MenuItem D_80046510[8];
extern MenuItem D_80046590[8];
extern MenuItem D_80046610[8];
extern MenuItem D_80046690[8];
extern MenuItem D_80046710[8];
extern MenuItem D_80046790[8];
extern MenuItem D_80046810[8];
extern MenuItem D_80046890[8];
extern Menu D_80046910;
extern Menu D_8004691C;
extern Menu D_80046928;
extern Menu D_80046934;
extern s32 D_8005F7F4;
extern s32 D_8005F7F8;

void func_8001B314();
void func_8001B378();
void func_8001B398();
void func_8001B3B8();
void func_8001B3D4();
void func_8001B438();
void func_8001B49C();
void func_8001B510();
s32 func_8001B540();
void func_8001B550();
void func_8001B728(Menu* menu, s32 item);
void func_8001B854(Menu* menu, s32 item);
void func_8001B8D0(Menu* menu, s32 item);
void func_8001B94C(Menu* menu, s32 item);
s32 func_8001B9F4(u32 result);
void func_8001BB28();
s32 func_8001BBA4();
s32 func_8001BD1C(const char* name);
s32 func_8001BD70(const char* name, void* buf);
void func_8001BDA8();
void func_8001C084();
void func_8001C184();
void func_8001C2A0();
void func_8001C35C();
void func_8001C478();
void func_8001C600();
void func_8001C694();
void func_8001C980();
void func_8001CAA8();
void func_8001CB4C();
void func_8001CC2C();
void func_8001CCA8();
void func_8001CCE4();
void func_8001CDB0();
void func_8001CE10();
u8* func_8001CE60(const u8* title);
void func_8001CEA0();
void func_8001D12C(MenuItem* items);
void func_8001D1C0();
void func_8001D368();

#endif /* MEMCARD_H */
