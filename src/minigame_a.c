#include "minigame.h"

/*
 * The tennis game: shoot balls at the players.
 */

/* Sprite.kind */
#define KIND_NONE 0
#define KIND_CURSOR 1
#define KIND_BALL 2
#define KIND_BONUS 3 /* gives faster shooting */
#define KIND_WALKER 4
#define KIND_BACK 5
#define KIND_FRONT 6
#define KIND_RETURN 7 /* ball shot back */
#define KIND_BUTTON 2 /* on the title screen */

typedef struct {
    s32 kind;
    s32 x, y;
    s32 unkC[2];
    Anim* anim;
    u32 frame;
    s32 timer;
    u32 state;
    u16 unk24;
    s16 wait;
    f32 dx, dy;
    f32 fx, fy;
    s32 targetX, targetY;
    s32 steps; /* until the next stage */
    s32 stage;
    s32 right; /* faces right */
} Sprite;

/* The screens; they differ from the other games. */
#define SCREEN_OVER_A 2

extern Anim D_8004721C; /* bonus */
extern Anim D_8004723C;
extern Anim D_8004725C;
extern Anim D_8004727C;
extern Anim D_8004729C;
extern Anim D_800472BC; /* cursor */
extern Anim D_800472DC; /* ball */
extern Anim D_800472FC; /* life */
extern Anim D_8004731C;
extern Anim D_8004733C;
extern Anim D_8004735C;
extern Anim D_8004737C; /* players */
extern Anim D_8004739C;
extern Anim D_8004747C; /* faster shooting */
extern Anim D_8004749C; /* digits */
extern Anim D_800474BC;
extern Anim D_800474DC;
extern Anim D_800474FC;
extern Anim D_8004751C; /* title screen */
extern Anim D_8004753C;
extern Anim D_8004755C;
extern Scenery D_8004757C;
extern s32 D_800475C0[14]; /* position in each frame of the players in front */
extern s32 D_800475F8[14];
extern Anim* D_80047630[3]; /* players in front, facing right */
extern Anim* D_8004763C[3]; /* and left */
extern s32 D_80047668[6]; /* sounds */
extern s32 D_80047680[5];
extern s32 D_80047694[];
extern u8 D_80048684[28]; /* sound of each voice, of the spitting game */
extern s32 D_8005FC08[2];

static Sprite* D_8006053C;
static u32 D_80060540; /* sprites */
static s32 D_80060544;
static s32 D_80060548; /* game over */
static u32 D_8006054C; /* lives */
static s32 D_80060550; /* balls in the air */
static s32 D_80060554; /* and how many can be */
static s32 D_80060558; /* times until the next sprites */
static s32 D_8006055C;
static s32 D_80060560;
static s32 D_80060564;
static s32 D_80060568; /* how much sooner they come */
static s32 D_8006056C;
static u32 D_80060570; /* score */
static u32 D_80060574; /* high score */
static s32 D_80060578; /* time between shots */
static s32 D_8006057C; /* until the next one */
static s32 D_80060580; /* shots left of faster shooting */
static s32 D_80060584;
static s32 D_80060588;
static s32 D_8006058C; /* game over sound is playing */
static s32 D_80060590; /* start sound was played */
static s32 D_80060594; /* time until the game over screen closes */
u32 D_80060724; /* screen */

s32 func_8002168C();
void func_800216DC();
s32 func_8002170C(s32* i);
void func_80020EA4(s32 x, s32 y, u32 frame);

/* Set up the game. */
void func_8001D864() {
    u32 i;

    D_8006053C[0].anim = &D_800472BC;
    D_8006053C[0].frame = 0;
    D_8006053C[0].timer = D_800472BC.durations[0];
    D_8006053C[0].state = 0;
    D_8006053C[0].x = 160;
    D_8006053C[0].y = 100;
    D_8006053C[0].kind = KIND_CURSOR;
    for (i = 1; i < 256; i++) {
        D_8006053C[i].kind = KIND_NONE;
    }
    D_80060540 = 1;
}

/* Set up the title screen. */
void func_8001D8D0() {
    D_8006053C[0].anim = &D_8004751C;
    D_8006053C[0].frame = 0;
    D_8006053C[0].timer = D_8004751C.durations[0];
    D_8006053C[0].x = 160;
    D_8006053C[0].y = 100;
    D_8006053C[0].kind = KIND_CURSOR;
    D_8006053C[1].anim = &D_8004753C;
    D_8006053C[1].frame = 0;
    D_8006053C[1].timer = D_8004753C.durations[0];
    D_8006053C[1].x = 40;
    D_8006053C[1].y = 240;
    D_8006053C[1].kind = KIND_BUTTON;
    D_8006053C[2].anim = &D_8004755C;
    D_8006053C[2].frame = 0;
    D_8006053C[2].timer = D_8004755C.durations[0];
    D_8006053C[2].x = 280;
    D_8006053C[2].y = 240;
    D_8006053C[2].kind = KIND_BUTTON;
    D_80060540 = 3;
}

void func_8001D984() {
    D_80060540 = 0;
}

/* Set up the sprites of the screen. */
void func_8001D990() {
    switch (D_80060724) {
        case SCREEN_TITLE:
            func_8001D8D0();
            break;
        case SCREEN_PLAY:
            func_8001D864();
            break;
        case SCREEN_OVER_A:
            func_8001D984();
            break;
    }
}

