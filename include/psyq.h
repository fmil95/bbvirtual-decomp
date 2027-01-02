#ifndef PSYQ_H
#define PSYQ_H

/*
 * The parts of the PsyQ 4.0 library interface the game uses, declared here so
 * that the SDK isn't needed to build.
 */

#include "common.h"

/* ---- LIBC2 ---- */
s32 abs(s32 n); /* inlined by the compiler */
void* bzero();
void* memcpy();
void* memset();
s32 strcmp(const char* a, const char* b);
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, s32 n);
char* strcat(char* dst, const char* src);
s32 sprintf(char* dst, const char* fmt, ...);

/* ---- LIBETC ---- */
s32 VSync(s32 mode);
s32 VSyncCallback(void (*func)());
s32 ResetCallback();
s32 StopCallback();
void PadInit(s32 mode);
s32 PadRead(s32 id);
void PadStop();

/* ---- LIBAPI ---- */
void ChangeClearPAD(s32 val);

/* ---- LIBGPU ---- */
typedef struct
{
    s16 x, y, w, h;
} RECT;

typedef struct
{
    u32 tag;
    u32 code[15];
} DR_ENV;

typedef struct
{
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct
{
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;

typedef struct
{
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_8;

typedef struct
{
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct
{
    u32 tag;
    u32 code[1];
} DR_TPAGE;

typedef struct
{
    unsigned addr : 24;
    unsigned len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

#define setlen(p, _len) (((P_TAG*)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG*)(p))->code = (u8)(_code))
#define setaddr(p, _addr) (((P_TAG*)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG*)(p))->addr)
#ifdef PLATFORM_PC
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, PC_LINK(p))
#else
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#endif
#define getTPage(tp, abr, x, y) \
    ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
#define setSprt8(p) setlen(p, 3), setcode(p, 0x74)
/* clang-format off */
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3)               \
    (p)->x0 = _x0, (p)->y0 = _y0, (p)->x1 = _x1, (p)->y1 = _y1, \
    (p)->x2 = _x2, (p)->y2 = _y2, (p)->x3 = _x3, (p)->y3 = _y3
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3)               \
    (p)->u0 = _u0, (p)->v0 = _v0, (p)->u1 = _u1, (p)->v1 = _v1, \
    (p)->u2 = _u2, (p)->v2 = _v2, (p)->u3 = _u3, (p)->v3 = _v3
/* clang-format on */
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

s32 ResetGraph(s32 mode);
void SetDispMask(s32 mask);
s32 DrawSync(s32 mode);
DRAWENV* PutDrawEnv(DRAWENV* env);
DISPENV* PutDispEnv(DISPENV* env);
DRAWENV* SetDefDrawEnv(DRAWENV* env, s32 x, s32 y, s32 w, s32 h);
DISPENV* SetDefDispEnv(DISPENV* env, s32 x, s32 y, s32 w, s32 h);
s32 ClearImage(RECT* rect, u8 r, u8 g, u8 b);
s32 LoadImage(RECT* rect, u32* p);
s32 MoveImage(RECT* rect, s32 x, s32 y);
void SetPolyFT4(POLY_FT4* p);
void SetSemiTrans(void* p, s32 abe);
void SetShadeTex(void* p, s32 tge);
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void AddPrim(void* ot, void* p);
u32* ClearOTag(u32* ot, s32 n);
void DrawOTag(u32* p);
void FntLoad(s32 tx, s32 ty);
s32 FntOpen(s32 x, s32 y, s32 w, s32 h, s32 isbg, s32 n);
u32* FntFlush(s32 id);

/* ---- LIBGTE ---- */
typedef struct
{
    s16 vx, vy;
} DVECTOR;

/* ---- LIBDS / LIBCD ---- */
typedef struct
{
    u8 minute, second, sector, track;
} DslLOC;

typedef struct
{
    DslLOC pos;
    u32 size;
    char name[16];
} DslFILE;

typedef struct
{
    u8 file, chan;
    u16 pad;
} DslFILTER;

#define DslPause 9
#define DslSetfilter 13
#define DslSetmode 14
#define DslGetlocP 17
#define DslStatShellOpen 0x10

s32 DsInit();
s32 DsSetDebug(s32 level);
void DsFlush();
typedef void (*DslCB)(u8 intr, u8* result);

s32 DsCommand(u8 com, u8* param, DslCB cbsync, s32 count);
s32 DsPacket(u8 mode, DslLOC* pos, u8 com, void (*func)(), s32 count);
s32 DsSync(s32 id, u8* result);
s32 DsStatus();
s32 DsSystemStatus();
s32 DsPosToInt(DslLOC* p);
DslFILE* DsSearchFile(DslFILE* fp, char* name);
s32 DsRead(DslLOC* pos, s32 sectors, u32* buf, s32 mode);
s32 DsReadSync(u8* result);
s32 DsRead2(DslLOC* pos, s32 mode);
void StSetRing(u32* ring, u32 size);
void StUnSetRing();
void StSetStream(u32 mode, u32 start, u32 end, void (*func1)(), void (*func2)());
u32 StFreeRing(u32* base);
u32 StGetNext(u32** addr, u32** header);

/* ---- LIBPRESS ---- */
void DecDCTReset(s32 mode);
s32 DecDCTvlc(u32* bs, u32* buf);
void DecDCTin(u32* buf, s32 mode);
void DecDCTout(u32* buf, s32 size);
s32 DecDCTinSync(s32 mode);
s32 DecDCToutCallback(void (*func)());

/* ---- LIBSND / LIBSPU ---- */
typedef struct
{
    s16 left, right;
} SpuVolume;

typedef struct
{
    SpuVolume volume;
    s32 reverb;
    s32 mix;
} SpuExtAttr;

typedef struct
{
    u32 mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

void SsInit();
void SsStart();
void SsEnd();
void SsSetTickMode(s32 mode);
void SsSetMVol(s16 left, s16 right);
void SsSetNoiseOff();
s16 SsVabTransfer(u8* vh, u8* vb, s16 id, s16 mode);
void SsVabClose(s16 id);
s16 SsUtKeyOn(s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 left, s16 right);
s16 SsUtKeyOnV(s16 voice, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 left, s16 right);
s16 SsUtKeyOffV(s16 voice);
void SsUtAllKeyOff(s16 mode);
s32 SpuGetKeyStatus(u32 voice);
#define SPU_OFF 0
#define SPU_ON 1
#define SPU_OFF_ENV_ON 2
#define SPU_ON_ENV_OFF 3

void SpuSetCommonAttr(SpuCommonAttr* attr);

/* ---- LIBMCRD ---- */
#define McErrNone 0
#define McErrCardNotExist 1
#define McErrCardInvalid 2
#define McErrNewCard 3
#define McErrNotFormat 4
#define McErrFileNotExist 5
#define McErrAlreadyExist 6
#define McErrBlockFull 7

s32 MemCardAccept(s32 chan);
s32 MemCardSync(s32 mode, s32* cmd, s32* result);
s32 MemCardGetDirentry();
s32 MemCardReadFile();
s32 MemCardWriteFile();
s32 MemCardCreateFile();
s32 MemCardFormat(s32 chan);
void MemCardInit(s32 val);
void MemCardStart();
void MemCardStop();
void MemCardEnd();

#endif /* PSYQ_H */
