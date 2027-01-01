#include "common.h"

u16 D_800604C0 = 0x5555;

void func_8002BE34(u16 value) {
    D_800604C0 = value;
}

/* A random number below range. */
u16 func_8002BE40(u16 range) {
    D_800604C0 = D_800604C0 * 31821 + 13849;
    return D_800604C0 * range / 65536;
}
