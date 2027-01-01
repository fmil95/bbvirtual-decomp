#include "game.h"

/* Entry of XALIST.BIN; the first one holds the number of entries. */
typedef struct {
    u16 length; /* in units of 32 sectors */
    u8 file;
    u8 channel;
} XaEntry;

typedef struct {
    s32 sound; /* -1 = free */
    s32 loop;
    s32 delay; /* frames before its state is looked at */
} Voice;

s32 D_8005F7E4 = 0;      /* started */
s32 D_8005F7E8 = -1;     /* VAB id */
XaEntry* D_8005F7EC = NULL; /* list of XA sounds */
XaEntry* D_8005F7F0 = NULL; /* XA sound playing */

static s32 D_800604F8; /* its first sector */
static s32 D_800604FC; /* its last sector */
static s32 D_80060500; /* sector being read */

extern Voice D_8006E368[24];
extern DslFILE D_8006E488[24];

s32 func_8001A65C(u32 num) {
    u8 filter[4];
    u8 mode[4];

    if (D_8005F7EC == NULL || D_8005F7EC->length < num || D_8005F7EC[num].length == 0) {
        return 0;
    }
    mode[0] = 0xC9;
    DsCommand(DslSetmode, mode, 0, -1);
    filter[0] = 1;
    filter[1] = D_8005F7EC[num].channel;
    DsCommand(DslSetfilter, filter, 0, -1);
    DsPacket(0xC8, &D_8006E488[D_8005F7EC[num].file].pos, 0x1B, 0, -1);
    func_8001AD84();
    VSync(0);
    D_80060500 = D_800604F8 = DsPosToInt(&D_8006E488[D_8005F7EC[num].file].pos);
    D_800604FC = D_800604F8 + (D_8005F7EC[num].length << 5);
    D_8005F7F0 = &D_8005F7EC[num];
    D_8005F6C8 = 0;
    return 1;
}

s32 func_8001A7AC() {
    u8 result[16];
    s32 id;

    if (D_8005F7F0 != NULL) {
        D_8005F7F0 = NULL;
        VSync(0);
        D_800604F8 = D_800604FC = 0;
        func_8001ADC0();
        while ((id = DsCommand(DslPause, 0, 0, -1)) == 0) {
        }
        while (DsSync(id, result) == 0) {
        }
    }
    return 1;
}

s32 func_8001A828() {
    u8 result[8]; /* unused */

    D_8005F7F0 = NULL;
    D_800604F8 = D_800604FC = 0;
    func_8001ADC0();
    while (DsCommand(DslPause, 0, 0, -1) == 0) {
    }
    return 1;
}

s32 func_8001A870(u8* vh, u8* vb) {
    if (D_8005F7E8 >= 0) {
        func_8001A8E8();
    }
    D_8005F7E8 = SsVabTransfer(vh, vb, -1, 1);
    SsStart();
    SsSetMVol(127, 127);
    return 1;
}

void func_8001A8E8() {
    func_8001A9F4();
    if (D_8005F7E8 >= 0) {
        SsVabClose(D_8005F7E8);
        SsEnd();
        D_8005F7E8 = -1;
    }
}

/* Is a sound playing? */
s32 func_8001A930(s32 sound) {
    s32 playing = 0;
    s32 i;

    for (i = 0; i < 24; i++) {
        if (D_8006E368[i].sound >= 0 && D_8006E368[i].sound == sound) {
            playing = 1;
            break;
        }
    }
    return playing;
}

/* Stop a sound. */
void func_8001A97C(s32 sound) {
    s32 i;

    for (i = 0; i < 24; i++) {
        if (D_8006E368[i].sound >= 0 && D_8006E368[i].sound == sound) {
            SsUtKeyOffV(i);
            D_8006E368[i].sound = -1;
            break;
        }
    }
}

/* Stop all sounds. */
void func_8001A9F4() {
    s32 i;

    SsUtAllKeyOff(0);
    for (i = 0; i < 24; i++) {
        D_8006E368[i].sound = -1;
    }
    func_8001A7AC();
}

/* Play a sound. */
void func_8001AA3C(s32 sound, s32 loop) {
    s16 voice;

    func_8001AB10();
    voice = SsUtKeyOn(D_8005F7E8, sound, 0, 60, 0, 110, 110);
    if (voice >= 0) {
        D_8006E368[voice].sound = sound;
        D_8006E368[voice].loop = loop;
        D_8006E368[voice].delay = 3;
    }
}

/* DslGetlocP is done. */
void func_8001AAD8(u8 status, u8* result) {
    s32 pos;

    if (status == 2) {
        pos = DsPosToInt((DslLOC*)&result[5]);
        if (pos > 0) {
            D_80060500 = pos;
        }
    }
}

/* Every frame: stop the XA sound at its end, free or repeat finished voices. */
void func_8001AB10() {
    s32 i;
    s32 status;

    if (D_8005F7F0 != NULL) {
        if (D_800604FC <= D_80060500 || D_80060500 < D_800604F8 - 300) {
            func_8001A828();
        } else {
            DsCommand(DslGetlocP, 0, func_8001AAD8, 0);
        }
    }
    for (i = 0; i < 24; i++) {
        if (D_8006E368[i].sound >= 0) {
            if (D_8006E368[i].delay) {
                D_8006E368[i].delay--;
                continue;
            }
            status = SpuGetKeyStatus(1 << i);
            if (status < 4) {
                if (status >= 2) {
                    if (D_8006E368[i].loop) {
                        D_8006E368[i].delay = 3;
                        if (SsUtKeyOnV(i, D_8005F7E8, D_8006E368[i].sound, 0, 60, 0, 110, 110) != i) {
                            D_8006E368[i].sound = -1;
                        }
                    } else {
                        D_8006E368[i].sound = -1;
                    }
                }
            }
        }
    }
}

s32 func_8001AC9C(void* list) {
    s32 i;

    if (!D_8005F7E4) {
        SsInit();
        SsSetTickMode(1);
        for (i = 0; i < 24; i++) {
            D_8006E368[i].sound = -1;
        }
        D_8005F7EC = list;
        for (i = 0; i < 24; i++) {
            DsSearchFile(&D_8006E488[i], func_8001D51C(i));
        }
        D_8005F7E4 = 1;
    }
    return 1;
}

void func_8001AD40(void) {
}

void func_8001AD48() {
    if (D_8005F7E4) {
        func_8001A7AC();
        func_8001A9F4();
        SsSetNoiseOff();
        D_8005F7E4 = 0;
    }
}

/* CD audio on. */
void func_8001AD84() {
    SpuCommonAttr attr;

    attr.mask = 0x2C0;
    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.cd.mix = 1;
    SpuSetCommonAttr(&attr);
}

/* CD audio off. */
void func_8001ADC0() {
    SpuCommonAttr attr;

    attr.mask = 0x2C0;
    attr.cd.mix = 0;
    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    SpuSetCommonAttr(&attr);
}
