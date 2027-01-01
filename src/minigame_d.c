#include "game.h"

/*
 * The bug shooter: burn the insects that come for the food with a magnifying
 * glass.
 */

typedef struct {
    s32 unk0;
    u32 count;
    u32* sprites;
    u16* durations;
    s32 unk10;
    VnmRect** hitboxes;
    s32 unk18[2];
} Anim;

/* Sprite.kind; 1 to 5 are insects */
#define KIND_NONE 0
#define KIND_TITLE 2
#define KIND_FLY 5     /* carries a bomb */
#define KIND_FOOD 6
#define KIND_SMOKE 7
#define KIND_BOMB 8
#define KIND_NEW_BOMB 9

/* Sprite.state */
#define STATE_ATTACK 1
#define STATE_GRAB 2
#define STATE_CARRY 3
#define STATE_BURN 4
#define STATE_BURNT 6
#define STATE_GHOST 7
#define STATE_STUNNED 8
#define STATE_FOOD 9   /* food */
#define STATE_GRABBED 10
#define STATE_CARRIED 11
#define STATE_GONE 13

typedef struct {
    u32 kind;
    s32 x, y;       /* 16.16 */
    s32 depth;
    s32 dx, dy;
    Anim* anim;
    u32 frame;
    s32 timer;
    s32 other;      /* food it carries, or insect carrying it */
    s32 carrying;   /* 0 or 8, offset in the animations */
    s16 direction;
    u16 state;
    u16 side;       /* of the screen it came from */
    u16 heat;
    u16 smokeTimer;
    u16 stunTimer;
    s32 burning;
    Anim* oldAnim;  /* before being stunned */
    s32 oldFrame;
    s32 oldTimer;
    u16 oldState;
    s32 inCorner;
} Sprite;

/* Time in units of 1/1000 s */
#define TIME (VSync(-1) * 50 / 3)

#define SCREEN_TITLE 0
#define SCREEN_PLAY 1
#define SCREEN_BONUS 2
#define SCREEN_OVER 3

#define FIRST_FOOD 3
#define FIRST_FREE 12

#define FIXED(n) ((n) << 16)

#define SET_ANIM(s, a)               \
    (s).anim = a;                    \
    (s).frame = 0;                   \
    (s).timer = (s).anim->durations[0];

#define DRAW(l, n, s, _x, _y, d)     \
    (l)[n].sprite = s;               \
    (l)[n].x = _x;                   \
    (l)[n].y = _y;                   \
    (l)[n].depth = d;                \
    (l)[n].brightness = 128;

extern Anim D_8004AD7C; /* bomb */
extern Anim D_8004B0FC; /* smoke */
extern Anim D_8004B11C; /* magnifying glass */
extern Anim D_8004B13C;
extern Anim D_8004B15C;
extern Anim D_8004B19C;
extern Anim D_8004B1BC;
extern Anim D_8004B1DC;
extern Anim D_8004B1FC;
extern Anim D_8004B21C; /* digits */
extern Anim D_8004B23C;
extern Anim D_8004B25C;
extern Anim D_8004B27C;
extern Anim D_8004B29C;
extern Anim D_8004B2BC;
extern s32 D_8004B314; /* backgrounds */
extern s32 D_8004B318;
extern struct {
    s32 dx, dy;
} D_8004B320[16]; /* speed in each direction, then while carrying */
extern struct {
    Anim* anim;
    Anim* unk4;
    Anim* carried;
    s32 x, y;
} D_8004B3A0[9]; /* food */
extern Anim* D_8004B52C[18];
extern Anim** D_8004B5BC[6]; /* animations of each insect */
extern s32 D_8004B5D4[6]; /* points for each insect */
extern s32 D_8004B5EC[4]; /* sounds */
extern s32 D_8004B5FC[3];
extern s32 D_8004B608[3];
extern s32 D_8004B614[10];

static Sprite* D_80060658;
static u32 D_8006065C; /* sprites */
static s32 D_80060660;
static s32 D_80060664; /* time until the game over screen closes */
static s32 D_80060668; /* game over sound is playing */
static s32 D_8006066C; /* sprite of the new bomb */
static u32 D_80060670; /* time until insects come more often */
static u32 D_80060674; /* time between insects */
static u32 D_80060678; /* time until the next one */
static s32 D_8006067C; /* a bomb was won */
static s32 D_80060680; /* level */
static s32 D_80060684; /* timers of the bonus screen */
static s32 D_80060688;
static s32 D_8006068C;
static s32 D_80060690;
static s32 D_80060694;
static s32 D_80060698; /* seconds left */
static s32 D_8006069C; /* frames until the next second */
static u32 D_800606A0; /* bombs */
static s32 D_800606A4; /* food left */
static u32 D_800606A8; /* insects */
static s32 D_800606AC;
static s32 D_800606B0;
static s32 D_800606B4;
static s32 D_800606B8;
static s32 D_800606BC;
static s32 D_800606C0;
static s32 D_800606C4; /* position of the background, when shaking */
static s32 D_800606C8;
static s32 D_800606CC; /* bonus */
static u32 D_800606D0; /* high score */
static u32 D_800606D4; /* score */
static s32 D_800606D8; /* time until the next fly */
static s32 D_800606DC; /* time shaking */
u32 D_80060724; /* screen */
extern s32 D_800779E0[5]; /* insects of each kind */
extern s32 D_800779F4[5]; /* and their limits */

/* Set up the title screen. */
void func_800283F0() {
    D_8006065C = 0;
    D_80060658[0].anim = &D_8004B2BC;
    D_80060658[0].frame = 0;
    D_80060658[0].timer = D_8004B2BC.durations[0];
    D_80060658[0].x = 160;
    D_80060658[0].y = 120;
    D_80060658[0].depth = 2000;
    D_80060658[0].kind = 1;
    D_8006065C++;
    D_80060658[1].anim = &D_8004B27C;
    D_80060658[1].frame = 0;
    D_80060658[1].timer = D_8004B27C.durations[0];
    D_80060658[1].x = 40;
    D_80060658[1].y = 240;
    D_80060658[1].depth = 100;
    D_80060658[1].kind = 2;
    D_8006065C++;
    D_80060658[2].anim = &D_8004B29C;
    D_80060658[2].frame = 0;
    D_80060658[2].timer = D_8004B29C.durations[0];
    D_80060658[2].x = 280;
    D_80060658[2].y = 240;
    D_80060658[2].depth = 100;
    D_80060658[2].kind = 2;
    D_8006065C++;
}

