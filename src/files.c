#include "game.h"

/* 20.12 fixed point */
typedef s32 Fixed;

s32 D_8005F7FC = 0;

extern char D_800738D8[]; /* file name buffer */

char* func_8001D390(s32 scene) {
    sprintf(D_800738D8, "\\ROOM\\%02d\\SND%.4d.VH;1", scene, scene);
    return D_800738D8;
}

char* func_8001D3D4(s32 scene) {
    sprintf(D_800738D8, "\\ROOM\\%02d\\SND%.4d.VB;1", scene, scene);
    return D_800738D8;
}

char* func_8001D418(s32 scene) {
    sprintf(D_800738D8, "\\ROOM\\%02d\\SPRT%.4d.PST;1", scene, scene);
    return D_800738D8;
}

char* func_8001D45C(s32 scene) {
    sprintf(D_800738D8, "\\ROOM\\%02d\\GAME%.4d.BIN;1", scene, scene);
    return D_800738D8;
}

char* func_8001D4A0(s32 movie) {
    sprintf(D_800738D8, "\\MOV\\VIDEO%.3d.STR;1", movie);
    return D_800738D8;
}

char* func_8001D4E0() {
    sprintf(D_800738D8, "\\XAS\\XALIST.BIN;1");
    return D_800738D8;
}

char* func_8001D51C(s32 num) {
    sprintf(D_800738D8, "\\XAS\\SND%.2d.XAS;1", num);
    return D_800738D8;
}

void func_8001D55C(s32 value, u32* out) {
    *out = value << 12;
}

void func_8001D568(u32 value, u32* out) {
    *out = value >> 12;
}

void func_8001D574(u32 a, u32 b, u32* out) {
    *out = a + b;
}

void func_8001D580(u32 a, u32 b, u32* out) {
    *out = ((long long)a * b) >> 12;
}

void func_8001D5A4(u32 a, u32 b, u32* out) {
    u32 result;

    if (b == 0) {
        result = 0xFFFFF;
    } else {
        result = ((long long)a << 12) / b;
    }
    *out = result;
}

/* Square root of a 20.12 number. */
void func_8001D608(u32 value, u32* out) {
    unsigned long long rest = (unsigned long long)value << 12;
    unsigned long long root = 0;
    unsigned long long bit = 0x4000000000000000LL;
    s32 i = 0;

    while (rest != 0 && i < 32) {
        root >>= 2;
        if (rest >= (root << 2) + bit) {
            rest -= (root << 2) + bit;
            root = (root << 1) + bit;
        } else {
            root <<= 1;
        }
        bit >>= 2;
        i++;
    }
    *out = root >> (32 - i);
}

void func_8001D73C(s32 time) {
    D_8005F7FC = time - VSync(-1);
}

s32 func_8001D770() {
    return VSync(-1) + D_8005F7FC;
}

/* Is any of these sounds playing? */
s32 func_8001D794(s32* sounds, u32 count) {
    s32 playing = 0;
    u32 i;

    for (i = 0; !playing && i < count; i++) {
        playing = func_8001D800(sounds[i]);
    }
    return playing;
}

s32 func_8001D800(s32 sound) {
    return func_8001A930(sound - 1);
}

void func_8001D820(s32 sound, s32 arg1, s32 loop) {
    func_8001AA3C(sound - 1, loop);
}

void func_8001D844(s32 sound) {
    func_8001A97C(sound - 1);
}