/* Start a game. */
void func_8001D9F4() {
    D_80060548 = 0;
    D_8006054C = 15;
    D_80060558 = 500;
    D_8006055C = 300;
    D_80060560 = 400;
    D_80060564 = 340;
    D_80060568 = 0;
    D_8006056C = 0;
    D_8006057C = 1;
    D_80060578 = 10;
    D_80060550 = 0;
    D_80060554 = 5;
    D_80060580 = 0;
    D_80060570 = 0;
    D_80060584 = 0;
    D_80060588 = 0;
    D_80060590 = 0;
    D_8006058C = 0;
    func_8001D844(12);
}

void func_8001DA7C() {
}

void func_8001DA84() {
    if (D_80060570 > D_80060574) {
        D_80060574 = D_80060570;
    }
}

/* Set up the state of the screen. */
void func_8001DAA8() {
    switch (D_80060724) {
        case SCREEN_TITLE:
            func_8001DA7C();
            break;
        case SCREEN_PLAY:
            func_8001D9F4();
            break;
        case SCREEN_OVER_A:
            func_8001DA84();
            break;
    }
}

s32 func_8001DB0C() {
    func_8002BE34(VSync(-1) * 17);
    if (!func_8001A558(func_8001D390(28), D_8008DB78, sizeof(D_8008DB78))) {
        return 0;
    }
    if (!func_8001A558(func_8001D3D4(28), D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    if (!func_8001A870(D_8008DB78, D_80095378)) {
        return 0;
    }
    if (!func_8001A558(func_8001D418(28), D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    if (!func_80019C54(D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    D_80060574 = 0;
    D_8006053C = (Sprite*)&D_80150BF0;
    D_80060724 = SCREEN_TITLE;
    func_8001D990();
    func_8001DAA8();
    return 1;
}

void func_8001DC18() {
    func_8001A8E8();
}

/* Run a frame of the game. */
s32 func_8001DC38(s32 x, s32 y, s32 buttons) {
    s32 i;
    s32 r = 1;

    D_8006053C[0].x = x;
    D_8006053C[0].y = y;
    if (!D_80060548) {
        if (!D_80060590) {
            func_8001D820(12, 0, 0);
            D_80060590 = 1;
        }
        if ((buttons & 1) || (D_80060580 != 0 && (buttons & 0x8000))) {
            if (D_8006057C == 0 && D_80060550 < D_80060554) {
                i = func_8002168C();
                D_8006053C[i].anim = &D_800472DC;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_800472DC.durations[0];
                D_8006053C[i].x = 160;
                D_8006053C[i].y = 240;
                D_8006053C[i].kind = KIND_BALL;
                D_8006053C[i].targetX = x;
                D_8006053C[i].targetY = y;
                D_8006053C[i].steps = 12;
                D_8006053C[i].stage = 0;
                D_8006053C[i].fx = 160;
                D_8006053C[i].fy = 240;
                D_8006053C[i].dx = (160 - x) * 0.75 / 12.0;
                D_8006053C[i].dy = (240 - y) * 0.75 / 12.0;
                D_8006057C = D_80060578;
                D_80060550++;
                func_8001D820(31, 0, 0);
                if (D_80060580 > 0) {
                    D_80060580--;
                    if (D_80060580 == 0) {
                        D_80060578 = 10;
                        D_80060554 = 5;
                    }
                }
            }
        }
        if (D_8006057C > 0) {
            D_8006057C--;
        }
        D_8006056C++;
        if (D_8006056C == 30) {
            D_8006056C = 0;
            if (D_80060568 < 199) {
                D_80060568++;
            }
        }
        func_8001ECD4();
        if (!D_80060588 && D_80060570 > 3 && !func_8001D794(D_80047694, 11)) {
            if ((u16)func_8002BE40(10) == 1) {
                D_80060588 = 1;
                func_8001D820(9, 0, 0);
            }
        }
    } else {
        D_80060724 = SCREEN_OVER_A;
        func_8001D990();
        func_8001DAA8();
        D_8005F6C8 = 0;
    }
    return r;
}

/* Run a frame of the title screen. */
s32 func_8001DF64(s32 x, s32 y, s32 buttons) {
    u32 i;

    if (buttons & 1) {
        D_80060724 = SCREEN_PLAY;
        func_8001D990();
        func_8001DAA8();
        D_8005F6C8 = 0;
    } else {
        D_8006053C[0].x = x;
        D_8006053C[0].y = y;
        for (i = 0; i < D_80060540; i++) {
            if (D_8006053C[i].kind == KIND_BUTTON) {
                D_8006053C[i].timer--;
                if (D_8006053C[i].timer == 0) {
                    D_8006053C[i].frame++;
                    if (D_8006053C[i].frame >= D_8006053C[i].anim->count) {
                        D_8006053C[i].frame = 0;
                        D_8006053C[i].timer = D_8006053C[i].anim->durations[0];
                    } else {
                        D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
                    }
                }
            }
        }
    }
    return 1;
}

/* Run a frame of the game over screen. */
s32 func_8001E05C(s32 x, s32 y, s32 buttons) {
    if (D_8006058C) {
        if (!func_8001D800(21)) {
            if (D_80060544 || --D_80060594 == 0) {
                func_8001D844(21);
                return 0;
            }
        }
    } else {
        func_8001D820(21, 0, 0);
        D_8006058C = 1;
        D_80060594 = 600;
    }
    return 1;
}

s32 func_8001E0E8(s32 x, s32 y, s32 buttons) {
    s32 r;

    r = 0;
    switch (D_80060724) {
        case SCREEN_TITLE:
            r = func_8001DF64(x, y, buttons);
            break;
        case SCREEN_PLAY:
            r = func_8001DC38(x, y, buttons);
            break;
        case SCREEN_OVER_A:
            r = func_8001E05C(x, y, buttons);
            break;
    }
    return r;
}

/* Draw a number. */
s32 func_8001E154(DrawSprite* list, u32 value, s32 x, s32 y, u32* count) {
    u32 n;
    u32 unit;
    u32 digit;
    s32 started;

    unit = 100000;
    value %= unit;
    n = *count;
    started = 0;
    if (value != 0) {
        while (unit != 0) {
            digit = value / unit;
            if (digit != 0) {
                DRAW(list, n, D_8004749C.sprites[digit], x, y, 2000)
                n++;
                x += 10;
                value -= digit * unit;
                started = 1;
            } else if (started) {
                DRAW(list, n, D_8004749C.sprites[0], x, y, 2000)
                n++;
                x += 10;
            }
            unit /= 10;
        }
    } else {
        DRAW(list, n, D_8004749C.sprites[0], x, y, 2000)
        n++;
        x += 10;
    }
    *count = n;
    return x;
}

/* Blink, and then disappear. */
#define BLINK(hit)                                \
    if (D_8006053C[i].state == hit) {             \
        D_8006053C[i].wait--;                     \
        if (D_8006053C[i].wait & 1) {             \
            list[n].y = 600;                      \
        }                                         \
        if (D_8006053C[i].wait == 0) {            \
            D_8006053C[i].kind = KIND_NONE;       \
        }                                         \
    }

/* Add the sprites of the game to a list. */
s32 func_8001E2AC(DrawSprite* list, u32* count) {
    u32 n;
    u32 i;
    s32 x;
    u32 left;

    n = 0;
    for (i = 0; i < 256; i++) {
        if (D_8006053C[i].kind != KIND_NONE) {
            DRAW(list, n, D_8006053C[i].anim->sprites[D_8006053C[i].frame], D_8006053C[i].x, D_8006053C[i].y,
                 D_8006053C[i].y + 16)
            switch (D_8006053C[i].kind) {
                case KIND_CURSOR:
                    list[n].depth = 3000;
                    break;
                case KIND_BALL:
                    list[n].depth = 550;
                    if (D_8006053C[i].frame == 0) {
                        n++;
                        DRAW(list, n, D_8006053C[i].anim->sprites[8], D_8006053C[i].x, D_8006053C[i].y, 550)
                    }
                    break;
                case KIND_FRONT:
                    if (D_8006053C[i].frame == 31) {
                        list[n].y = 640;
                        list[n].sprite = D_8006053C[i].anim->sprites[26];
                    }
                    BLINK(4)
                    break;
                case KIND_RETURN:
                    list[n].depth = 540;
                    if (D_8006053C[i].frame == 0) {
                        n++;
                        DRAW(list, n, D_8006053C[i].anim->sprites[8], D_8006053C[i].x, D_8006053C[i].y, 550)
                    }
                    break;
                case KIND_WALKER:
                    BLINK(8)
                    break;
            }
            n++;
        }
    }
    if (D_80060580 != 0) {
        DRAW(list, n, D_8004747C.sprites[0], 24, 208, 990)
        n++;
        DRAW(list, n, D_8004749C.sprites[D_80060580 / 10 % 10], 19, 198, 2000)
        n++;
        DRAW(list, n, D_8004749C.sprites[D_80060580 % 10], 29, 198, 2000)
        n++;
    }
    if (D_8004757C.backgrounds[0] != 0) {
        DRAW(list, n, D_8004757C.backgrounds[0], 0, 0, 0)
        n++;
    }
    DRAW(list, n, D_8004731C.sprites[0], 9, 53, 500)
    n++;
    DRAW(list, n, D_8004733C.sprites[0], 256, 52, 500)
    n++;
    DRAW(list, n, D_8004735C.sprites[0], 60, 162, 500)
    n++;
    DRAW(list, n, D_800474BC.sprites[0], 36, 32, 2000)
    n++;
    func_8001E154(list, D_80060570, 70, 32, &n);
    x = 20;
    if (D_8006054C != 0) {
        for (left = D_8006054C; left != 0; left--) {
            DRAW(list, n, D_800472FC.sprites[0], x, 236, 990)
            n++;
            x += 20;
        }
    }
    *count = n;
    return 1;
}

/* Add the sprites of the title screen to a list. */
s32 func_8001E8D8(DrawSprite* list, u32* count) {
    u32 n;
    u32 i;

    n = 0;
    DRAW(list, n, D_8006053C[0].anim->sprites[D_8006053C[0].frame], D_8006053C[0].x, D_8006053C[0].y, 2000)
    n++;
    for (i = 1; i < D_80060540; i++) {
        if (D_8006053C[i].kind != KIND_NONE) {
            DRAW(list, n, D_8006053C[i].anim->sprites[D_8006053C[i].frame], D_8006053C[i].x, D_8006053C[i].y,
                 D_8006053C[i].y + 16)
            n++;
        }
    }
    if (D_8004757C.backgrounds[1] != 0) {
        DRAW(list, n, D_8004757C.backgrounds[1], 0, 0, 0)
        n++;
    }
    *count = n;
    return 1;
}

/* Add the sprites of the game over screen to a list. */
s32 func_8001EA0C(DrawSprite* list, u32* count) {
    u32 n;
    u32 i;

    n = 0;
    for (i = 0; i < D_80060540; i++) {
        if (D_8006053C[i].kind != KIND_NONE) {
            DRAW(list, n, D_8006053C[i].anim->sprites[D_8006053C[i].frame], D_8006053C[i].x, D_8006053C[i].y,
                 D_8006053C[i].y + 16)
            n++;
        }
    }
    if (D_8004757C.backgrounds[0] != 0) {
        DRAW(list, n, D_8004757C.backgrounds[0], 0, 0, 0)
        n++;
    }
    DRAW(list, n, D_800474BC.sprites[0], 36, 32, 2000)
    n++;
    func_8001E154(list, D_80060570, 70, 32, &n);
    DRAW(list, n, D_800474DC.sprites[0], 120, 70, 2000)
    n++;
    DRAW(list, n, D_800474FC.sprites[0], 95, 95, 2000)
    n++;
    func_8001E154(list, D_80060574, 210, 109, &n);
    *count = n;
    return 1;
}

s32 func_8001EC68(DrawSprite* list, u32* count) {
    s32 r;

    r = 0;
    switch (D_80060724) {
        case SCREEN_TITLE:
            r = func_8001E8D8(list, count);
            break;
        case SCREEN_PLAY:
            r = func_8001E2AC(list, count);
            break;
        case SCREEN_OVER_A:
            r = func_8001EA0C(list, count);
            break;
    }
    return r;
}

/* Run a frame of the sprites. */
void func_8001ECD4() {
    u32 i;
    s32 n;
    s32 side;
    s32 sound;

    for (i = 0; i < 256; i++) {
        switch (D_8006053C[i].kind) {
            case KIND_BALL:
                func_8001F288(i);
                break;
            case KIND_BONUS:
                func_8001F5A0(i);
                break;
            case KIND_WALKER:
                func_8001FB40(i);
                break;
            case KIND_BACK:
                func_8002041C(i);
                break;
            case KIND_FRONT:
                func_800207FC(i);
                break;
            case KIND_RETURN:
                func_800213E4(i);
                break;
        }
    }
    if (D_80060580 == 0 && --D_80060558 == 0) {
        n = func_8002168C();
        D_8006053C[n].kind = KIND_BONUS;
        D_8006053C[n].x = 100;
        D_8006053C[n].y = 69;
        D_8006053C[n].anim = &D_8004723C;
        D_8006053C[n].frame = 0;
        D_8006053C[n].timer = D_8004723C.durations[0];
        D_8006053C[n].state = 0;
        D_8006053C[n].wait = (rand() & 0x7F) + 10;
        D_80060558 = (rand() & 0x1FF) + 1000;
    }
    if (--D_8006055C == 0) {
        side = rand() & 1;
        n = func_8002168C();
        D_8006053C[n].kind = KIND_WALKER;
        D_8006053C[n].x = side == 1 ? 40 : 274;
        D_8006053C[n].y = 146;
        D_8006053C[n].anim = &D_8004737C;
        D_8006053C[n].frame = side == 1 ? 0 : 16;
        D_8006053C[n].timer = D_8004737C.durations[0];
        D_8006053C[n].state = side == 1 ? 0 : 4;
        D_8006053C[n].wait = (rand() & 0x3F) + 60;
        D_8006055C = (rand() & 0x7F) + 400 - D_80060568;
        if (func_8002BE40(10) == 1) {
            sound = D_8005FC08[func_8002BE40(2)];
            if (!func_8001D794(D_80047694, 11)) {
                func_8001D820(sound, 0, 0);
            }
        }
    }
    if (--D_80060560 == 0) {
        n = func_8002168C();
        D_8006053C[n].kind = KIND_BACK;
        D_8006053C[n].x = 50;
        D_8006053C[n].y = 62;
        D_8006053C[n].anim = &D_8004739C;
        D_8006053C[n].frame = 0;
        D_8006053C[n].timer = D_8004739C.durations[0];
        D_8006053C[n].state = 0;
        D_80060560 = (rand() & 0x7F) + 200 - D_80060568;
        if (func_8002BE40(10) == 1) {
            sound = D_80047680[func_8002BE40(2)];
            if (!func_8001D794(D_80047694, 11)) {
                func_8001D820(sound, 0, 0);
            }
        }
    }
    if (--D_80060564 == 0) {
        side = rand() & 1;
        n = func_8002168C();
        D_8006053C[n].kind = KIND_FRONT;
        D_8006053C[n].x = side == 1 ? 110 : 216;
        D_8006053C[n].y = 176;
        if (side == 1) {
            D_8006053C[n].right = 1;
            D_8006053C[n].anim = D_80047630[func_8002BE40(3)];
        } else {
            D_8006053C[n].right = 0;
            D_8006053C[n].anim = D_8004763C[func_8002BE40(3)];
        }
        D_8006053C[n].frame = 1;
        D_8006053C[n].timer = D_8006053C[n].anim->durations[1];
        D_8006053C[n].state = 0;
        D_8006053C[n].wait = 1;
        D_80060564 = (rand() & 0x7F) + 250 - D_80060568;
        if (func_8002BE40(10) == 1) {
            sound = D_80047680[func_8002BE40(2)];
            if (!func_8001D794(D_80047694, 11)) {
                func_8001D820(sound, 0, 0);
            }
        }
    }
}

/* Move a ball. */
#define MOVE(i)                                     \
    D_8006053C[i].fx -= D_8006053C[i].dx;           \
    D_8006053C[i].x = D_8006053C[i].fx;             \
    D_8006053C[i].fy -= D_8006053C[i].dy;           \
    D_8006053C[i].y = D_8006053C[i].fy;

/* Run a frame of a ball. */
void func_8001F288(s32 i) {
    D_8006053C[i].timer--;
    if (D_8006053C[i].timer == 0) {
        D_8006053C[i].frame++;
        if (D_8006053C[i].frame == 7) {
            D_8006053C[i].kind = KIND_NONE;
            D_80060550--;
            if (D_80060584 != 0) {
                D_80060584--;
                if (D_80060584 == 0) {
                    if (func_8002BE40(8) == 1 && !func_8001D794(D_80047694, 11)) {
                        func_8001D820(3, 0, 0);
                    }
                }
            } else {
                if (func_8002BE40(10) == 1 && !func_8001D794(D_80047694, 11)) {
                    func_8001D820(3, 0, 0);
                }
            }
            return;
        }
        D_8006053C[i].timer = D_800472DC.durations[D_8006053C[i].frame];
    }
    D_8006053C[i].steps--;
    if (D_8006053C[i].steps == 0) {
        D_8006053C[i].steps = 12;
        D_8006053C[i].stage++;
        switch (D_8006053C[i].stage) {
            case 1:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) * 0.75 / 12.0;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) * 0.75 / 12.0;
                break;
            case 2:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) / 12;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) / 12;
                break;
            default:
                D_8006053C[i].dx = 0;
                D_8006053C[i].dy = 0;
                break;
        }
    }
    MOVE(i)
}

#define HIT_VARS                \
    VnmRect* box;               \
    VnmRect* box2;              \
    s32 ax0, ax1, ay0, ay1;     \
    s32 x0, x1, y0, y1;         \
    s32 n;

/* Look for a ball hitting sprite i. */
#define FOR_EACH_BALL(i, _hitboxes)                 \
    box = _hitboxes[D_8006053C[i].frame];           \
    ax0 = D_8006053C[i].x + box->x;                 \
    ax1 = ax0 + box->w;                             \
    ay0 = D_8006053C[i].y + box->y;                 \
    ay1 = ay0 + box->h;                             \
    do {                                            \
        box2 = D_800472DC.hitboxes[D_8006053C[n].frame]; \
        x0 = D_8006053C[n].x + box2->x;             \
        x1 = x0 + box2->w;                          \
        y0 = D_8006053C[n].y + box2->y;             \
        y1 = y0 + box2->h;

#define HIT (x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0)

#define END_FOR_EACH_BALL                           \
        n++;                                        \
    } while (func_8002170C(&n));

/* Run a frame of the bonus. */
void func_8001F5A0(s32 i) {
    HIT_VARS

    switch (D_8006053C[i].state) {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4) {
                    D_8006053C[i].anim = &D_8004721C;
                    D_8006053C[i].frame = 0;
                    D_8006053C[i].timer = D_8004721C.durations[0];
                    D_8006053C[i].y += 2;
                    D_8006053C[i].state++;
                    break;
                }
                D_8006053C[i].timer = D_8004723C.durations[D_8006053C[i].frame];
            }
            D_80060558++;
            break;
        case 1:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4) {
                    D_8006053C[i].frame = 0;
                }
                D_8006053C[i].timer = D_8004721C.durations[D_8006053C[i].frame];
            }
            D_8006053C[i].x++;
            if (D_8006053C[i].x >= 230) {
                D_8006053C[i].anim = &D_8004725C;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004725C.durations[0];
                D_8006053C[i].y -= 2;
                D_8006053C[i].state++;
                break;
            }
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0) {
                D_8006053C[i].anim = &D_8004729C;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004729C.durations[0];
                D_8006053C[i].state = 3;
            }
            D_80060558++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4) {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004725C.durations[0];
            }
            D_80060558++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 2) {
                    D_8006053C[i].anim = &D_8004721C;
                    D_8006053C[i].frame = 0;
                    D_8006053C[i].timer = D_8004721C.durations[0];
                    D_8006053C[i].state = 1;
                    D_8006053C[i].wait = (rand() & 0x7F) + 10;
                    break;
                }
                D_8006053C[i].timer = D_8004729C.durations[D_8006053C[i].frame];
            }
            D_80060558++;
            break;
        case 4:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 5) {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004727C.durations[D_8006053C[i].frame];
            }
            D_80060558++;
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state != 4) {
        FOR_EACH_BALL(i, D_8006053C[i].anim->hitboxes)
            if (D_8006053C[n].frame >= 6 && HIT) {
                func_800216DC();
                D_8006053C[n].kind = KIND_NONE;
                D_80060550--;
                D_8006053C[i].state = 4;
                D_8006053C[i].anim = &D_8004727C;
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004727C.durations[0];
                D_80060580 = 50;
                D_80060554 = 10;
                D_80060578 = 6;
                if (!func_8001D794(D_80047694, 11)) {
                    func_8001D820(4, 0, 0);
                }
                break;
            }
        END_FOR_EACH_BALL
    }
}