/* Set up the game. */
void func_800284C0() {
    u32 i;

    D_8006065C = 0;
    D_80060658[0].kind = KIND_NONE;
    D_80060658[0].x = 160;
    D_80060658[0].y = 120;
    D_80060658[0].dx = 0;
    D_80060658[0].dy = 0;
    D_80060658[0].anim = &D_8004B11C;
    D_80060658[0].frame = 0;
    D_80060658[0].timer = D_80060658[0].anim->durations[0];
    D_80060658[0].depth = 1000;
    D_8006065C++;
    D_80060658[1].kind = KIND_BOMB;
    D_80060658[1].x = FIXED(30);
    D_80060658[1].y = FIXED(40);
    D_80060658[1].dx = 0;
    D_80060658[1].dy = 0;
    D_80060658[1].anim = &D_8004B13C;
    D_80060658[1].frame = 0;
    D_80060658[1].timer = D_80060658[0].anim->durations[0];
    D_80060658[1].depth = 899;
    D_80060658[1].smokeTimer = 0;
    D_80060658[1].burning = 0;
    D_80060658[1].state = 0;
    D_8006065C++;
    D_80060658[2].kind = KIND_BOMB;
    D_80060658[2].x = FIXED(40);
    D_80060658[2].y = FIXED(75);
    D_80060658[2].dx = 0;
    D_80060658[2].dy = 0;
    D_80060658[2].anim = &D_8004B15C;
    D_80060658[2].frame = 0;
    D_80060658[2].timer = D_80060658[0].anim->durations[0];
    D_80060658[2].depth = 900;
    D_80060658[2].smokeTimer = 0;
    D_80060658[2].burning = 0;
    D_80060658[2].state = 0;
    D_8006065C++;
    for (i = FIRST_FOOD; i < FIRST_FREE; i++) {
        D_80060658[i].kind = KIND_FOOD;
        D_80060658[i].x = FIXED(D_8004B3A0[i - FIRST_FOOD].x);
        D_80060658[i].y = FIXED(D_8004B3A0[i - FIRST_FOOD].y);
        D_80060658[i].dx = 0;
        D_80060658[i].dy = 0;
        D_80060658[i].anim = D_8004B3A0[i - FIRST_FOOD].anim;
        D_80060658[i].frame = 0;
        D_80060658[i].timer = D_80060658[0].anim->durations[0];
        D_80060658[i].depth = 600;
        D_80060658[i].state = STATE_FOOD;
        D_80060658[i].heat = 0;
        D_8006065C++;
    }
}

void func_80028674() {
}

/* Set up the sprites of the screen. */
void func_8002867C() {
    switch (D_80060724) {
        case SCREEN_TITLE:
            func_800283F0();
            break;
        case SCREEN_PLAY:
            func_800284C0();
            break;
        case SCREEN_BONUS:
            break;
        case SCREEN_OVER:
            func_80028674();
            break;
    }
}

void func_800286E8() {
}

/* Start a game. */
void func_800286F0() {
    D_800606C4 = 0;
    D_800606C8 = 0;
    D_800606DC = 0;
    D_800606A0 = 1;
    D_800606A4 = 9;
    D_80060678 = D_80060674 = 80;
    D_80060670 = 140;
    D_800606A8 = 0;
    D_8006067C = 0;
    D_800779F4[0] = 0;
    D_800779F4[1] = 20;
    D_800779F4[2] = 20;
    D_800779F4[3] = 5;
    D_800779F4[4] = 7;
    D_800779E0[0] = 0;
    D_800779E0[1] = 0;
    D_800779E0[2] = 0;
    D_800779E0[3] = 0;
    D_800779E0[4] = 0;
    D_800779E0[5] = 0;
    D_800606D8 = 500;
    D_800606BC = 0;
    D_800606C0 = 0;
    D_800606D4 = 0;
    D_8006069C = 58;
    D_80060698 = 30;
    D_80060680 = 1;
    D_8005F6C8 = 0;
}

void func_800287C4() {
    if (D_800606D4 > D_800606D0) {
        D_800606D0 = D_800606D4;
    }
    func_800283AC(9, 0, 0);
    D_80060668 = 1;
}

void func_80028808() {
    D_8006069C = 58;
    D_80060684 = 60;
    D_80060688 = 0;
    D_8006068C = 0;
    D_800606CC = D_800606A4 * 50;
}

/* Set up the state of the screen. */
void func_80028844() {
    switch (D_80060724) {
        case SCREEN_TITLE:
            func_800286E8();
            break;
        case SCREEN_PLAY:
            func_800286F0();
            break;
        case SCREEN_BONUS:
            func_80028808();
            break;
        case SCREEN_OVER:
            func_800287C4();
            break;
    }
}

void func_800288C0() {
    func_8001A8E8();
}

