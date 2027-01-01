#include "common.h"

u16 D_800604C0 = 0x5555;

void func_8002BE34(u16 value) {
    D_800604C0 = value;
}

/* A random number below range. */
u32 func_8002BE40(u32 range) {
    D_800604C0 = D_800604C0 * 31821 + 13849;
    return (u32)(D_800604C0 * (u16)range / 65536) & 0xFFFF;
}
