#include "game.h"

/* "PST" sprite modules: sprites made of 8x8 tiles. */

typedef struct {
    u16 w, h; /* in tiles */
    s16 x, y; /* offset */
    s32 map;  /* first entry in the map */
} PstSprite;

typedef struct {
    u8 u, v;
    u8 clut;
    u8 page;
} PstTile;

typedef struct {
    char magic[5];
    u8 loaded; /* offsets are pointers */
    u8 version;
    u8 pad7;
    s32 size;           /* 08 */
    s32 spriteCount;    /* 0C */
    PstSprite* sprites; /* 10 */
    s32 mapCount;       /* 14 */
    u16* map;           /* 18: tile + 1, 0 = empty */
    s32 tileCount;      /* 1C */
    PstTile* tiles;     /* 20 */
    u32 pageCount;      /* 24 */
    u8* pages;          /* 28: 128x256 pairs of texture pages */
    u16 cluts256;       /* 2C */
    u16 cluts16;        /* 2E */
    u32* cluts;         /* 30 */
} PstModule;

typedef struct {
    SPRT_8 sprt;
    DR_TPAGE tpage;
} PstPrim;

typedef struct {
    u32 ot;
    PstPrim* prims;
    u32 count;
} PstBuffer;

typedef void (*PstPrint)(char* fmt, ...);

void func_80019BE0(char* fmt, ...);
void func_80019DE0(PstModule* module);
void func_80019EFC(PstModule* module);

PstBuffer* D_8005F7C8 = NULL; /* buffer being filled */
s32 D_8005F7CC = 0xFF;
PstPrint D_8005F7D0 = func_80019BE0; /* called with errors */

s32 D_80060728; /* last error */

extern PstBuffer D_8006E178[2];
extern u16 D_8006E190[][2]; /* texture page of each page: 4 bit, 8 bit */
extern s16 D_8006E1E8[];    /* CLUT ids */

void func_80019BE0(char* fmt, ...) {
}

s32 func_80019BF8(PstModule* a, PstModule* b) {
    return a->spriteCount - b->spriteCount;
}

s32 func_80019C08(PstModule* module) {
    u32 i;

    for (i = 0; i < 5; i++) {
        if (module->magic[i] != "PSTL"[i]) {
            return 0;
        }
    }
    return module->version == 3;
}

s32 func_80019C54(void* ptr, s32 size) {
    PstModule* module = ptr;
    u8* pages;

    D_80060728 = 0;
    if (module == NULL) {
        D_80060728 = 5;
        D_8005F7D0("%s %s %s is zero", "PST_Error:", "PSTInitModule", "ModulePtr");
        return 0;
    }
    if (!func_80019C08(module)) {
        D_80060728 = 1;
        D_8005F7D0("%s %s Module is not a VnmSpriteModule", "PST_Error:", "PSTInitModule");
        return 0;
    }
    if (!module->loaded) {
        module->loaded = 1;
        module->sprites = (PstSprite*)((u8*)module + (s32)module->sprites);
        module->map = (u16*)((u8*)module + (s32)module->map);
        module->tiles = (PstTile*)((u8*)module + (s32)module->tiles);
        module->pages = (u8*)module + (s32)module->pages;
        module->cluts = (u32*)((u8*)module + (s32)module->cluts);
        func_80019DE0(module);
        func_80019EFC(module);
        pages = module->pages;
        D_8006E178[0].count = D_8006E178[1].count = ((u32)module + size - (u32)pages) / (sizeof(PstPrim) * 2);
        D_8005F7C8 = &D_8006E178[0];
        D_8006E178[0].prims = (PstPrim*)pages;
        D_8006E178[1].prims = D_8006E178[0].prims + D_8006E178[0].count;
        ClearOTag(&D_8006E178[0].ot, 1);
        ClearOTag(&D_8006E178[1].ot, 1);
    }
    return 1;
}

/* Upload the textures. */
void func_80019DE0(PstModule* module) {
    RECT rect;
    s32 i;
    s32 x, y;

    for (i = 0; (u32)i < module->pageCount; i++) {
        x = (i % 11) * 64 + 320;
        y = (i / 11) * 256;
        rect.x = x;
        rect.y = y;
        rect.w = 64;
        rect.h = 256;
        LoadImage(&rect, (u32*)(module->pages + i * 0x8000));
        D_8006E190[i][0] = getTPage(0, 0, x, y);
        D_8006E190[i][1] = getTPage(1, 0, x, y);
    }
}

/* Upload the CLUTs. */
#ifdef NON_MATCHING
void func_80019EFC(PstModule* module) {
    s32 i = 0;
    s32 w = 256;
    RECT rect;
    s32 h = module->cluts256 + (module->cluts16 + 15) / 16;

    rect.x = 0;
    rect.y = 480;
    rect.w = w;
    rect.h = h;
    LoadImage(&rect, module->cluts);
    for (; i < module->cluts256; i++) {
        D_8006E1E8[i] = getClut(0, i + 480);
    }
    for (i = 0; i < module->cluts16; i++) {
        s32 x = (i % 16) * 16;
        s32 y = i / 16 + 480;
        u16 clut = getClut(x, module->cluts256 + y);

        D_8006E1E8[i + module->cluts256] = clut;
    }
}
#else
INCLUDE_ASM("../asm/main/nonmatchings/pst", func_80019EFC);
#endif