/* Run a frame of a player walking. */
void func_8001FB40(s32 i) {
    HIT_VARS

    switch (D_8006053C[i].state) {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 6) {
                    D_8006053C[i].frame = 0;
                }
                D_8006053C[i].timer = D_8004737C.durations[0];
            }
            D_8006053C[i].x++;
            if (D_8006053C[i].x == 280) {
                D_8006053C[i].kind = KIND_NONE;
            }
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0) {
                D_8006053C[i].frame = 6;
                D_8006053C[i].timer = D_8004737C.durations[6];
                D_8006053C[i].state++;
            }
            D_8006055C++;
            break;
        case 1:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 9) {
                    D_8006053C[i].frame = D_8006053C[i].x >= 210 ? 15 : 9;
                    D_8006053C[i].state = D_8006053C[i].x >= 210 ? 3 : 2;
                    D_8006053C[i].wait = (rand() & 0x3F) + 40;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
            }
            if ((D_8006053C[i].timer & 1) && D_8006053C[i].frame != 8) {
                D_8006053C[i].x++;
                if (D_8006053C[i].x == 280) {
                    D_8006053C[i].kind = KIND_NONE;
                }
            }
            D_8006055C++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 15) {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 13) {
                    func_80020EA4(D_8006053C[i].x, D_8006053C[i].y - 31, 4);
                }
            }
            D_8006055C++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame = 16;
                D_8006053C[i].state++;
                D_8006053C[i].timer = D_8004737C.durations[16];
            }
            if (D_8006053C[i].timer & 1) {
                D_8006053C[i].x--;
                if (D_8006053C[i].x < 41) {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
            }
            D_8006055C++;
            break;
        case 4:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 22) {
                    D_8006053C[i].frame = 16;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
            }
            D_8006053C[i].x--;
            if (D_8006053C[i].x < 41) {
                D_8006053C[i].kind = KIND_NONE;
                break;
            }
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0) {
                D_8006053C[i].frame = 22;
                D_8006053C[i].state++;
                D_8006053C[i].timer = D_8004737C.durations[22];
            }
            D_8006055C++;
            break;
        case 5:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 25) {
                    D_8006053C[i].frame = D_8006053C[i].x <= 70 ? 33 : 25;
                    D_8006053C[i].state = D_8006053C[i].x <= 70 ? 7 : 6;
                    D_8006053C[i].wait = (rand() & 0x3F) + 40;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
            }
            if ((D_8006053C[i].timer & 1) && D_8006053C[i].frame != 24) {
                D_8006053C[i].x--;
                if (D_8006053C[i].x < 41) {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
            }
            D_8006055C++;
            break;
        case 6:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 33) {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004737C.durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 31) {
                    func_80020EA4(D_8006053C[i].x + 8, D_8006053C[i].y - 49, 4);
                }
            }
            D_8006055C++;
            break;
        case 7:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame = 0;
                D_8006053C[i].timer = D_8004737C.durations[0];
                D_8006053C[i].state = 0;
            }
            if (D_8006053C[i].timer & 1) {
                D_8006053C[i].x++;
                if (D_8006053C[i].x == 280) {
                    D_8006053C[i].kind = KIND_NONE;
                }
            }
            D_8006055C++;
            break;
        case 8:
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state != 8) {
        FOR_EACH_BALL(i, D_8004737C.hitboxes)
            if (D_8006053C[n].frame >= 6 && HIT) {
                func_800216DC();
                D_8006053C[n].kind = KIND_NONE;
                D_80060550--;
                D_8006053C[i].state = 8;
                D_8006053C[i].wait = 20;
                func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
                break;
            }
        END_FOR_EACH_BALL
    }
}