s32 func_800288E0() {
    D_800606D0 = 0;
    func_8002BE34(TIME);
    if (!func_8001A558(func_8001D390(29), D_8008DB78, sizeof(D_8008DB78))) {
        return 0;
    }
    if (!func_8001A558(func_8001D3D4(29), D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    if (!func_8001A870(D_8008DB78, D_80095378)) {
        return 0;
    }
    if (!func_8001A558(func_8001D418(29), D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    if (!func_80019C54(D_80095378, sizeof(D_80095378))) {
        return 0;
    }
    D_80060658 = (Sprite*)&D_80150BF0;
    D_80060724 = SCREEN_TITLE;
    func_80028844();
    func_8002867C();
    return 1;
}

/* Find a free sprite. */
s32 func_80028A10(u32* sprite) {
    u32 i;
    s32 found;

    *sprite = 0;
    for (i = FIRST_FREE, found = 0; !found && i < 256; i++) {
        if (i == D_8006065C) {
            *sprite = i;
            D_8006065C++;
            found = 1;
        } else if (D_80060658[i].kind == KIND_NONE) {
            *sprite = i;
            found = 1;
        }
    }
    return found;
}

/* A random place at the edge of the screen. */
void func_80028A90(s32* x, s32* y, u16* direction, u16* side) {
    *side = func_8002BE40(4);
    switch (*side) {
        case 0:
            *y = -5;
            *x = func_8002BE40(190) + 120;
            *direction = 4;
            break;
        case 1:
            *x = 325;
            *y = func_8002BE40(220) + 10;
            *direction = 2;
            break;
        case 2:
            *y = 245;
            *x = func_8002BE40(300) + 10;
            *direction = 0;
            break;
        case 3:
            *x = -5;
            *y = func_8002BE40(190) + 120;
            *direction = 6;
            break;
    }
}

/* Add smoke of a burning insect. */
s32 func_80028BB0(s32 x, s32 y, s32 insect) {
    u32 i;
    s32 r;

    r = 0;
    if (func_80028A10(&i)) {
        D_80060658[insect].burning = 1;
        D_80060658[i].kind = KIND_SMOKE;
        D_80060658[i].x = x;
        D_80060658[i].y = y;
        D_80060658[i].depth = 950;
        switch (D_80060658[insect].state) {
            case 4:
            case 5:
            case 6:
            case 8:
                D_80060658[i].dx = 0;
                D_80060658[i].dy = FIXED(-1);
                break;
            default:
                D_80060658[i].dx = D_80060658[insect].dx / 8;
                D_80060658[i].dy = D_80060658[insect].dy / 8;
                break;
        }
        SET_ANIM(D_80060658[i], &D_8004B0FC)
        r = 1;
    }
    return r;
}

/* Add smoke of the magnifying glass. */
s32 func_80028D28(s32 x, s32 y) {
    u32 i;
    s32 r;

    r = 0;
    if (func_80028A10(&i)) {
        D_80060658[i].kind = KIND_SMOKE;
        D_80060658[i].x = x;
        D_80060658[i].y = y;
        D_80060658[i].depth = 950;
        D_80060658[i].dx = 0x2000;
        D_80060658[i].dy = -0x4000;
        SET_ANIM(D_80060658[i], &D_8004B0FC)
        r = 1;
    }
    return r;
}

void func_80028DE4(s32 i) {
    D_80060658[i].kind = KIND_NONE;
}

/* Add a bomb that moves to the others. */
s32 func_80028E00(s32 x, s32 y) {
    u32 i;
    s32 r;

    r = 0;
    if (func_80028A10(&i)) {
        D_8006067C = 1;
        D_80060658[i].kind = KIND_NEW_BOMB;
        D_80060658[i].x = x;
        D_80060658[i].y = y;
        D_80060658[i].depth = 2000;
        D_80060658[i].anim = &D_8004AD7C;
        D_80060658[i].frame = 0;
        D_80060658[i].timer = 15;
        D_8006066C = i;
        D_80060658[i].dx = (FIXED((s32)D_800606A0 * 30 + 20) - x) / 15;
        r = 1;
        D_80060658[i].dy = (FIXED(230) - y) / 15;
    }
    return r;
}

void func_80028F08(s32 i) {
    D_8006067C = 0;
    D_800606A0++;
    D_80060658[i].kind = KIND_NONE;
}

/* Add an insect. */
s32 func_80028F34(s32 kind, u16 direction, s32 carrying, s32 x, s32 y, u16 side, u16 state) {
    u32 i;
    s32 r;
    u16 anim;
    Anim** anims;

    r = 0;
    if (func_80028A10(&i)) {
        anims = D_8004B5BC[kind];
        D_80060658[i].side = side;
        D_80060658[i].direction = direction;
        D_80060658[i].kind = kind;
        D_80060658[i].x = FIXED(x);
        D_80060658[i].y = FIXED(y);
        D_80060658[i].depth = 610;
direction = (u16)direction + (carrying ? 8 : 0);
        D_80060658[i].dx = FIXED(D_8004B320[(u16)direction].dx);
        D_80060658[i].dy = FIXED(D_8004B320[(u16)direction].dy);
        SET_ANIM(D_80060658[i], anims[(u16)direction])
        if (carrying) {
            D_80060658[i].carrying = 8;
        } else {
            D_80060658[i].carrying = 0;
        }
        D_80060658[i].state = state;
        D_80060658[i].heat = 0;
        D_80060658[i].burning = 0;
        D_80060658[i].inCorner = 0;
        D_800606A8++;
        D_800779E0[kind]++;
        r = 1;
    }
    return r;
}

/* Remove an insect. */
void func_800290F8(s32 i) {
    D_800606A8--;
    D_800779E0[D_80060658[i].kind]--;
    D_80060658[i].burning = 0;
    D_80060658[i].kind = KIND_NONE;
}

/* Send an insect back to the side it came from. */
void func_80029144(s32 i) {
    Anim** anims;

    switch (D_80060658[i].side) {
        case 0:
            D_80060658[i].direction = 4;
            break;
        case 1:
            D_80060658[i].direction = 2;
            break;
        case 2:
            D_80060658[i].direction = 0;
            break;
        case 3:
            D_80060658[i].direction = 6;
            break;
    }
anims = D_8004B5BC[D_80060658[i].kind];
    D_80060658[i].dx = FIXED(D_8004B320[D_80060658[i].direction].dx);
    D_80060658[i].dy = FIXED(D_8004B320[D_80060658[i].direction].dy);
    SET_ANIM(D_80060658[i], anims[D_80060658[i].direction])
}

/* Turn an insect around. */
void func_80029244(s32 i) {
    Anim** anims;
    s16 r;
    s16 q;

    r = func_8002BE40(3); D_80060658[i].direction = D_80060658[i].direction + (r - 1);
    if (D_80060658[i].direction < 0) {
        D_80060658[i].direction = 7;
    }
    if (D_80060658[i].direction >= 8) {
        D_80060658[i].direction = 0;
    }
    D_80060658[i].direction += 4;
    if (D_80060658[i].direction >= 8) {
        D_80060658[i].direction &= 7;
    }
anims = D_8004B5BC[D_80060658[i].kind];
    D_80060658[i].dx = FIXED(D_8004B320[D_80060658[i].direction + D_80060658[i].carrying].dx);
    D_80060658[i].dy = FIXED(D_8004B320[D_80060658[i].direction + D_80060658[i].carrying].dy);
    SET_ANIM(D_80060658[i], anims[D_80060658[i].direction + D_80060658[i].carrying])
    D_80060658[i].x += D_80060658[i].dx;
    D_80060658[i].y += D_80060658[i].dy;
}

/* Add an insect at a random place. */
void func_800293B8(s32 kind) {
    s32 x, y;
    u16 direction;
    u16 side;

    func_80028A90(&x, &y, &direction, &side);
    func_80028F34(kind, direction, 0, x, y, side, STATE_ATTACK);
}

/* Is a sprite out of the screen? */
s32 func_8002941C(s32 i) {
    if (D_80060658[i].x < FIXED(-10) || D_80060658[i].x > FIXED(330) || D_80060658[i].y < FIXED(-10) ||
        D_80060658[i].y > FIXED(250)) {
        return 1;
    }
    return 0;
}

/* Change the direction of an insect at random. */
void func_80029470(s32 i) {
    s16 direction;
    Anim** anims;


    direction = func_8002BE40(3) - 1 + D_80060658[i].direction;
    if (direction < 0) {
        direction = 7;
    }
    if (direction >= 8) {
        direction = 0;
    }
anims = D_8004B5BC[D_80060658[i].kind];
    D_80060658[i].direction = direction;
    direction += D_80060658[i].carrying;
    D_80060658[i].dx = FIXED(D_8004B320[direction].dx);
    D_80060658[i].dy = FIXED(D_8004B320[direction].dy);
    D_80060658[i].anim = anims[direction];
}

/* Run a frame of an insect. */
void func_80029554(s32 i) {
    s32 ended;
    s32 advanced;
    s32 food;
    Anim** anims;
    Anim* anim;

    ended = 0;
    advanced = 0;
    D_80060658[i].timer--;
    if (D_80060658[i].timer == 0) {
        D_80060658[i].frame++;
        if (D_80060658[i].frame == D_80060658[i].anim->count) {
            D_80060658[i].frame = 0;
            D_80060658[i].timer = D_80060658[i].anim->durations[0];
            ended = 1;
        } else {
            D_80060658[i].timer = D_80060658[i].anim->durations[D_80060658[i].frame];
            advanced = 1;
        }
    }
    D_80060658[i].x += D_80060658[i].dx;
    D_80060658[i].y += D_80060658[i].dy;
    if (D_80060658[i].state != STATE_GHOST) {
        if (D_80060658[i].heat > 5) {
            if (D_80060658[i].burning != 0) {
                if (D_80060658[i].heat > 200 && D_80060658[i].state != STATE_BURN &&
                       D_80060658[i].state != STATE_BURNT) {
                D_800606D4 += D_8004B5D4[D_80060658[i].kind];
                if (D_80060658[i].state == STATE_CARRY) {
                    food = D_80060658[i].other;
                    D_80060658[food].state = STATE_FOOD;
                    D_80060658[food].depth = 600;
                    if (!func_80028340(D_8004B614, 10) && func_8002BE40(3) == 1) {
                        func_800283AC(D_8004B608[func_8002BE40(3)], 0, 0);
                    }
                } else {
                    if (!func_80028340(D_8004B614, 10) && func_8002BE40(3) == 1) {
                        func_800283AC(D_8004B5FC[func_8002BE40(3)], 0, 0);
                    }
                }
anims = D_8004B5BC[D_80060658[i].kind];
                D_80060658[i].burning = 0;
                D_80060658[i].state = STATE_BURN;
                D_80060658[i].dx = 0;
                D_80060658[i].dy = 0;
                SET_ANIM(D_80060658[i], anims[16])
                D_80060658[i].depth = 605;
                ended = 0;
                if (D_80060658[i].kind == KIND_FLY) {
                    if (D_800606A0 < 10) {
                        func_80028E00(D_80060658[i].x, D_80060658[i].y);
                    }
                    D_80060658[i].kind = 4;
                    anim = D_8004B52C[16];
                    D_80060658[i].anim = anim;
                    D_80060658[i].timer = anim->durations[0];
                }
            } else {
                D_80060658[i].smokeTimer--;
                if (D_80060658[i].smokeTimer == 0) {
                    D_80060658[i].smokeTimer = 6;
                    func_80028BB0(D_80060658[i].x, D_80060658[i].y, i);
                }
            }
            } else {
                D_80060658[i].smokeTimer = 6;
                func_80028BB0(D_80060658[i].x, D_80060658[i].y, i);
            }
        } else {
            D_80060658[i].burning = 0;
        }
    }
    switch (D_80060658[i].state) {
        case STATE_ATTACK:
            if (!func_8002941C(i)) {
                if (ended && !D_80060658[i].inCorner) {
                    func_80029470(i);
                }
            } else {
                func_800290F8(i);
            }
            break;
        case STATE_CARRY:
            food = D_80060658[i].other;
            D_80060658[food].x = D_80060658[i].x;
            D_80060658[food].y = D_80060658[i].y;
            if (func_8002941C(i)) {
                D_80060658[food].state = STATE_GONE;
                D_80060658[food].x = FIXED(-500);
                D_80060658[food].y = FIXED(-500);
                func_800290F8(i);
                D_800606A4--;
            }
            break;
        case STATE_BURN:
            if (ended) {
anims = D_8004B5BC[D_80060658[i].kind];
                D_80060658[i].state = STATE_BURNT;
                D_80060658[i].dx = 0;
                D_80060658[i].dy = 0;
                SET_ANIM(D_80060658[i], anims[17])
            }
            break;
        case STATE_BURNT:
            if (ended) {
anims = D_8004B5BC[D_80060658[i].kind];
                D_80060658[i].state = STATE_GHOST;
                D_80060658[i].dx = FIXED(D_8004B320[D_80060658[i].direction + 8].dx);
                D_80060658[i].dy = FIXED(D_8004B320[D_80060658[i].direction + 8].dy);
                SET_ANIM(D_80060658[i], anims[D_80060658[i].direction + 8])
                D_80060658[i].carrying = 8;
                D_80060658[i].depth = 610;
            }
            break;
        case STATE_GHOST:
            if (func_8002941C(i)) {
                func_800290F8(i);
            }
            break;
        case STATE_STUNNED:
            D_80060658[i].stunTimer--;
            if (D_80060658[i].stunTimer == 0) {
                D_80060658[i].state = D_80060658[i].oldState;
                D_80060658[i].anim = D_80060658[i].oldAnim;
                D_80060658[i].frame = D_80060658[i].oldFrame;
                D_80060658[i].timer = D_80060658[i].oldTimer;
                D_80060658[i].dx = FIXED(D_8004B320[D_80060658[i].direction + D_80060658[i].carrying].dx);
                D_80060658[i].dy = FIXED(D_8004B320[D_80060658[i].direction + D_80060658[i].carrying].dy);
                D_80060658[i].depth = 610;
            } else if (advanced && D_80060658[i].frame == 13) {
                D_80060658[i].frame = 4;
                D_80060658[i].timer = D_80060658[i].anim->durations[4];
            }
            break;
    }
}

void func_80029C08(s32 i) {
    func_80029554(i);
}

void func_80029C28(s32 i) {
    func_80029554(i);
}

void func_80029C48(s32 i) {
    func_80029554(i);
}

void func_80029C68(s32 i) {
    D_800606D8++;
    func_80029554(i);
}

/* Run a frame of a new bomb. */
void func_80029C94(s32 i) {
    D_80060658[i].x += D_80060658[i].dx;
    D_80060658[i].y += D_80060658[i].dy;
    D_80060658[i].timer--;
    if (D_80060658[i].timer == 0) {
        func_80028F08(i);
    }
}

/* Run a frame of smoke. */
void func_80029CFC(s32 i) {
    D_80060658[i].x += D_80060658[i].dx;
    D_80060658[i].y += D_80060658[i].dy;
    D_80060658[i].timer--;
    if (D_80060658[i].timer == 0) {
        D_80060658[i].frame++;
        if (D_80060658[i].frame == D_80060658[i].anim->count) {
            func_80028DE4(i);
        } else {
            D_80060658[i].timer = D_80060658[i].anim->durations[D_80060658[i].frame];
        }
    }
}

/* Run a frame of the bomb, which stuns the insects. */
void func_80029DA4(s32 bomb) {
    u32 i;
    s32 food;
    Anim** anims;

    switch (D_80060658[bomb].state) {
        case 1:
            D_80060658[bomb].dx = -0x8000;
            D_80060658[bomb].dy = FIXED(-4);
            D_80060658[bomb].state = 2;
            D_80060678 = 100;
            D_80060674 += 5;
            break;
        case 2:
            D_80060658[bomb].x += D_80060658[bomb].dx;
            D_80060658[bomb].y += D_80060658[bomb].dy;
            D_80060658[bomb].dy += 0x2000;
            if (D_80060658[bomb].y < FIXED(20)) {
                D_80060658[bomb].dx = 0x8000;
                D_80060658[bomb].dy = FIXED(7);
                D_80060658[bomb].state = 3;
            }
            break;
        case 3:
            D_80060658[bomb].x += D_80060658[bomb].dx;
            D_80060658[bomb].y += D_80060658[bomb].dy;
            D_80060658[bomb].dy += 0x2000;
            if (D_80060658[bomb].y >= FIXED(75)) {
                D_80060658[bomb].x = FIXED(40);
                D_80060658[bomb].y = FIXED(75);
                D_80060658[bomb].state = 4;
                D_800606DC = 6;
                D_800606C8 = 0;
                func_800283AC(14, 0, 0);
            }
            break;
        case 4:
            D_800606DC--;
            if (D_800606DC == 0) {
                D_80060658[bomb].state = 0;
                D_800606C4 = 0;
                D_800606C8 = 0;
                for (i = FIRST_FREE; i < D_8006065C; i++) {
                    if (D_80060658[i].kind < 6 && D_80060658[i].kind != KIND_NONE) {
                        D_80060658[i].stunTimer = func_8002BE40(200) + 360;
                        anims = D_8004B5BC[D_80060658[i].kind];
                        if (D_80060658[i].state != STATE_STUNNED) {
                            if (D_80060658[i].state == STATE_CARRY) {
                                food = D_80060658[i].other;
                                D_80060658[i].depth = 610;
                                D_80060658[food].state = STATE_FOOD;
                                D_80060658[food].depth = 600;
                            }
                            D_80060658[i].burning = 0;
                            D_80060658[i].dx = 0;
                            D_80060658[i].dy = 0;
                            D_80060658[i].oldState = STATE_ATTACK;
                            D_80060658[i].oldAnim = D_80060658[i].anim;
                            D_80060658[i].oldFrame = D_80060658[i].frame;
                            D_80060658[i].oldTimer = D_80060658[i].timer;
                            D_80060658[i].anim = anims[17];
                            D_80060658[i].frame = 0;
                            D_80060658[i].timer = D_80060658[bomb].anim->durations[0] + func_8002BE40(4);
                            D_80060658[i].state = STATE_STUNNED;
                            D_80060658[i].depth = 605;
                        } else {
                            D_80060658[i].burning = 0;
                            D_80060658[i].dx = 0;
                            D_80060658[i].dy = 0;
                            D_80060658[i].oldState = STATE_GHOST;
                            D_80060658[i].oldAnim = anims[D_80060658[i].direction + 8];
                            D_80060658[i].oldFrame = 0;
                            D_80060658[i].oldTimer = D_80060658[bomb].anim->durations[0];
                            D_80060658[i].anim = anims[17];
                            D_80060658[i].frame = 0;
                            D_80060658[i].timer = D_80060658[bomb].anim->durations[0] + func_8002BE40(4);
                            D_80060658[i].carrying = 8;
                            D_80060658[i].state = STATE_STUNNED;
                            D_80060658[i].depth = 605;
                        }
                    }
                }
            } else {
                D_8005F6C8 = 0;
                if (D_800606DC & 1) {
                    D_800606C8 = D_800606C8 == 0 ? -8 : 0;
                }
            }
            break;
    }
}

/* Does an insect touch food? */
s32 func_8002A160(s32 insect, u32* food) {
    VnmRect* box;
    VnmRect* box2;
    Sprite* s;
    s32 ax0, ax1, ay0, ay1;
    s32 x0, x1, y0, y1;
    u32 i;
    s32 found;

    found = 0;
    if (D_80060658[insect].kind < 5 && D_80060658[insect].kind != KIND_NONE) {
        box = D_80060658[insect].anim->hitboxes[D_80060658[insect].frame];
        ax0 = (D_80060658[insect].x >> 16) + box->x;
        ax1 = ax0 + box->w;
        ay0 = (D_80060658[insect].y >> 16) + box->y;
        ay1 = ay0 + box->h;
        for (i = FIRST_FOOD; !found && i < FIRST_FREE; i++) {
            s = (Sprite*)(i * sizeof(Sprite) + (u32)D_80060658);
            box2 = D_80060658[insect].anim->hitboxes[s->frame];
            x0 = (s->x >> 16) + box2->x;
            x1 = x0 + box2->w;
            y0 = (s->y >> 16) + box2->y;
            y1 = y0 + box2->h;
            if (s->state == STATE_FOOD && x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0) {
                found = 1;
                *food = i;
            }
        }
    }
    return found;
}

/* Is the magnifying glass on an insect? */
s32 func_8002A288(s32 i) {
    VnmRect* box;
    VnmRect* box2;
    s32 ax0, ax1, ay0, ay1;
    s32 x0, x1, y0, y1;
    s32 r;

    r = 0;
    if (D_80060658[i].kind < 6 && D_80060658[i].kind != KIND_NONE) {
        box = D_80060658[0].anim->hitboxes[0];
        ax0 = D_80060658[0].x + box->x;
        ax1 = ax0 + box->w;
        ay0 = D_80060658[0].y + box->y;
        ay1 = ay0 + box->h;
        box2 = D_80060658[i].anim->hitboxes[D_80060658[i].frame];
        x0 = (D_80060658[i].x >> 16) + box2->x;
        x1 = x0 + box2->w;
        y0 = (D_80060658[i].y >> 16) + box2->y;
        y1 = y0 + box2->h;
        if (x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0) {
            r = 1;
        }
    }
    return r;
}

/* Is the magnifying glass on a sprite? */
s32 func_8002A364(s32 i) {
    VnmRect* box;
    VnmRect* box2;
    s32 ax0, ax1, ay0, ay1;
    s32 x0, x1, y0, y1;
    s32 r;

    r = 0;
    box = D_80060658[0].anim->hitboxes[0];
    ax0 = D_80060658[0].x + box->x;
    ax1 = ax0 + box->w;
    ay0 = D_80060658[0].y + box->y;
    ay1 = ay0 + box->h;
    box2 = D_80060658[i].anim->hitboxes[D_80060658[i].frame];
    x0 = (D_80060658[i].x >> 16) + box2->x;
    x1 = x0 + box2->w;
    y0 = (D_80060658[i].y >> 16) + box2->y;
    y1 = y0 + box2->h;
    if (x1 >= ax0 && ax1 >= x0 && y1 >= ay0 && ay1 >= y0) {
        r = 1;
    }
    return r;
}

/* Did an insect enter the corner the bomb stands in? */
s32 func_8002A428(s32 i) {
    s32 r;
    u32 x, y;

    r = 0;
    if (D_80060658[i].kind < 6 && D_80060658[i].kind != KIND_NONE) {
        x = D_80060658[i].x >> 16;
        y = D_80060658[i].y >> 16;
        if (x < 110 && y < 110) {
            if (!D_80060658[i].inCorner) {
                D_80060658[i].inCorner = 1;
                r = 1;
            }
        } else {
            D_80060658[i].inCorner = 0;
        }
    }
    return r;
}

/* Run a frame of the sprites. */
void func_8002A4B4(s32 buttons) {
    u32 i;
    u32 food;
    s32 sound;

    for (i = FIRST_FREE; i < D_8006065C; i++) {
        if (D_80060658[i].kind != KIND_NONE) {
            if ((buttons & 1) && func_8002A288(i)) {
                D_80060658[i].heat += 100;
            }
            if (D_80060658[i].state == STATE_ATTACK && func_8002A160(i, &food)) {
                D_80060658[i].state = STATE_GRAB;
                D_80060658[i].other = food;
                D_80060658[food].state = STATE_GRABBED;
                D_80060658[food].depth = 620;
                D_80060658[food].other = i;
                D_80060658[i].state = STATE_CARRY;
                D_80060658[food].state = STATE_CARRIED;
                D_80060658[food].anim = D_8004B3A0[food - FIRST_FOOD].carried;
                func_80029144(i);
                if (func_8002BE40(3) == 1) {
                    sound = D_8004B5EC[func_8002BE40(4)];
                    if (!func_80028340(D_8004B614, 10)) {
                        func_800283AC(sound, 0, 0);
                    }
                }
            }
            if (func_8002A428(i)) {
                func_80029244(i);
            }
            if (D_80060658[i].heat != 0) {
                D_80060658[i].heat--;
                if (!func_80028320(13)) {
                    func_800283AC(13, 0, 0);
                }
            }
            switch (D_80060658[i].kind) {
                case 1:
                    func_80029554(i);
                    break;
                case 2:
                    func_80029C08(i);
                    break;
                case 3:
                    func_80029C28(i);
                    break;
                case 4:
                    func_80029C48(i);
                    break;
                case KIND_FLY:
                    func_80029C68(i);
                    break;
                case KIND_SMOKE:
                    func_80029CFC(i);
                    break;
                case KIND_NEW_BOMB:
                    func_80029C94(i);
                    break;
            }
        }
    }
}

#define MOVE_CURSOR(_x, _y)          \
    D_80060658[0].x = _x;            \
    D_80060658[0].y = _y;            \
    if (D_80060658[0].x >= 320) {    \
        D_80060658[0].x = 319;       \
    }                                \
    if (D_80060658[0].y >= 240) {    \
        D_80060658[0].y = 239;       \
    }                                \
    if (D_80060658[0].x < 0) {       \
        D_80060658[0].x = 0;         \
    }                                \
    if (D_80060658[0].y < 0) {       \
        D_80060658[0].y = 0;         \
    }

/* Run a frame of the game. */
s32 func_8002A750(s32 x, s32 y, s32 buttons) {
    u32 odds[4];
    u32 i;
    u32 best;
    s32 kind;

    D_8006069C--;
    if (D_8006069C == 0) {
        D_8006069C = 58;
        D_80060698--;
    }
    MOVE_CURSOR(x, y)
if (D_80060698 != 0) {
if (D_800606A4 != 0) {
    if ((buttons & 2) && (D_800606A0 != 0 || D_8006067C) && D_80060658[2].state == 0) {
        if (D_8006067C) {
            func_80028F08(D_8006066C);
        }
        D_800606A0--;
        D_80060658[2].state = 1;
    }
    if ((buttons & 1) && D_80060658[2].state == 0 && func_8002A364(2)) {
        if (!func_80028340(D_8004B614, 10) && func_8002BE40(10) == 1) {
            func_800283AC(16, 0, 0);
        }
        func_80028D28(FIXED(D_80060658[0].x), FIXED(D_80060658[0].y));
    }
    if (D_800606D8 != 0) {
        D_800606D8--;
        if (D_800606D8 == 0) {
            D_800606D8 = func_8002BE40(150) + 500;
            func_800293B8(KIND_FLY);
        }
    }
    if (D_80060678 != 0) {
        D_80060678--;
    }
    if (D_800606A8 < 52 && func_8002BE40(D_80060678) == 0) {
        D_80060678 = D_80060674;
        for (i = 0; i < 4; i++) {
            odds[i] = func_8002BE40(D_800779F4[i] - D_800779E0[i]);
        }
        kind = 0;
        for (i = 0, best = 0; i < 4; i++) {
            if (odds[i] > best) {
                best = odds[i];
                kind = i + 1;
            }
        }
        if (kind != 0) {
            func_800293B8(kind);
        }
    }
    func_8002A4B4(buttons);
    func_80029DA4(2);
    D_80060670--;
    if (D_80060670 == 0) {
        D_80060670 = 140;
        if (D_80060674 > 20) {
            D_80060674--;
        }
    }
} else {
D_80060724 = SCREEN_OVER;
func_80028844();
func_8002867C();
D_8005F6C8 = 0;
}
} else {
D_80060724 = SCREEN_BONUS;
func_80028844();
func_8002867C();
D_8005F6C8 = 0;
}
return 1;
}

/* Run a frame of the bonus screen. */
s32 func_8002AAE4(s32 x, s32 y, s32 buttons) {
    u32 i;
    u32 j;
    s32 found;

    MOVE_CURSOR(x, y)
    if (D_80060684 != 0) {
        D_80060684--;
        if (D_80060684 == 0) {
            D_80060688 = 150;
            func_800283AC(15, 0, 1);
        }
    } else if (D_80060688 != 0) {
        D_80060688--;
        if (D_80060688 == 0) {
            D_8006068C = 150;
        } else if (D_800606CC != 0) {
            D_80060688++;
            D_800606D4++;
            D_800606CC--;
            if (D_800606CC == 0) {
                func_800283D0(15);
                D_80060694 = 10;
                D_80060690 = 40;
                D_80060688 = (10 - D_800606A4) * 10 + 30;
            }
        } else {
            D_80060690--;
            if (D_80060690 == 0) {
                D_80060690 = D_80060694;
                i = FIRST_FOOD;
                found = 0;
                j = 0;
                while (!found && i < FIRST_FREE) {
                    if (D_80060658[i].state == STATE_GONE) {
                        found = 1;
                        D_80060658[i].x = FIXED(D_8004B3A0[j].x);
                        D_80060658[i].y = FIXED(D_8004B3A0[j].y);
                        D_80060658[i].anim = D_8004B3A0[j].anim;
                        D_80060658[i].frame = 0;
                        D_80060658[i].timer = D_80060658[0].anim->durations[0];
                        D_80060658[i].state = STATE_FOOD;
                        D_80060658[i].heat = 0;
                        D_80060658[i].depth = 600;
                        D_800606A4++;
                        func_800283AC(15, 0, 0);
                    }
                    i++;
                    j++;
                }
            }
        }
    } else if (D_8006068C != 0) {
        if ((buttons & 0xC) || --D_8006068C == 0) {
            func_80019908();
            func_8001993C();
            D_8006069C = 58;
            D_80060698 = 30;
            D_80060724 = SCREEN_PLAY;
            D_80060680++;
            D_8005F6C8 = 0;
        }
    }
    return 1;
}

/* Run a frame of the title screen. */
s32 func_8002ADB8(s32 x, s32 y, s32 buttons) {
    u32 i;

    MOVE_CURSOR(x, y)
    if (buttons & 0xC) {
        D_80060724 = SCREEN_PLAY;
        func_8002867C();
        func_80028844();
        func_80019908();
        D_8005F6C8 = 0;
        func_800283AC(1, 0, 0);
        return 1;
    }
    for (i = 0; i < D_8006065C; i++) {
        if (D_80060658[i].kind == KIND_TITLE) {
            D_80060658[i].timer--;
            if (D_80060658[i].timer == 0) {
                D_80060658[i].frame++;
                if (D_80060658[i].frame >= D_80060658[i].anim->count) {
                    D_80060658[i].frame = 0;
                    D_80060658[i].timer = D_80060658[i].anim->durations[0];
                } else {
                    D_80060658[i].timer = D_80060658[i].anim->durations[D_80060658[i].frame];
                }
            }
        }
    }
    return 1;
}

/* Run a frame of the game over screen. */
s32 func_8002AF3C() {
    if (D_80060668) {
        if (!func_80028320(9)) {
            D_80060664 = 600;
            D_80060668 = 0;
        }
    } else {
        D_80060664--;
        if (D_80060664 <= 0) {
            return 0;
        }
    }
    return 1;
}

s32 func_8002AF9C(s32 x, s32 y, s32 buttons) {
    s32 r;

    switch (D_80060724) {
        case SCREEN_TITLE:
            r = func_8002ADB8(x, y, buttons);
            break;
        case SCREEN_PLAY:
            r = func_8002A750(x, y, buttons);
            break;
        case SCREEN_BONUS:
            r = func_8002AAE4(x, y, buttons);
            break;
        case SCREEN_OVER:
            r = func_8002AF3C();
            break;
    }
    return r;
}

/* Draw a number. */
s32 func_8002B01C(DrawSprite* list, u32 value, s32 x, s32 y, u32* count) {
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
                DRAW(list, n, D_8004B21C.sprites[digit], x, y, 2000)
                n++;
                x += 10;
                value -= digit * unit;
                started = 1;
            } else if (started) {
                DRAW(list, n, D_8004B21C.sprites[0], x, y, 2000)
                n++;
                x += 10;
            }
            unit /= 10;
        }
    } else {
        DRAW(list, n, D_8004B21C.sprites[0], x, y, 2000)
        n++;
        x += 10;
    }
    *count = n;
    return x;
}

/* Add the sprites of the game to a list. */
s32 func_8002B174(DrawSprite* list, u32* count) {
    u32 n;
    u32 i;
    s32 x;

    n = 0;
    if (D_8004B314 != 0) {
        DRAW(list, n, D_8004B314, D_800606C4, D_800606C8, 0)
        n++;
    }
    for (i = 1; i < D_8006065C; i++) {
        if (D_80060658[i].kind != KIND_NONE) {
            DRAW(list, n, D_80060658[i].anim->sprites[D_80060658[i].frame], D_800606C4 + (D_80060658[i].x >> 16),
                 D_800606C8 + (D_80060658[i].y >> 16), D_80060658[i].depth)
            n++;
        }
    }
    DRAW(list, n, D_8004B1BC.sprites[0], 5, 18, 2000)
    n++;
    func_8002B01C(list, D_800606D4, 68, 32, &n);
    DRAW(list, n, D_8004B1FC.sprites[0], 230, 18, 2000)
    n++;
    func_8002B01C(list, D_80060698, 280, 32, &n);
    x = 20;
    for (i = 0; i < D_800606A0; i++) {
        DRAW(list, n, D_8004AD7C.sprites[0], x, 230, 2000)
        n++;
        x += 30;
    }
    *count = n;
    return 1;
}

/* Draw the magnifying glass, and what is behind it enlarged. */
s32 func_8002B404(DrawSprite* list, u32* count) {
    RECT screen;
    RECT rect;
    POLY_FT4 poly;
    u32 ot;
    s32 x, y;
    s32 x0, y0, x1, y1;

    x = D_80060658[0].x;
    y = D_80060658[0].y;
    x0 = x - 28;
    y0 = y - 28;
    func_80018A64(&screen);
    rect.x = screen.x + x0 + 14;
    rect.y = screen.y + y0 + 14;
    rect.w = rect.h = 28;
    DrawSync(0);
    MoveImage(&rect, 960, 256);
    SetPolyFT4(&poly);
    SetSemiTrans(&poly, 0);
    SetShadeTex(&poly, 1);
    x1 = x + 28;
    y1 = y + 28;
    setXY4(&poly, x0, y0, x1, y0, x0, y1, x1, y1);
    setUV4(&poly, 0, 0, 28, 0, 0, 28, 28, 28);
    setRGB0(&poly, 128, 128, 128);
    poly.tpage = GetTPage(2, 0, 960, 256);
    ClearOTag(&ot, 1);
    AddPrim(&ot, &poly);
    DrawSync(0);
    DrawOTag(&ot);
    DrawSync(0);
    DRAW(list, 0, D_80060658[0].anim->sprites[0], D_80060658[0].x, D_80060658[0].y, D_80060658[0].depth)
    DRAW(list, 1, D_80060658[0].anim->sprites[1], D_80060658[0].x, D_80060658[0].y, D_80060658[0].depth)
    DRAW(list, 2, D_80060658[0].anim->sprites[2], D_80060658[0].x, D_80060658[0].y, D_80060658[0].depth)
    *count = 3;
    return 1;
}

/* Add the sprites of the bonus screen to a list. */
s32 func_8002B664(DrawSprite* list, u32* count) {
    u32 n;

    func_8002B174(list, count);
    n = *count;
    DRAW(list, n, D_8004B23C.sprites[0], 40, 100, 2000)
    n++;
    func_8002B01C(list, D_800606A4, 190, 112, &n);
    func_8002B01C(list, D_800606CC, 258, 112, &n);
    DRAW(list, n, D_8004B25C.sprites[0], 120, 120, 2000)
    n++;
    func_8002B01C(list, D_80060680, 192, 132, &n);
    *count = n;
    return 1;
}

/* Add the sprites of the title screen to a list. */
s32 func_8002B7A0(DrawSprite* list, u32* count) {
    u32 n;
    u32 i;

    n = 0;
    if (D_8004B318 != 0) {
        DRAW(list, n, D_8004B318, 0, 0, 0)
        n++;
    }
    for (i = 0; i < D_8006065C; i++) {
        if (D_80060658[i].kind != KIND_NONE) {
            DRAW(list, n, D_80060658[i].anim->sprites[D_80060658[i].frame], D_80060658[i].x, D_80060658[i].y,
                 D_80060658[i].depth)
            n++;
        }
    }
    *count = n;
    return 1;
}

/* Add the sprites of the game over screen to a list. */
s32 func_8002B88C(DrawSprite* list, u32* count) {
    u32 n;

    func_8002B174(list, count);
    n = *count;
    DRAW(list, n, D_8004B19C.sprites[0], 120, 70, 2000)
    n++;
    DRAW(list, n, D_8004B1DC.sprites[0], 95, 95, 2000)
    n++;
    func_8002B01C(list, D_800606D0, 208, 107, &n);
    *count = n;
    return 1;
}

s32 func_8002B97C() {
 u32 count;

 if (func_8002B174(D_8005F6D0, &count)) {  if (func_8001A014(D_8005F6D0, count, D_80095378)) {     func_8001A4B4();
 if (func_8002B404(D_8005F6D0, &count)) {  if (func_8001A014(D_8005F6D0, count, D_80095378)) { return 1; } } } }
 return 0;
}

s32 func_8002BA18() {
 u32 count;

 if (func_8002B664(D_8005F6D0, &count)) {  if (func_8001A014(D_8005F6D0, count, D_80095378)) {     func_8001A4B4();
 if (func_8002B404(D_8005F6D0, &count)) {  if (func_8001A014(D_8005F6D0, count, D_80095378)) { return 1; } } } }
 return 0;
}

s32 func_8002BAB4() {
 u32 count;

 if (func_8002B7A0(D_8005F6D0, &count)) {  if (func_8001A014(D_8005F6D0, count, D_80095378)) { return 1; } }
 return 0;
}

s32 func_8002BB0C() {
 u32 count;

 if (func_8002B88C(D_8005F6D0, &count)) {  if (func_8001A014(D_8005F6D0, count, D_80095378)) { return 1; } }
 return 0;
}

s32 func_8002BB64() {
    s32 r;

    DrawSync(0);
    switch (D_80060724) {
        case SCREEN_TITLE:
            r = func_8002BAB4();
            break;
        case SCREEN_PLAY:
            r = func_8002B97C();
            break;
        case SCREEN_BONUS:
            r = func_8002BA18();
            break;
        case SCREEN_OVER:
            r = func_8002BB0C();
            break;
    }
    func_8001A4B4();
    return r;
}

s32 func_8002BC04(s32 first) {
    DVECTOR pos;
    u32 frames;
    s32 x, y;
    s32 quit;
    s32 buttons;
    s32 buttons2;
    s32 now;

    quit = 0;
    if (!func_800288E0()) {
        return 0;
    }
    D_80060660 = first;
    D_8005F6C8 = 0;
    func_800283AC(12, 0, 1);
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
            buttons = func_80019908() | func_800199D8();
            buttons2 = func_8001993C();
            buttons = ((u32)(buttons & 0x8000) >> 13 | (buttons & 1)); buttons |= ((u32)(buttons2 & 0x8000) >> 12 | (buttons2 & 1) * 2);
            while (!quit && frames != 0) {
                quit = !func_8002AF9C(x, y, buttons);
                buttons &= ~3;
                frames--;
            }
        }
        if (!quit) {
            quit = !func_8002BB64();
        }
    } while (!quit);
    func_800193FC();
    func_800288C0();
    func_8001A50C();
    return 1;
}
