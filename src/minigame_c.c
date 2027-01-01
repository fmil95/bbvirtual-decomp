#include "game.h"

/*
 * The air guitar: play notes with one of three guitars, record them and play
 * them back.
 */

typedef struct {
    s32 unk0;
    u32 count;
    u32* sprites;
    u16* durations;
    s32 unk10[4];
} Anim;

typedef struct {
    s32 visible;
    s32 x, y;
    s32 unkC, unk10;
    Anim* anim;
    u32 frame;
    s32 timer;
    s32 unk20[2];
} Sprite;

typedef struct {
    s32 note;
    VnmRect rect;
} Key;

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

/* Time in units of 1/1000 s */
#define TIME (VSync(-1) * 50 / 3)

#define IN_RECT(p, r) \
    ((p)->vx >= (r)->x && (p)->vy >= (r)->y && (p)->vx < (r)->x + (r)->w && (p)->vy < (r)->y + (r)->h)

extern Anim D_80048AC4;
extern Anim D_80048B24;
extern Anim D_80048B44;
extern Anim D_80048B64;
extern Anim D_80048B84;
extern Anim D_80048BA4;
extern Anim D_80048BC4;
extern Anim D_80048BE4;
extern Anim D_80048C24;
extern Anim D_80048C44;
extern Anim D_80048C64;
extern Anim D_80048C84;
extern Anim D_80048CA4;
extern Anim D_80048CC4;
extern Anim D_80048CE4;
extern Anim D_80048D04;
extern Anim D_80048D24;
extern Anim D_80048D44;
extern Anim D_80048D64;
extern Anim D_80048D84;
extern Anim D_80048DA4;
extern Anim D_80048DC4;
extern Anim D_80048DE4;
extern Anim D_80048E04;
extern Anim D_80048E24;
extern Anim D_80048E44;
extern Anim D_80048E64;
extern Anim D_80048E84;
extern Anim D_80048EA4;
extern Anim D_80048EC4;
extern Anim D_80048EE4;
extern Anim D_80048F04;
extern Anim D_80048F24;
extern Anim D_80048F44;
extern Anim D_80048F64;
extern Anim D_80048F84;
extern s32 D_80048FDC; /* backgrounds */
extern s32 D_80048FE0;
extern Key D_80048FE8[13];
extern VnmRect D_80049084[11]; /* buttons */
extern DVECTOR D_800490DC[56]; /* positions of the sprites */
extern struct {
    s32 x, y, frame;
} D_800491BC[13]; /* pressed keys */
extern struct {
    s32 frame;
    s32 flash;
} D_80049258[13]; /* hand on the guitar for each key */
static Sprite* D_8006063C;
static u32 D_80060640; /* sprites */
static VnmRect D_80060644; /* handle of the slider */
static u16 D_8006064C;
static u16 D_80060650;
static s32 D_80060654; /* 0 = title screen, 1 = playing */
extern Song D_800739D8;

u8 D_8005FF80 = MODE_STOP;
s32 D_8005FF84 = 0;
VnmRect D_8005FF88 = { 29, 175, 261, 50 };  /* guitar's controls */
VnmRect D_8005FF90 = { 29, 178, 89, 47 };   /* keys */
s32 D_8005FF98 = 0;      /* slider is being dragged */
u8 D_8005FF9C = 255;     /* guitar */
s32 D_8005FFA0 = 0;
u8 D_8005FFA4 = 24;      /* pressed button, 11 to 23 = key */
s32 D_8005FFA8 = 0;      /* time playing started */
u32* D_8005FFAC = NULL;  /* frame of the pressed button */
VnmRect* D_8005FFB0 = NULL; /* and its rectangle */
u16 D_8005FFB4 = 0;      /* notes in the song */
u16 D_8005FFB6 = 0;      /* current note */
u16 D_8005FFB8 = 0;      /* length of the song */
u16 D_8005FFBA = 0;      /* length recorded so far */
s32 D_8005FFBC = 0;      /* time of the last note */
u16 D_8005FFC0 = 0;      /* position playing started at */
u16 D_8005FFC2 = 172;    /* x of the slider's handle */
u16 D_8005FFC4 = 0;      /* position in the song */
u8 D_8005FFC6 = NOTE_OFF; /* note being played */
s32 D_8005FFC8 = 0;
u8 D_8005FFCC = 0;       /* levels of the two meters */
u8 D_8005FFCD = 0;
u8 D_8005FFCE = 0;       /* and what they move to */
u8 D_8005FFCF = 0;
s32 D_8005FFD0 = 0;      /* title music is playing */
u32 D_8005FFD4 = 0;      /* time of the last blink */

void func_800279E8(u8 note);
void func_80027D6C(u8 note);