/* Run a frame of a player at the back. */
void func_8002041C(s32 i) {
    HIT_VARS

    switch (D_8006053C[i].state) {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 4) {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
            }
            D_80060560++;
            break;
        case 1:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 8) {
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 7) {
                    func_80020EA4(D_8006053C[i].x - 10, D_8006053C[i].y - 10, 3);
                }
            }
            D_80060560++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 12) {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
            }
            D_80060560++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 14) {
                    D_8006053C[i].kind = KIND_NONE;
                    break;
                }
                D_8006053C[i].timer = D_8004739C.durations[D_8006053C[i].frame];
            }
            D_80060560++;
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state != 3) {
        FOR_EACH_BALL(i, D_8004739C.hitboxes)
            if (D_8006053C[n].frame >= 5 && D_8006053C[n].frame <= 7 && HIT) {
                func_800216DC();
                D_8006053C[n].kind = KIND_NONE;
                D_80060550--;
                D_8006053C[i].state = 3;
                D_8006053C[i].frame = 12;
                D_8006053C[i].timer = D_8004739C.durations[12];
                func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
                break;
            }
        END_FOR_EACH_BALL
    }
}

/* Run a frame of a player in front. */
void func_800207FC(s32 i) {
    HIT_VARS

    switch (D_8006053C[i].state) {
        case 0:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 15) {
                    D_8006053C[i].wait = (rand() & 0x1F) + 10;
                    D_8006053C[i].frame = 31;
                    D_8006053C[i].state++;
                    break;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
            }
            D_80060564++;
            break;
        case 1:
            D_8006053C[i].wait--;
            if (D_8006053C[i].wait <= 0) {
                D_8006053C[i].frame = 15;
                D_8006053C[i].state++;
                D_8006053C[i].timer = D_8006053C[i].anim->durations[15];
                D_8006053C[i].x = (rand() & 0x7F) + 100;
            }
            D_80060564++;
            break;
        case 2:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 24) {
                    D_8006053C[i].frame = 28;
                    D_8006053C[i].state++;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
                if (D_8006053C[i].frame == 23) {
                    func_80020EA4(D_8006053C[i].x - 8, D_8006053C[i].y - 40, 3);
                }
            }
            D_80060564++;
            break;
        case 3:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 31) {
                    D_8006053C[i].state = 1;
                    D_8006053C[i].frame = 31;
                    D_8006053C[i].wait = (rand() & 0x1F) + 10;
                    break;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
            }
            D_80060564++;
            break;
        case 5:
            D_8006053C[i].timer--;
            if (D_8006053C[i].timer == 0) {
                D_8006053C[i].frame++;
                if (D_8006053C[i].frame == 27) {
                    D_8006053C[i].kind = KIND_NONE;
                }
                D_8006053C[i].timer = D_8006053C[i].anim->durations[D_8006053C[i].frame];
            }
            break;
    }
    n = 0;
    if (func_8002170C(&n) && D_8006053C[i].state < 4 && D_8006053C[i].frame != 31) {
        FOR_EACH_BALL(i, D_8006053C[i].anim->hitboxes)
            if (D_8006053C[i].state == 0 && D_8006053C[n].frame >= 3 && D_8006053C[n].frame <= 6 && HIT) {
                func_800216DC();
                D_8006053C[n].kind = KIND_NONE;
                D_80060550--;
                if (D_8006053C[i].right) {
                    D_8006053C[i].x += 10 + D_800475C0[D_8006053C[i].frame];
                    D_8006053C[i].y += 10 + D_800475F8[D_8006053C[i].frame];
                } else {
                    D_8006053C[i].x -= 12 + D_800475C0[D_8006053C[i].frame];
                    D_8006053C[i].y += 10 + D_800475F8[D_8006053C[i].frame];
                }
                D_8006053C[i].state = 4;
                D_8006053C[i].frame = 0;
                D_8006053C[i].wait = 20;
                func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
                break;
            }
            if ((D_8006053C[i].state == 2 || D_8006053C[i].state == 3) &&
                (D_8006053C[n].frame == 3 || D_8006053C[n].frame == 4) && HIT) {
                func_800216DC();
                D_8006053C[n].kind = KIND_NONE;
                D_80060550--;
                D_8006053C[i].state = 5;
                D_8006053C[i].frame = 24;
                D_8006053C[i].timer = D_8006053C[i].anim->durations[24];
                func_8001D820(D_80047668[func_8002BE40(6)], 0, 0);
                break;
            }
        END_FOR_EACH_BALL
    }
}