/* Draw a list of sprites, which also gets sorted. */
s32 func_8001A014(DrawSprite* list, u32 count, void* ptr) {
    PstModule* module;
    u32 i = 0;
    u32 used = 0;

    if (D_8005F7C8 == NULL) {
        return 0;
    }
    D_80060728 = 0;
    module = ptr;
    if (module == NULL) {
        D_80060728 = 5;
        D_8005F7D0("%s %s %s is zero", "PST_Error:", "PSTDraw", "ModulePtr");
        return 0;
    }
    if (!func_80019C08(module)) {
        D_80060728 = 1;
        D_8005F7D0("%s %s Module is not a VnmSpriteModule", "PST_Error:", "PSTDraw");
        return 0;
    }
    if (!module->loaded) {
        D_80060728 = 2;
        D_8005F7D0("%s %s Module is uninitialized", "PST_Error:", "PSTDraw");
        return 0;
    }
    if (list == NULL) {
        D_80060728 = 5;
        D_8005F7D0("%s %s %s is zero", "PST_Error:", "PSTDraw", "DrawListPtr");
        return 0;
    }
    for (; i < count - 1; i++) {
        s32 depth = list[i].depth;
        u32 best = i;
        u32 j;

        for (j = i + 1; j < count; j++) {
            if (depth < list[j].depth) {
                depth = list[j].depth;
                best = j;
            }
        }
        if (i != best) {
            DrawSprite tmp = list[i];

            list[i] = list[best];
            list[best] = tmp;
        }
    }
    ClearOTag(&D_8005F7C8->ot, 1);
    for (i = 0; i < count; i++) {
        PstSprite* sprite = &module->sprites[list[i].sprite];
        u8 brightness = list[i].brightness;
        s32 x = list[i].x + sprite->x;
        s32 y = list[i].y + sprite->y;
        s32 cell = sprite->map;
        s32 row, col;

        for (row = 0; row < sprite->h; row++) {
            for (col = 0; col < sprite->w; col++, cell++) {
                u16 num = module->map[cell];

                if (num != 0) {
                    PstPrim* prim;
                    PstTile* tile;
                    DR_TPAGE* mode;
                    u32* ot;

                    if (D_8005F7C8->count < used) {
                        break;
                    }
                    prim = &D_8005F7C8->prims[used];
                    tile = &module->tiles[num - 1];
                    used++;
                    setSprt8(&prim->sprt);
                    setRGB0(&prim->sprt, brightness, brightness, brightness);
                    prim->sprt.clut = D_8006E1E8[tile->clut];
                    prim->sprt.u0 = tile->u;
                    prim->sprt.v0 = tile->v;
                    prim->sprt.x0 = x + col * 8;
                    prim->sprt.y0 = y + row * 8;
                    mode = &prim->tpage;
                    setlen(mode, 1);
                    mode->code[0] = 0xE1000000 | (D_8006E190[tile->page][tile->clut < module->cluts256] & 0x9FF);
                    ot = &D_8005F7C8->ot;
                    addPrim(ot, &prim->sprt);
                    addPrim(ot, mode);
                }
            }
        }
    }
    return 1;
}

void func_8001A4B4() {
    if (D_8005F7C8 != NULL) {
        DrawOTag(&D_8005F7C8->ot);
    }
}

void func_8001A4DC() {
    if (D_8005F7C8 != NULL) {
        PstBuffer* buffer = D_8005F7C8;

        if (buffer == &D_8006E178[0]) {
            buffer++;
        }
        D_8005F7C8 = buffer;
    }
}

void func_8001A50C() {
    ClearOTag(&D_8006E178[0].ot, 1);
    ClearOTag(&D_8006E178[1].ot, 1);
}

void func_8001A54C(s32 arg0) {
    D_8005F7CC = arg0;
}

/* Read a file from the disc. */
u32* func_8001A558(char* name, u32* buf, u32 size) {
    DslFILE file;
    u8 result[8];
    s32 left;
    u32 sectors;

    if (DsSearchFile(&file, name) == NULL) {
        return NULL;
    }
    sectors = (file.size + 0x7FF) >> 11;
    if (size < sectors << 11) {
        return NULL;
    }
retry:
    while (DsRead(&file.pos, sectors, buf, 0x80) == 0) {
    }
    while (1) {
        left = DsReadSync(result);
        if (left < 0 && (DsStatus() & DslStatShellOpen)) {
            while (DsSystemStatus() == 2) {
                VSync(0);
            }
            goto retry;
        }
        if (left <= 0) {
            break;
        }
        VSync(0);
    }
    return left >= 0 ? buf : NULL;
}