s32 func_80025CC8() {
    if (!func_8001A558(func_8001D390(30), D_8008DB78, sizeof(D_8008DB78))) {
        return 0;
    }
    if (!func_8001A558(func_8001D3D4(30), D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    if (!func_8001A870(D_8008DB78, D_80095378)) {
        return 0;
    }
    if (!func_8001A558(func_8001D418(30), D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    if (!func_80019C54(D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    D_8006063C = (Sprite*)&D_80150BF0;
    D_80060654 = 0;
    func_80026468();
    func_800277B0(0);
    return 1;
}

/* Set up the title screen. */
void func_80025DB8() {
    D_8006063C[0].anim = &D_80048AC4;
    D_8006063C[0].frame = 0;
    D_8006063C[0].timer = D_80048AC4.durations[0];
    D_8006063C[0].x = 160;
    D_8006063C[0].y = 120;
    D_8006063C[0].visible = 1;
    D_8006063C[1].anim = &D_80048F64;
    D_8006063C[1].frame = 0;
    D_8006063C[1].timer = D_80048F64.durations[0];
    D_8006063C[1].x = 40;
    D_8006063C[1].y = 240;
    D_8006063C[1].visible = 2;
    D_8006063C[2].anim = &D_80048F44;
    D_8006063C[2].frame = 0;
    D_8006063C[2].timer = D_80048F44.durations[0];
    D_8006063C[2].x = 280;
    D_8006063C[2].y = 240;
    D_8006063C[2].visible = 2;
    D_80060640 = 3;
}

/* Set up the guitar. */
void func_80025E6C() {
    u32 i;

    memset(D_8006063C, 0, 0x2800);
    D_8006063C[0].visible = 1;
    D_80060640 = 0;
    D_8006063C[0].anim = &D_80048AC4;
    D_8006063C[0].timer = D_80048AC4.durations[0];
    D_80060640++;
    D_8006063C[1].anim = &D_80048B24;
    D_8006063C[1].timer = D_80048B24.durations[0];
    D_80060640++;
    D_8006063C[2].anim = &D_80048B44;
    D_8006063C[2].timer = D_80048B44.durations[0];
    D_80060640++;
    D_8006063C[3].anim = &D_80048B64;
    D_8006063C[3].timer = D_80048B64.durations[0];
    D_80060640++;
    D_8006063C[4].anim = &D_80048B84;
    D_8006063C[4].timer = D_80048B84.durations[0];
    D_80060640++;
    D_8006063C[5].anim = &D_80048BC4;
    D_8006063C[5].timer = D_80048BC4.durations[0];
    D_80060640++;
    D_8006063C[6].anim = &D_80048BE4;
    D_8006063C[6].timer = D_80048BE4.durations[0];
    D_80060640++;
    D_8006063C[7].anim = &D_80048C24;
    D_8006063C[7].timer = D_80048C24.durations[0];
    D_80060640++;
    D_8006063C[8].anim = &D_80048C44;
    D_8006063C[8].timer = D_80048C44.durations[0];
    D_80060640++;
    D_8006063C[9].anim = &D_80048C64;
    D_8006063C[9].timer = D_80048C64.durations[0];
    D_80060640++;
    D_8006063C[10].anim = &D_80048C84;
    D_8006063C[10].timer = D_80048C84.durations[0];
    D_80060640++;
    D_8006063C[11].anim = &D_80048CA4;
    D_8006063C[11].timer = D_80048CA4.durations[0];
    D_80060640++;
    D_8006063C[12].anim = &D_80048CC4;
    D_8006063C[12].timer = D_80048CC4.durations[0];
    D_80060640++;
    D_8006063C[13].anim = &D_80048CE4;
    D_8006063C[13].timer = D_80048CE4.durations[0];
    D_80060640++;
    D_8006063C[14].anim = &D_80048D04;
    D_8006063C[14].timer = D_80048D04.durations[0];
    D_80060640++;
    D_8006063C[15].anim = &D_80048D24;
    D_8006063C[15].timer = D_80048D24.durations[0];
    D_80060640++;
    D_8006063C[16].anim = &D_80048D44;
    D_8006063C[16].timer = D_80048D44.durations[0];
    D_80060640++;
    D_8006063C[17].anim = &D_80048D64;
    D_8006063C[17].timer = D_80048D64.durations[0];
    D_80060640++;
    D_8006063C[18].anim = &D_80048C24;
    D_8006063C[18].timer = D_80048C24.durations[0];
    D_80060640++;
    D_8006063C[19].anim = &D_80048D84;
    D_8006063C[19].timer = D_80048D84.durations[0];
    D_80060640++;
    D_8006063C[20].anim = &D_80048DA4;
    D_8006063C[20].timer = D_80048DA4.durations[0];
    D_80060640++;
    D_8006063C[22].anim = &D_80048DC4;
    D_8006063C[22].timer = D_80048DC4.durations[0];
    D_80060640++;
    D_8006063C[23].anim = &D_80048DE4;
    D_8006063C[23].timer = D_80048DE4.durations[0];
    D_80060640++;
    D_8006063C[24].anim = &D_80048E04;
    D_8006063C[24].timer = D_80048E04.durations[0];
    D_80060640++;
    D_8006063C[25].anim = &D_80048E24;
    D_8006063C[25].timer = D_80048E24.durations[0];
    D_80060640++;
    D_8006063C[26].anim = &D_80048E44;
    D_8006063C[26].timer = D_80048E44.durations[0];
    D_80060640++;
    D_8006063C[27].anim = &D_80048E64;
    D_8006063C[27].timer = D_80048E64.durations[0];
    D_80060640++;
    D_8006063C[28].anim = &D_80048E84;
    D_8006063C[28].timer = D_80048E84.durations[0];
    D_80060640++;
    D_8006063C[29].anim = &D_80048EA4;
    D_8006063C[29].timer = D_80048EA4.durations[0];
    D_80060640++;
    D_8006063C[30].anim = &D_80048EC4;
    D_8006063C[30].timer = D_80048EC4.durations[0];
    D_80060640++;
    D_8006063C[31].anim = &D_80048EE4;
    D_8006063C[31].timer = D_80048EE4.durations[0];
    D_80060640++;
    D_8006063C[32].anim = &D_80048F04;
    D_8006063C[32].timer = D_80048F04.durations[0];
    D_80060640++;
    D_8006063C[33].anim = &D_80048F24;
    D_8006063C[33].timer = D_80048F24.durations[0];
    D_80060640++;
    D_8006063C[21].anim = &D_80048F84;
    D_8006063C[21].timer = D_80048F84.durations[0];
    D_80060640++;
    for (i = 34; i < 56; i++) {
        D_8006063C[i].anim = &D_80048BA4;
        D_8006063C[i].timer = D_80048BA4.durations[0];
        D_80060640++;
    }
    for (i = 1; i < 34; i++) {
        D_8006063C[i].x = D_800490DC[i].vx;
        D_8006063C[i].y = D_800490DC[i].vy;
    }
    D_8006063C[19].visible = 1;
    D_8006063C[19].frame = D_8005FFA0;
    D_8006063C[4].visible = 1;
    D_8006063C[24].visible = 1;
    D_8006063C[24].frame = 3;
    D_8006063C[25].visible = 1;
    D_8006063C[25].frame = 3;
    D_8006063C[29].visible = 1;
    D_8006063C[29].frame = 3;
    D_8006063C[30].visible = 1;
    D_8006063C[30].frame = 3;
    D_8006063C[26].visible = 1;
    D_8006063C[31].visible = 1;
    D_8006063C[32].visible = 0;
    D_8006063C[33].visible = 0;
    D_8006063C[21].visible = 1;
    D_800739D8.magic = 0x47524941;
    D_800739D8.notes[0].note = NOTE_END;
    func_80027728();
    func_800277B0(0);
}

void func_80026468() {
    switch (D_80060654) {
        case 0:
            func_80025DB8();
            break;
        case 1:
            func_80025E6C();
            break;
    }
}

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

/* Run a frame of the game. */
s32 func_800264B4(s32 x, s32 y, s32 buttons) {
    DVECTOR pos;
    u32 now;
    s32 step;
    s32 i;
    s32 note;
    u16 position;
    s32 blink;
    u8 guitar;
    Sprite* sprite;

    now = TIME;
    if (D_8005FF80 == MODE_PLAY) {
        if (now - D_8005FFBC >= D_800739D8.notes[D_8005FFB6].time) {
            func_80027D6C(D_800739D8.notes[D_8005FFB6].note);
            if (D_8005FFB6 < D_8005FFB4 && D_800739D8.notes[++D_8005FFB6].note != NOTE_END) {
                func_800279E8(D_800739D8.notes[D_8005FFB6].note);
            } else {
                func_80027728();
            }
        }
    }
    MOVE_LEVEL(D_8005FFCC, D_8005FFCE)
    MOVE_LEVEL(D_8005FFCD, D_8005FFCF)
    if (D_8005FFC8 && (u32)(TIME - D_8005FFBC) >= 1000) {
        func_80028080();
    }
    D_80060650 = x;
    D_8006063C[0].x = x;
    D_8006063C[0].y = y;
    pos.vx = x;
    pos.vy = y;
    if (D_80060650 < 172) {
        D_80060650 = 172;
    } else if (D_80060650 > 272) {
        D_80060650 = 272;
    }
    if (buttons & 1) {
    press:
        func_80027818();
        D_8006063C[0].frame = 1;
        if (IN_RECT(&pos, &D_8005FF88)) {
            if (D_8005FF80 != MODE_PLAY && IN_RECT(&pos, &D_8005FF90)) {
                for (i = 0; i < 13; i++) {
                    if (IN_RECT(&pos, &D_80048FE8[i].rect)) {
                        note = D_80048FE8[i].note;
                        D_8005FFB0 = &D_80048FE8[i].rect;
                        D_8006063C[8].visible = 1;
                        D_8006063C[8].x = D_800491BC[note].x;
                        D_8006063C[8].y = D_800491BC[note].y;
                        D_8006063C[8].frame = D_800491BC[note].frame;
                        D_8005FFA4 = note + 11;
                        func_800279E8(note);
                        break;
                    }
                }
            } else if (D_8005FF80 != MODE_PLAY && IN_RECT(&pos, &D_80060644)) {
                D_8005FF98 = 1;
            } else {
                for (i = 0; i < 11; i++) {
                    if (IN_RECT(&pos, &D_80049084[i])) {
                        D_8005FFA4 = i;
                        D_8005FFB0 = &D_80049084[i];
                        switch (i) {
                            case 0:
                                guitar = 0;
                                goto select;
                            case 1:
                                guitar = 1;
                                goto select;
                            case 2:
                                guitar = 2;
                            select:
                                if (D_8005FF80 == MODE_STOP) {
                                    func_800277B0(guitar);
                                    sprite = &D_8006063C[guitar + 15];
D_8005FFAC = &sprite->frame;
                                    sprite->frame = 0;
                                }
                                break;
                            case 4:
                                func_80027728();
                                D_8005FFAC = &D_8006063C[12].frame;
                                D_8006063C[12].frame = 0;
                                break;
                            case 5:
                                if (D_8005FF80 == MODE_STOP) {
                                    func_80027574();
                                    D_8005FFAC = &D_8006063C[9].frame;
                                    D_8006063C[9].frame = 0;
                                }
                                break;
                            case 8:
                                if (D_8005FF80 == MODE_STOP) {
                                    func_80027624();
                                    D_8005FFAC = &D_8006063C[10].frame;
                                    D_8006063C[10].frame = 0;
                                }
                                break;
                            case 9:
                                if (D_8005FF80 == MODE_STOP) {
                                    func_8002764C();
                                    D_8005FFAC = &D_8006063C[11].frame;
                                    D_8006063C[11].frame = 0;
                                }
                                break;
                            case 6:
                                if (D_8005FF80 == MODE_STOP) {
                                    D_8005FFB6 = 0;
                                    D_8006063C[13].visible = 1;
                                    goto moved;
                                }
                                break;
                            case 7:
                                if (D_8005FF80 == MODE_STOP) {
                                    D_8005FFB6 = D_8005FFB4;
                                    D_8006063C[14].visible = 1;
                                    goto moved;
                                }
                                break;
                            case 3:
                                if (D_8005FF80 == MODE_STOP) {
                                    if (D_8005FFB6 != 0) {
                                        D_8005FFB6--;
                                    }
                                    D_8006063C[1].visible = 1;
                                    goto moved;
                                }
                                break;
                            case 10:
                                if (D_8005FF80 == MODE_STOP) {
                                    if (D_8005FFB6 < D_8005FFB4) {
                                        D_8005FFB6++;
                                    }
                                    D_8006063C[2].visible = 1;
                                    goto moved;
                                }
                                break;
                        }
                        break;
                    }
                }
            }
        }
    } else if (buttons & 0x8000) {
        if (!D_8005FF98) {
            if (IN_RECT(&pos, D_8005FFB0)) {
                if (D_8005FFA4 == 3) {
                    if (D_8005FFB6 != 0) {
                        D_8005FFB6--;
                        goto moved;
                    }
                } else if (D_8005FFA4 == 10) {
                    if (D_8005FFB6 < D_8005FFB4) {
                        D_8005FFB6++;
                    moved:
                        func_80027910();
                    }
                }
            } else {
                goto press;
            }
        }
    } else {
        func_80027818();
    }
    if (D_8005FF80 != MODE_STOP) {
        D_8005FFC4 = D_8005FFC0 + (now - D_8005FFA8);
        if (D_8005FFC4 > D_8005FFBA && D_8005FF80 != MODE_PLAY) {
            if (D_8005FFC4 < SONG_LENGTH) {
                D_8005FFBA = D_8005FFC4;
            } else {
                D_8005FFBA = D_8005FFC4 = SONG_LENGTH;
                func_80027728();
            }
        }
    }
    if (D_8005FFD4 + 1000 < now) {
        D_8005FFD4 = now;
    }
    blink = now > D_8005FFD4 + 500;
    switch (D_8005FF80) {
        case MODE_PLAY:
            if (D_8005FFA4 != 5) {
                D_8006063C[9].visible = blink;
                D_8006063C[9].frame = 1;
            } else {
                D_8006063C[9].visible = 1;
                D_8006063C[9].frame = 0;
            }
            break;
        case MODE_RECORD:
            if (D_8005FFA4 != 8) {
                D_8006063C[10].visible = blink;
                D_8006063C[10].frame = 1;
            } else {
                D_8006063C[10].visible = 1;
                D_8006063C[10].frame = 0;
            }
            break;
        case MODE_OVERDUB:
            if (D_8005FFA4 != 9) {
                D_8006063C[11].visible = blink;
                D_8006063C[11].frame = 1;
            } else {
                D_8006063C[11].visible = 1;
                D_8006063C[11].frame = 0;
            }
            break;
    }
    func_80027FF0();
    return 1;
}

/* Run a frame of the title screen. */
s32 func_80026EC4(s32 x, s32 y, s32 buttons) {
    u32 i;

    if (buttons & 1) {
        func_8001A97C(0);
        D_8005FFD0 = 0;
        D_80060654 = 1;
        func_800193FC();
        func_80026468();
        D_8005F6C8 = 0;
        return 1;
    }
    if (!D_8005FFD0) {
        D_8005FFD0 = 1;
        func_8001AA3C(0, 1);
    }
    D_8006063C[0].x = x;
    D_8006063C[0].y = y;
    for (i = 1; i < D_80060640; i++) {
        if (D_8006063C[i].visible) {
            D_8006063C[i].timer--;
            if (D_8006063C[i].timer == 0) {
                D_8006063C[i].frame++;
                if (D_8006063C[i].frame >= D_8006063C[i].anim->count) {
                    D_8006063C[i].frame = 0;
                    D_8006063C[i].timer = D_8006063C[i].anim->durations[0];
                } else {
                    D_8006063C[i].timer = D_8006063C[i].anim->durations[D_8006063C[i].frame];
                }
            }
        }
    }
    return 1;
}

s32 func_80027008(s32 x, s32 y, s32 buttons) {
    s32 r;

    switch (D_80060654) {
        case 0:
            r = func_80026EC4(x, y, buttons);
            break;
        case 1:
            r = func_800264B4(x, y, buttons);
            break;
    }
    return r;
}

/* Add the sprites of the game to a list. */
s32 func_80027058(DrawSprite* list, u32* count) {
    s32 n;
    u32 i;
    s32 j;
    s32 color;
    u16 x;

    memset(list, 0, 256 * sizeof(DrawSprite));
    n = 0;
    for (i = 0; i < 256; i++) {
        if (D_8006063C[i].visible) {
            list[n].sprite = D_8006063C[i].anim->sprites[D_8006063C[i].frame];
            list[n].x = D_8006063C[i].x;
            list[n].y = D_8006063C[i].y;
            list[n].depth = 255 - i;
            list[n].brightness = 128;
            n++;
        }
    }
    list[n].sprite = D_8006063C[3].anim->sprites[0];
    if (D_8005FF98) {
        D_8005FFC2 = D_80060650;
    } else if (D_8005FFB8 != 0) {
        D_8005FFC2 = (u32)(D_8005FFC4 * 100) / D_8005FFB8 + 172;
    } else {
        D_8005FFC2 = 172;
    }
    x = D_8005FFC2;
    if (x > 272) {
        x = 272;
    }
    D_80060644.x = x;
    D_80060644.y = 194;
    D_80060644.w = 6;
    D_80060644.h = 10;
    D_8005FFC2 = x;
    list[n].x = x;
    list[n].y = 194;
    list[n].depth = 254;
    list[n].brightness = 128;
    n++;
    if (D_8005FF80 != MODE_STOP) {
        for (j = 34; j < D_8005FFCC + 34; j++) {
            if (j < 39) {
                color = 0;
            } else if (j < 41) {
                color = 1;
            } else if (j < 43) {
                color = 2;
            } else {
                color = 3;
            }
            list[n].sprite = D_8006063C[j].anim->sprites[color];
            list[n].x = D_800490DC[j].vx;
            list[n].y = D_800490DC[j].vy;
            list[n].depth = 254;
            list[n].brightness = 128;
            n++;
        }
        for (j = 45; j < D_8005FFCD + 45; j++) {
            if (j < 50) {
                color = 0;
            } else if (j < 52) {
                color = 1;
            } else if (j < 54) {
                color = 2;
            } else {
                color = 3;
            }
            list[n].sprite = D_8006063C[j].anim->sprites[color];
            list[n].x = D_800490DC[j].vx;
            list[n].y = D_800490DC[j].vy;
            list[n].depth = 254;
            list[n].brightness = 128;
            n++;
        }
    }
    if (D_80048FDC != 0) {
        list[n].sprite = D_80048FDC;
        list[n].x = 0;
        list[n].y = 0;
        list[n].depth = 0;
        list[n].brightness = 128;
        n++;
    }
    *count = n;
    return 1;
}

/* Add the sprites of the title screen to a list. */
s32 func_800273FC(DrawSprite* list, u32* count) {
    u32 i;
    s32 n;

    n = 0;
    list[n].sprite = D_8006063C[0].anim->sprites[0];
    list[n].x = D_8006063C[0].x;
    list[n].y = D_8006063C[0].y;
    list[n].depth = 2000;
    list[n].brightness = 128;
    n++;
    for (i = 1; i < D_80060640; i++) {
        if (D_8006063C[i].visible) {
            list[n].sprite = D_8006063C[i].anim->sprites[D_8006063C[i].frame];
            list[n].x = D_8006063C[i].x;
            list[n].y = D_8006063C[i].y;
            list[n].depth = D_8006063C[i].y + 16;
            list[n].brightness = 128;
            n++;
        }
    }
    if (D_80048FE0 != 0) {
        list[n].sprite = D_80048FE0;
        list[n].x = 0;
        list[n].y = 0;
        list[n].depth = 0;
        list[n].brightness = 128;
        n++;
    }
    *count = n;
    return 1;
}

s32 func_80027528(DrawSprite* list, u32* count) {
    switch (D_80060654) {
        case 0:
            func_800273FC(list, count);
            break;
        case 1:
            func_80027058(list, count);
            break;
    }
    return 1;
}

/* Play the song. */
void func_80027574() {
    if (D_800739D8.notes[D_8005FFB6].note != NOTE_END) {
        D_8005FF80 = MODE_PLAY;
        D_8006063C[5].visible = 1;
        D_8006063C[6].visible = 0;
        D_8006063C[12].visible = 0;
        D_8005FFA8 = TIME;
        D_8005FFC0 = D_8005FFC4;
        func_800279E8(D_800739D8.notes[D_8005FFB6].note);
    }
}

void func_80027624() {
    D_8005FF80 = MODE_RECORD;
    func_80027674();
}

void func_8002764C() {
    D_8005FF80 = MODE_OVERDUB;
    func_80027674();
}

/* Start recording. */
void func_80027674() {
    D_8006063C[5].visible = 1;
    D_8006063C[6].visible = 0;
    D_8006063C[12].visible = 0;
    D_8005FFBC = D_8005FFA8 = TIME;
    D_8005FFBA = D_8005FFC0 = D_8005FFC4;
    D_8005FFB4 = D_8005FFB6;
    D_8005FFB8 = SONG_LENGTH;
    D_800739D8.notes[D_8005FFB6].note = NOTE_OFF;
    D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 0;
    D_8005FF84 = 1;
}

/* Stop. */
void func_80027728() {
    func_80027D6C(D_8005FFC6);
    if (D_8005FF80 == MODE_RECORD || D_8005FF80 == MODE_OVERDUB) {
        D_8005FFB8 = D_8005FFBA;
        D_800739D8.notes[D_8005FFB4].note = NOTE_END;
    }
    D_8005FF80 = MODE_STOP;
    D_8006063C[5].visible = 0;
    D_8006063C[6].visible = 1;
    D_8006063C[12].visible = 1;
    D_8006063C[12].frame = 1;
    D_8006063C[9].visible = 0;
    D_8006063C[10].visible = 0;
    D_8006063C[11].visible = 0;
    func_80028080();
}

/* Choose a guitar. */
void func_800277B0(u8 guitar) {
    func_80028080();
    if (guitar != 255) {
        D_8005FF9C = guitar;
        D_8006063C[15].visible = D_8006063C[16].visible = D_8006063C[17].visible = 0;
        D_8006063C[guitar + 15].visible = 1;
        D_8006063C[guitar + 15].frame = 1;
        D_8006063C[4].frame = guitar;
    }
}

/* Release the pressed button. */
void func_80027818() {
    if (D_8005FF98) {
        D_8005FF98 = 0;
        D_8005FFC4 = (D_8005FFC2 - 172) * D_8005FFB8 / 100;
        func_80027958();
    } else {
        switch (D_8005FFA4) {
            case 3:
                D_8006063C[1].visible = 0;
                break;
            case 6:
                D_8006063C[13].visible = 0;
                break;
            case 7:
                D_8006063C[14].visible = 0;
                break;
            case 0:
            case 1:
            case 2:
            case 4:
            case 5:
            case 8:
            case 9:
                *D_8005FFAC = 1;
                break;
            case 10:
                D_8006063C[2].visible = 0;
                break;
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
                func_80027D6C(D_8005FFA4 - 11);
                break;
        }
    }
    D_8005FFA4 = 24;
    D_8005FFB0 = NULL;
    D_8006063C[0].frame = 0;
}

/* Position of the current note. */
void func_80027910() {
    s32 i;

    D_8005FFC4 = 0;
    for (i = 0; i < D_8005FFB6; i++) {
        D_8005FFC4 += D_800739D8.notes[i].time;
    }
}

/* Move to the note at the current position. */
void func_80027958() {
    u16 time = 0;

    D_8005FFB6 = 0;
    while (1) {
        if (D_8005FFC4 < D_800739D8.notes[D_8005FFB6].time + time) {
            break;
        }
        time += D_800739D8.notes[D_8005FFB6].time;
        if (D_8005FFB6 >= D_8005FFB4) {
            break;
        }
        D_8005FFB6++;
    }
    D_8005FFC4 = time;
}

/* Sound of a note. */
s32 func_800279BC(u8 guitar, u8 note) {
    s32 g = (2 - guitar) * 13; s32 n = note + 1; return g + n;
}

/* Start a note. */
void func_800279E8(u8 note) {
    if (D_8005FFC6 != NOTE_OFF) {
        if (D_8005FFC6 == note) {
            return;
        }
        func_80027D6C(D_8005FFC6);
    }
    if (note != NOTE_OFF) {
        func_8001AA3C(func_800279BC(D_8005FF9C, note), 0);
        D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 10;
        if (D_8005FFA0) {
            D_8006063C[20].visible = 1;
            D_8006063C[20].frame = note;
        } else {
            D_8006063C[7].visible = 1;
            D_8006063C[7].frame = D_80049258[note].frame;
            if (D_80049258[note].flash) {
                D_8006063C[18].visible = 1;
                D_8006063C[18].frame = 7;
            }
        }
    } else {
        D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 0;
    }
    D_8005FFC6 = note;
    if (D_8005FF80 == MODE_RECORD || D_8005FF80 == MODE_OVERDUB) {
        D_8006064C = TIME - D_8005FFBC;
        D_800739D8.notes[D_8005FFB4].time = D_8006064C;
        if (D_8005FFB4 < 2048) {
            D_8005FFB4++;
        }
        D_800739D8.notes[D_8005FFB4].note = note;
    }
    D_8005FFBC = TIME;
    if (note != NOTE_OFF) {
        D_8005FFC8 = 0;
        switch (D_8005FF9C) {
            case 0:
                D_8006063C[23].visible = 1;
                D_8006063C[26].visible = 0;
                D_8006063C[23].frame = 0;
                D_8006063C[23].timer = D_80048DE4.durations[0];
                D_8006063C[24].frame = 0;
                D_8006063C[24].timer = D_80048E04.durations[0];
                D_8006063C[25].frame = 0;
                D_8006063C[25].timer = D_80048E24.durations[0];
                D_8006063C[28].visible = 1;
                D_8006063C[31].visible = 0;
                D_8006063C[28].frame = 0;
                D_8006063C[28].timer = D_80048E84.durations[0];
                D_8006063C[29].frame = 0;
                D_8006063C[29].timer = D_80048EA4.durations[0];
                D_8006063C[30].frame = 0;
                D_8006063C[30].timer = D_80048EC4.durations[0];
                break;
            case 1:
                D_8006063C[27].visible = 1;
                D_8006063C[31].visible = 0;
                D_8006063C[27].frame = 0;
                D_8006063C[27].timer = D_80048E64.durations[0];
                D_8006063C[29].frame = 0;
                D_8006063C[29].timer = D_80048EA4.durations[0];
                D_8006063C[30].frame = 0;
                D_8006063C[30].timer = D_80048EC4.durations[0];
                break;
            case 2:
                D_8006063C[22].visible = 1;
                D_8006063C[26].visible = 0;
                D_8006063C[22].frame = 0;
                D_8006063C[22].timer = D_80048DC4.durations[0];
                D_8006063C[24].frame = 0;
                D_8006063C[24].timer = D_80048E04.durations[0];
                D_8006063C[25].frame = 0;
                D_8006063C[25].timer = D_80048E24.durations[0];
                break;
        }
    }
}

/* End a note. */
void func_80027D6C(u8 note) {
    if (note == D_8005FFC6) {
        if (note != NOTE_OFF) {
            func_8001A97C(func_800279BC(D_8005FF9C, note));
        }
        D_8005FFCC = D_8005FFCE = D_8005FFCD = D_8005FFCF = 0;
        D_8005FFC6 = NOTE_OFF;
        D_8006063C[18].visible = 0;
        D_8006063C[20].visible = 0;
        D_8006063C[7].visible = 0;
        D_8006063C[8].visible = 0;
        D_8006064C = TIME - D_8005FFBC;
        if (D_8005FF80 == MODE_RECORD || D_8005FF80 == MODE_OVERDUB) {
            if (D_8005FFBA + D_8006064C > SONG_LENGTH) {
                D_8006064C = SONG_LENGTH - D_8005FFBA;
            }
            D_800739D8.notes[D_8005FFB4].time = D_8006064C;
            if (D_8005FFB4 < 2048) {
                D_8005FFB4++;
            }
            D_800739D8.notes[D_8005FFB4].note = NOTE_OFF;
            D_8005FFBC = TIME;
        }
        if (note != NOTE_OFF) {
            if (D_8005FF80 == MODE_STOP) {
                D_8005FFC8 = 1;
                D_8005FFBC = TIME;
            }
            switch (D_8005FF9C) {
                case 0:
                    D_8006063C[23].frame = 3;
                    D_8006063C[23].timer = -1;
                    D_8006063C[24].frame = 3;
                    D_8006063C[24].timer = -1;
                    D_8006063C[25].frame = 3;
                    D_8006063C[25].timer = -1;
                    D_8006063C[28].frame = 3;
                    D_8006063C[28].timer = -1;
                    D_8006063C[29].frame = 3;
                    D_8006063C[29].timer = -1;
                    D_8006063C[30].frame = 3;
                    D_8006063C[30].timer = -1;
                    break;
                case 1:
                    D_8006063C[27].frame = 3;
                    D_8006063C[27].timer = -1;
                    D_8006063C[29].frame = 3;
                    D_8006063C[29].timer = -1;
                    D_8006063C[30].frame = 3;
                    D_8006063C[30].timer = -1;
                    break;
                case 2:
                    D_8006063C[22].frame = D_8005FF9C;
                    D_8006063C[22].timer = -1;
                    D_8006063C[24].frame = 3;
                    D_8006063C[24].timer = -1;
                    D_8006063C[25].frame = 3;
                    D_8006063C[25].timer = -1;
                    break;
            }
        }
    }
}

/* Animate the audience. */
void func_80027FF0() {
    s32 i;

    for (i = 22; i < 32; i++) {
        if (D_8006063C[i].visible) {
            D_8006063C[i].timer--;
            if (D_8006063C[i].timer == 0) {
                if (D_8006063C[i].frame < D_8006063C[i].anim->count - 1) {
                    D_8006063C[i].frame++;
                    D_8006063C[i].timer = D_8006063C[i].anim->durations[D_8006063C[i].frame];
                } else {
                    D_8006063C[i].timer = -1;
                }
            }
        }
    }
}

void func_80028080() {
    D_8005FFC8 = 0;
    D_8006063C[23].visible = 0;
    D_8006063C[22].visible = 0;
    D_8006063C[26].visible = 1;
    D_8006063C[24].frame = 0;
    D_8006063C[24].timer = -1;
    D_8006063C[25].frame = 0;
    D_8006063C[25].timer = -1;
    D_8006063C[28].visible = 0;
    D_8006063C[27].visible = 0;
    D_8006063C[31].visible = 1;
    D_8006063C[29].frame = 0;
    D_8006063C[29].timer = -1;
    D_8006063C[30].frame = 0;
    D_8006063C[30].timer = -1;
}

s32 func_800280CC(s32 first) {
    DVECTOR pos;
    s32 x, y;
    u32 frames;
    s32 quit;
    s32 buttons;
    s32 now;

    D_8005F6C8 = 0;
    quit = 0;
    if (!func_80025CC8()) {
        return 0;
    }
    do {
        D_8005F6D4 = 0;
        func_80018998();
        func_800193C4(&pos);
        x = pos.vx;
        y = pos.vy;
        if (D_8005F6C8 == 0) {
            D_8005F6C8 = TIME;
            frames = 1;
        } else {
            now = TIME;
            frames = (u32)(now - D_8005F6C8) * 3 / 50;
            D_8005F6C8 = now - (now - D_8005F6C8 - frames * 50 / 3);
        }
        if (frames != 0) {
            if (D_80060654 == 1 && (func_800199D8() & 1)) {
                quit = 1;
            }
            buttons = func_80019908();
            while (!quit && frames != 0) {
                quit = !func_80027008(x, y, buttons);
                buttons &= ~1;
                frames--;
            }
            if (!quit) {
                if (!func_80027528(D_8005F6D0, &D_8005F6D4)) {
                    break;
                }
                quit = !func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378);
                if (!quit) {
                    func_8001A4B4();
                }
            }
        }
    } while (!quit);
    func_800193FC();
    func_80025CA0();
    func_8001A50C();
    return 1;
}

/* Wait until a sound has ended. */
s32 func_80028320(s32 sound) {
    return func_8001A930(sound - 1);
}

s32 func_80028340(s32* sounds, u32 count) {
    u32 i;
    s32 r = 0;

    for (i = 0; !r && i < count; i++) {
        r = func_80028320(sounds[i]);
    }
    return r;
}

void func_800283AC(s32 sound, s32 unused, s32 loop) {
    func_8001AA3C(sound - 1, loop);
}

void func_800283D0(s32 sound) {
    func_8001A97C(sound - 1);
}