/* Shoot a ball back. */
void func_80020EA4(s32 x, s32 y, u32 frame) {
    s32 i;

    i = func_8002168C();
    D_8006053C[i].kind = KIND_RETURN;
    D_8006053C[i].x = x;
    D_8006053C[i].y = y;
    D_8006053C[i].anim = &D_800472DC;
    D_8006053C[i].frame = frame;
    D_8006053C[i].timer = D_800472DC.durations[frame];
    D_8006053C[i].targetX = 160;
    D_8006053C[i].targetY = 180;
    D_8006053C[i].fx = x;
    D_8006053C[i].fy = y;
    switch (frame) {
        case 6:
            D_8006053C[i].steps = 18;
            D_8006053C[i].stage = 3;
            D_8006053C[i].dx = 0;
            D_8006053C[i].dy = 0;
            break;
        case 5:
            D_8006053C[i].steps = 12;
            D_8006053C[i].stage = 3;
            D_8006053C[i].dx = (x - 160) * 0.07 / 12.0;
            D_8006053C[i].dy = (y - 180) * 0.07 / 12.0;
            break;
        case 4:
            D_8006053C[i].steps = 6;
            D_8006053C[i].stage = 3;
            D_8006053C[i].dx = (x - 160) * 0.07 / 6.0;
            D_8006053C[i].dy = (y - 180) * 0.07 / 6.0;
            break;
        case 3:
            D_8006053C[i].steps = 12;
            D_8006053C[i].stage = 2;
            D_8006053C[i].dx = (x - 160) * 0.18 / 12.0;
            D_8006053C[i].dy = (y - 180) * 0.18 / 12.0;
            break;
        case 2:
            D_8006053C[i].steps = 6;
            D_8006053C[i].stage = 2;
            D_8006053C[i].dx = (x - 160) * 0.18 / 6.0;
            D_8006053C[i].dy = (y - 180) * 0.18 / 6.0;
            break;
        case 1:
            D_8006053C[i].steps = 12;
            D_8006053C[i].stage = 1;
            D_8006053C[i].dx = (x - 160) / 12;
            D_8006053C[i].dy = (y - 180) / 12;
            break;
        case 0:
            D_8006053C[i].steps = 6;
            D_8006053C[i].stage = 1;
            D_8006053C[i].dx = (x - 160) / 6;
            D_8006053C[i].dy = (y - 180) / 6;
            break;
    }
}

/* Run a frame of a ball shot back. */
void func_800213E4(s32 i) {
    D_8006053C[i].timer--;
    if (D_8006053C[i].timer == 0) {
        D_8006053C[i].frame--;
        D_8006053C[i].timer = D_800472DC.durations[D_8006053C[i].frame];
    }
    D_8006053C[i].steps--;
    if (D_8006053C[i].steps == 0) {
        D_8006053C[i].steps = 12;
        D_8006053C[i].stage--;
        switch (D_8006053C[i].stage) {
            case 1:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) / 12;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) / 12;
                break;
            case 2:
                D_8006053C[i].dx = (D_8006053C[i].fx - D_8006053C[i].targetX) * 0.18 / 12.0;
                D_8006053C[i].dy = (D_8006053C[i].fy - D_8006053C[i].targetY) * 0.18 / 12.0;
                break;
            default:
                D_8006053C[i].kind = KIND_NONE;
                if (D_8006054C != 0) {
                    D_8006054C--;
                    if (D_8006054C == 0) {
                        D_80060548 = 1;
                    }
                }
                break;
        }
    }
    MOVE(i)
}

/* Find a free sprite. */
s32 func_8002168C() {
    u32 i;

    for (i = 0; i < 256; i++) {
        if (i != D_80060540) {
            if (D_8006053C[i].kind == KIND_NONE) {
                return i;
            }
        } else {
            D_80060540++;
            break;
        }
    }
    return i;
}

/* Count a hit. */
void func_800216DC() {
    if (D_80060584 < 15) {
        D_80060584 += 3;
    }
    D_80060570++;
}

/* Find a ball, starting at sprite i. */
s32 func_8002170C(s32* i) {
    while (D_8006053C[*i].kind != KIND_BALL && *i != D_80060540) {
        (*i)++;
    }
    return *i != D_80060540;
}

s32 func_800217A0() {
    if (func_8001EC68(D_8005F6D0, &D_8005F6D4)) {
        if (func_8001A014(D_8005F6D0, D_8005F6D4, D_80095378)) {
            return 1;
        }
    }
    return 0;
}

s32 func_80021804(s32 arg0) {
    DVECTOR pos;
    s32 x, y;
    u32 frames;
    s32 quit;
    s32 buttons;
    s32 now;

    quit = 0;
    D_8005F6C8 = 0;
    D_80060544 = arg0;
    if (!func_8001DB0C()) {
        return 0;
    }
    func_8001D820(29, 0, 1);
    do {
        D_8005F6D4 = 0;
        func_80018998();
        func_800193C4(&pos);
        x = pos.vx;
        y = pos.vy;
        if (D_8005F6C8 == 0) {
            D_8005F6C8 = VSync(-1) * 17;
            frames = 1;
        } else {
            now = VSync(-1) * 17;
            frames = (u32)(now - D_8005F6C8) * 3 / 50;
            D_8005F6C8 = now - (now - D_8005F6C8 - frames * 50 / 3);
        }
        if (frames != 0) {
            buttons = func_80019908() | func_800199D8();
            while (!quit && frames != 0) {
                quit = !func_8001E0E8(x, y, buttons);
                buttons &= ~1;
                frames--;
            }
        }
        if (!quit) {
            quit = !func_800217A0();
            func_8001A4B4();
        }
    } while (!quit);
    func_800193FC();
    func_8001DC18();
    func_8001A50C();
    return 1;
}

/* Is a sound of the spitting game playing? */
s32 func_800219C0(s32 sound) {
    s32 i;
    s32 r;

    r = 0;
    for (i = 0; i < 28; i++) {
        if (D_80048684[i] == sound) {
            r = func_8001A930(i);
            break;
        }
    }
    return r;
}

s32 func_80021A1C(s32* sounds, u32 count) {
    u32 i;
    s32 r = 0;

    for (i = 0; !r && i < count; i++) {
        r = func_800219C0(sounds[i]);
    }
    return r;
}

void func_80021A88(s32 sound, s32 unused, s32 loop) {
    s32 i;

    for (i = 0; i < 28; i++) {
        if (D_80048684[i] == sound) {
            func_8001AA3C(i, loop);
            break;
        }
    }
}

void func_80021AE4(s32 sound) {
    s32 i;

    for (i = 0; i < 28; i++) {
        if (D_80048684[i] == sound) {
            func_8001A97C(i);
            break;
        }
    }
}
