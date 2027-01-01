/* ROOM/25/GAME0025.BIN */
#include "vnm.h"

extern u32 anim1Frames[4];
extern u16 anim1Durations[4];
extern VnmRect anim1Hit[4];
extern VnmRect anim1Base[4];
extern u32 anim2Frames[4];
extern u16 anim2Durations[4];
extern VnmRect anim2Hit[4];
extern VnmRect anim2Base[4];
extern u32 anim3Frames[13];
extern u16 anim3Durations[13];
extern VnmRect anim3Hit[13];
extern VnmRect anim3Base[13];
extern u32 anim4Frames[3];
extern u16 anim4Durations[3];
extern VnmRect anim4Hit[3];
extern VnmRect anim4Base[3];
extern u32 anim5Frames[3];
extern u16 anim5Durations[3];
extern VnmRect anim5Hit[3];
extern VnmRect anim5Base[3];
extern u32 anim6Frames[11];
extern u16 anim6Durations[11];
extern VnmRect anim6Hit[11];
extern VnmRect anim6Base[11];
extern u32 anim7Frames[1];
extern u16 anim7Durations[1];
extern VnmRect anim7Hit[1];
extern VnmRect anim7Base[1];
extern u32 anim8Frames[1];
extern u16 anim8Durations[1];
extern VnmRect anim8Hit[1];
extern VnmRect anim8Base[1];
extern u32 anim9Frames[1];
extern u16 anim9Durations[1];
extern VnmRect anim9Hit[1];
extern VnmRect anim9Base[1];
extern u32 anim10Frames[1];
extern u16 anim10Durations[1];
extern VnmRect anim10Hit[1];
extern VnmRect anim10Base[1];
extern u32 anim11Frames[6];
extern u16 anim11Durations[6];
extern VnmRect anim11Hit[6];
extern VnmRect anim11Base[6];
extern u32 anim12Frames[11];
extern u16 anim12Durations[11];
extern VnmRect anim12Hit[11];
extern VnmRect anim12Base[11];
extern u32 anim13Frames[1];
extern u16 anim13Durations[1];
extern VnmRect anim13Hit[1];
extern VnmRect anim13Base[1];
extern u32 anim14Frames[1];
extern u16 anim14Durations[1];
extern VnmRect anim14Hit[1];
extern VnmRect anim14Base[1];
extern u32 anim15Frames[1];
extern u16 anim15Durations[1];
extern VnmRect anim15Hit[1];
extern VnmRect anim15Base[1];
extern u32 anim16Frames[5];
extern u16 anim16Durations[5];
extern VnmRect anim16Hit[5];
extern VnmRect anim16Base[5];
extern u32 anim17Frames[1];
extern u16 anim17Durations[1];
extern VnmRect anim17Hit[1];
extern VnmRect anim17Base[1];
extern u32 anim18Frames[4];
extern u16 anim18Durations[4];
extern VnmRect anim18Hit[4];
extern VnmRect anim18Base[4];
extern u32 anim19Frames[1];
extern u16 anim19Durations[1];
extern VnmRect anim19Hit[1];
extern VnmRect anim19Base[1];
extern u32 anim20Frames[1];
extern u16 anim20Durations[1];
extern VnmRect anim20Hit[1];
extern VnmRect anim20Base[1];
extern u32 anim21Frames[5];
extern u16 anim21Durations[5];
extern VnmRect anim21Hit[5];
extern VnmRect anim21Base[5];
extern u32 anim22Frames[13];
extern u16 anim22Durations[13];
extern VnmRect anim22Hit[13];
extern VnmRect anim22Base[13];
extern u32 anim23Frames[8];
extern u16 anim23Durations[8];
extern VnmRect anim23Hit[8];
extern VnmRect anim23Base[8];
extern VnmCommand unusedCommands0[9];
extern VnmCommand unusedCommands1[1];
extern VnmCommand unusedCommands2[1];
extern VnmCommand unusedCommands3[1];
extern VnmCommand unusedCommands4[1];
extern VnmCommand unusedCommands5[1];
extern VnmCommand unusedCommands6[1];
extern VnmCommand unusedCommands7[1];
extern VnmCommand unusedCommands8[1];
extern VnmCommand unusedCommands9[1];
extern VnmCommand unusedCommands10[1];
extern VnmCommand unusedCommands11[1];
extern VnmCommand unusedCommands12[1];
extern VnmCommand unusedCommands13[1];
extern VnmCommand unusedCommands14[1];
extern VnmCommand unusedCommands15[1];
extern VnmCommand unusedCommands16[1];
extern VnmCommand unusedCommands17[1];
extern VnmCommand unusedCommands18[1];
extern VnmCommand unusedCommands19[1];
extern VnmCommand unusedCommands20[1];
extern u32 cursorSprites[21];
extern u16 cursorDurations[21];
extern VnmRect cursorRects[21];
extern VnmRect cursorBases[21];
extern u32 itemSprites[84];
extern u16 itemDurations[84];
extern VnmRect itemRects[84];
extern VnmRect itemBases[84];
extern u32 menuSprites[26];
extern u16 menuDurations[26];
extern VnmRect menuRects[26];
extern VnmRect menuBases[26];
extern u32 layerSprites[1];
extern u16 layerDepths[1];
extern VnmCommand unusedCommands21[1];
extern VnmCommand event0Commands[87];
extern VnmObject objects[8];
extern VnmPlacement placements[8];
extern VnmLoop loops[1];
extern u32 sounds[5];
extern VnmAnim anims[24];
extern VnmEvent events[1];

VnmModule module = {
    VNM_MAGIC, VNM_VERSION, 0x2384,
    640, 240,
    1, layerSprites, layerDepths,
    {
        { 0, 0, { -1, -1, -1, -1, -1, -1, -1, -1 }, {
            { 0, 0, 0, 0 },
        } },
        { 320, 0, { -1, -1, -1, -1, -1, -1, -1, -1 }, {
            { 0, 0, 0, 0 },
        } },
        { 0, 0, { -1, -1, -1, -1, -1, -1, -1, -1 }, {
            { 0, 0, 0, 0 },
        } },
        { 0, 0, { -1, -1, -1, -1, -1, -1, -1, -1 }, {
            { 0, 0, 0, 0 },
        } },
    },
    0, (VnmRect*)loops,
    0, (VnmExit*)loops,
    0, (VnmRegion*)loops,
    24, anims,
    8, objects,
    8, placements,
    1, events,
    cursorSprites, itemSprites, itemRects, menuSprites,
    5, sounds,
    1, loops,
    0,
};

u32 anim1Frames[4] = {
    1, 2, 3, 4,
};

u16 anim1Durations[4] = {
    6, 6, 6, 6,
};

VnmRect anim1Hit[4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim1Base[4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim2Frames[4] = {
    4, 3, 2, 1,
};

u16 anim2Durations[4] = {
    6, 6, 6, 6,
};

VnmRect anim2Hit[4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim2Base[4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim3Frames[13] = {
    4, 5, 6, 7, 8, 5, 6, 4, 5, 4, 8, 5, 7,
};

u16 anim3Durations[13] = {
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
};

VnmRect anim3Hit[13] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

VnmRect anim3Base[13] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

u32 anim4Frames[3] = {
    9, 10, 11,
};

u16 anim4Durations[3] = {
    6, 6, 6,
};

VnmRect anim4Hit[3] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim4Base[3] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim5Frames[3] = {
    11, 10, 9,
};

u16 anim5Durations[3] = {
    6, 6, 6,
};

VnmRect anim5Hit[3] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim5Base[3] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim6Frames[11] = {
    11, 12, 11, 13, 14, 12, 13, 11, 13, 15, 12,
};

u16 anim6Durations[11] = {
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
};

VnmRect anim6Hit[11] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim6Base[11] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim7Frames[1] = {
    9,
};

u16 anim7Durations[1] = {
    6,
};

VnmRect anim7Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim7Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim8Frames[1] = {
    1,
};

u16 anim8Durations[1] = {
    6,
};

VnmRect anim8Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim8Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim9Frames[1] = {
    4,
};

u16 anim9Durations[1] = {
    6,
};

VnmRect anim9Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim9Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim10Frames[1] = {
    16,
};

u16 anim10Durations[1] = {
    6,
};

VnmRect anim10Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim10Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim11Frames[6] = {
    17, 18, 17, 18, 17, 17,
};

u16 anim11Durations[6] = {
    16, 10, 16, 10, 91, 91,
};

VnmRect anim11Hit[6] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim11Base[6] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim12Frames[11] = {
    19, 20, 21, 22, 19, 20, 21, 22, 20, 19, 20,
};

u16 anim12Durations[11] = {
    8, 8, 8, 8, 6, 8, 6, 6, 6, 6, 8,
};

VnmRect anim12Hit[11] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim12Base[11] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim13Frames[1] = {
    23,
};

u16 anim13Durations[1] = {
    6,
};

VnmRect anim13Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim13Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim14Frames[1] = {
    24,
};

u16 anim14Durations[1] = {
    6,
};

VnmRect anim14Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim14Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim15Frames[1] = {
    25,
};

u16 anim15Durations[1] = {
    6,
};

VnmRect anim15Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim15Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim16Frames[5] = {
    24, 26, 27, 28, 25,
};

u16 anim16Durations[5] = {
    6, 8, 20, 8, 6,
};

VnmRect anim16Hit[5] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

VnmRect anim16Base[5] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

u32 anim17Frames[1] = {
    29,
};

u16 anim17Durations[1] = {
    6,
};

VnmRect anim17Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim17Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim18Frames[4] = {
    29, 30, 29, 30,
};

u16 anim18Durations[4] = {
    6, 8, 16, 8,
};

VnmRect anim18Hit[4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim18Base[4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim19Frames[1] = {
    31,
};

u16 anim19Durations[1] = {
    6,
};

VnmRect anim19Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim19Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim20Frames[1] = {
    11,
};

u16 anim20Durations[1] = {
    6,
};

VnmRect anim20Hit[1] = {
    { 0, 0, 0, 0 },
};

VnmRect anim20Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim21Frames[5] = {
    25, 28, 27, 26, 24,
};

u16 anim21Durations[5] = {
    6, 8, 20, 8, 6,
};

VnmRect anim21Hit[5] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

VnmRect anim21Base[5] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

u32 anim22Frames[13] = {
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44,
};

u16 anim22Durations[13] = {
    10, 10, 8, 8, 8, 8, 10, 10, 10, 10, 12, 12, 10,
};

VnmRect anim22Hit[13] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

VnmRect anim22Base[13] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

u32 anim23Frames[8] = {
    45, 46, 47, 48, 49, 50, 48, 47,
};

u16 anim23Durations[8] = {
    10, 10, 10, 10, 10, 10, 10, 10,
};

VnmRect anim23Hit[8] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim23Base[8] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmCommand unusedCommands0[9] = {
    { 51, 0, 52, 53, 0, 54 },
    { 55, 0, 56, 57, 0, 57 },
    { 58, 0, 59, 60, 0, 61 },
    { 62, 0, 63, 64, 0, 65 },
    { 66, 0, 67, 68, 0, 69 },
    { 70, 0, 393222, 6, 6, 393222 },
    { 6, 6, 393222, 6, 6, 393222 },
    { 6, 6, 393222, 6, 6, 6 },
    { CMD_END },
};

VnmCommand unusedCommands1[1] = {
    { CMD_END },
};

VnmCommand unusedCommands2[1] = {
    { CMD_END },
};

VnmCommand unusedCommands3[1] = {
    { CMD_END },
};

VnmCommand unusedCommands4[1] = {
    { CMD_END },
};

VnmCommand unusedCommands5[1] = {
    { CMD_END },
};

VnmCommand unusedCommands6[1] = {
    { CMD_END },
};

VnmCommand unusedCommands7[1] = {
    { CMD_END },
};

VnmCommand unusedCommands8[1] = {
    { CMD_END },
};

VnmCommand unusedCommands9[1] = {
    { CMD_END },
};

VnmCommand unusedCommands10[1] = {
    { CMD_END },
};

VnmCommand unusedCommands11[1] = {
    { CMD_END },
};

VnmCommand unusedCommands12[1] = {
    { CMD_END },
};

VnmCommand unusedCommands13[1] = {
    { CMD_END },
};

VnmCommand unusedCommands14[1] = {
    { CMD_END },
};

VnmCommand unusedCommands15[1] = {
    { CMD_END },
};

VnmCommand unusedCommands16[1] = {
    { CMD_END },
};

VnmCommand unusedCommands17[1] = {
    { CMD_END },
};

VnmCommand unusedCommands18[1] = {
    { CMD_END },
};

VnmCommand unusedCommands19[1] = {
    { CMD_END },
};

VnmCommand unusedCommands20[1] = {
    { CMD_END },
};

u32 cursorSprites[21] = {
    51, 52, 53, 54, 55, 56, 57, 57, 58, 59, 60, 61, 62, 63, 64, 65,
    66, 67, 68, 69, 70,
};

u16 cursorDurations[21] = {
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6,
};

VnmRect cursorRects[21] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

VnmRect cursorBases[21] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

u32 itemSprites[84] = {
    71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86,
    87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102,
    103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118,
    119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134,
    135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150,
    151, 152, 153, 154,
};

u16 itemDurations[84] = {
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10,
};

VnmRect itemRects[84] = {
    { -7, -5, 16, 38 }, { 0, 0, 0, 0 }, { -9, -4, 24, 22 }, { 0, 0, 0, 0 },
    { -7, -6, 16, 22 }, { 0, 0, 0, 0 }, { -9, -8, 20, 30 }, { 0, 0, 0, 0 },
    { -11, -6, 20, 21 }, { 0, 0, 0, 0 }, { -10, -2, 26, 24 }, { 0, 0, 0, 0 },
    { -15, -8, 27, 18 }, { 0, 0, 0, 0 }, { -12, -11, 25, 24 }, { 0, 0, 0, 0 },
    { -8, -9, 30, 23 }, { 0, 0, 0, 0 }, { -9, -10, 22, 19 }, { 0, 0, 0, 0 },
    { -11, -6, 26, 20 }, { 0, 0, 0, 0 }, { -9, -9, 21, 22 }, { 0, 0, 0, 0 },
    { -9, -9, 26, 23 }, { 0, 0, 0, 0 }, { -13, -16, 26, 24 }, { 0, 0, 0, 0 },
    { -8, -9, 16, 19 }, { 0, 0, 0, 0 }, { -13, -6, 33, 13 }, { 0, 0, 0, 0 },
    { -10, -11, 21, 24 }, { 0, 0, 0, 0 }, { -11, -11, 21, 25 }, { 0, 0, 0, 0 },
    { -10, -8, 23, 17 }, { 0, 0, 0, 0 }, { -10, -8, 23, 17 }, { 0, 0, 0, 0 },
    { -14, -7, 29, 19 }, { 0, 0, 0, 0 }, { -10, -10, 22, 21 }, { 0, 0, 0, 0 },
    { -13, -8, 26, 19 }, { 0, 0, 0, 0 }, { -10, -10, 22, 26 }, { 0, 0, 0, 0 },
    { -11, -9, 26, 21 }, { 0, 0, 0, 0 }, { -10, -8, 23, 18 }, { 0, 0, 0, 0 },
    { -6, -11, 14, 24 }, { 0, 0, 0, 0 }, { -10, -10, 23, 20 }, { 0, 0, 0, 0 },
    { -11, -12, 25, 25 }, { 0, 0, 0, 0 }, { -8, -16, 16, 36 }, { 0, 0, 0, 0 },
    { -8, -7, 28, 27 }, { 0, 0, 0, 0 }, { -10, -11, 24, 25 }, { 0, 0, 0, 0 },
    { -12, -10, 24, 22 }, { 0, 0, 0, 0 }, { -10, -14, 19, 37 }, { 0, 0, 0, 0 },
    { -10, -8, 31, 18 }, { 0, 0, 0, 0 }, { -12, -8, 25, 18 }, { 0, 0, 0, 0 },
    { -16, -13, 27, 28 }, { 0, 0, 0, 0 }, { -17, -9, 36, 22 }, { 0, 0, 0, 0 },
    { -11, -12, 24, 25 }, { 0, 0, 0, 0 }, { -7, -11, 22, 27 }, { 0, 0, 0, 0 },
    { -12, -11, 31, 31 }, { 0, 0, 0, 0 }, { -16, -12, 32, 31 }, { 0, 0, 0, 0 },
};

VnmRect itemBases[84] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 menuSprites[26] = {
    155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170,
    171, 172, 173, 174, 175, 176, 177, 178, 179, 180,
};

u16 menuDurations[26] = {
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
};

VnmRect menuRects[26] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect menuBases[26] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 layerSprites[1] = {
    181,
};

u16 layerDepths[1] = {
    0,
};

VnmCommand unusedCommands21[1] = {
    { CMD_END },
};

VnmCommand event0Commands[87] = {
    { CMD_SOUND, 0, 0, 0, 0, 1337 },
    { CMD_ANIM, 7, 0, 0, 0, 23 },
    { CMD_PLACE, 7, 0, 108, 179, 0 },
    { CMD_ANIM, 6, 0, 0, 0, 0 },
    { CMD_PLACE, 6, 0, 83, 133, 0 },
    { CMD_ANIM, 4, 0, 0, 0, 14 },
    { CMD_PLACE, 4, 0, 356, 59, 0 },
    { CMD_ANIM, 5, 0, 0, 0, 17 },
    { CMD_PLACE, 5, 0, 151, 122, 0 },
    { CMD_ANIM, 0, 0, 0, 0, 0 },
    { CMD_PLACE, 0, 0, 487, 88, 0 },
    { CMD_ANIM, 1, 0, 0, 0, 0 },
    { CMD_PLACE, 1, 0, 487, 89, 0 },
    { CMD_ANIM, 3, 0, 0, 0, 11 },
    { CMD_PLACE, 3, 0, 639, 181, 0 },
    { CMD_ANIM, 2, 0, 0, 0, 19 },
    { CMD_PLACE, 2, 0, 486, 143, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 1 },
    { CMD_MOVE, 3, 3, 600, 181, 60 },
    { CMD_PLACE, 2, 18, 478, 164, 0 },
    { CMD_PLACE, 0, 18, 487, 89, 0 },
    { CMD_ANIM, 0, 18, 0, 0, 7 },
    { CMD_ANIM, 1, 18, 0, 0, 8 },
    { CMD_ANIM, 2, 18, 0, 0, 10 },
    { CMD_ANIM, 1, 36, 0, 0, 1 },
    { CMD_MOVE, 3, 41, 574, 181, 30 },
    { CMD_ANIM, 0, 48, 0, 0, 4 },
    { CMD_ANIM, 1, 60, 0, 0, 9 },
    { CMD_ANIM, 0, 66, 0, 0, 20 },
    { CMD_ANIM, 3, 96, 0, 0, 12 },
    { CMD_SPEECH, 0, 96, 0, 0, 1061 },
    { CMD_ANIM, 3, 140, 0, 0, 13 },
    { CMD_ANIM, 3, 144, 0, 0, 13 },
    { CMD_ANIM, 3, 150, 0, 0, 12 },
    { CMD_ANIM, 4, 179, 0, 0, 16 },
    { CMD_ANIM, 3, 209, 0, 0, 13 },
    { CMD_ANIM, 0, 227, 0, 0, 6 },
    { CMD_ANIM, 4, 227, 0, 0, 15 },
    { CMD_MOVE, 3, 233, 536, 181, 80 },
    { CMD_ANIM, 3, 233, 0, 0, 13 },
    { CMD_ANIM, 0, 251, 0, 0, 20 },
    { CMD_MOVE, 3, 260, 482, 181, 120 },
    { CMD_ANIM, 1, 281, 0, 0, 2 },
    { CMD_MOVE, 3, 286, 298, 180, 200 },
    { CMD_ANIM, 0, 287, 0, 0, 6 },
    { CMD_ANIM, 1, 305, 0, 0, 8 },
    { CMD_MOVE, 3, 340, 105, 179, 200 },
    { CMD_SOUND, 0, 364, 0, 0, 1338 },
    { CMD_ANIM, 0, 398, 0, 0, 20 },
    { CMD_ANIM, 0, 401, 0, 0, 20 },
    { CMD_ANIM, 1, 412, 0, 0, 1 },
    { CMD_ANIM, 0, 419, 0, 0, 6 },
    { CMD_ANIM, 3, 424, 0, 0, 0 },
    { CMD_ANIM, 1, 436, 0, 0, 3 },
    { CMD_ANIM, 0, 478, 0, 0, 20 },
    { CMD_ANIM, 1, 491, 0, 0, 9 },
    { CMD_ANIM, 1, 503, 0, 0, 3 },
    { CMD_ANIM, 0, 526, 0, 0, 5 },
    { CMD_ANIM, 1, 533, 0, 0, 9 },
    { CMD_ANIM, 0, 544, 0, 0, 7 },
    { CMD_ANIM, 1, 545, 0, 0, 3 },
    { CMD_ANIM, 4, 567, 0, 0, 21 },
    { CMD_ANIM, 1, 569, 0, 0, 2 },
    { CMD_ANIM, 1, 593, 0, 0, 8 },
    { CMD_PLACE, 2, 599, 486, 143, 0 },
    { CMD_MOVE, 2, 599, 461, 143, 80 },
    { CMD_ANIM, 2, 599, 0, 0, 19 },
    { CMD_ANIM, 1, 599, 0, 0, 0 },
    { CMD_ANIM, 0, 599, 0, 0, 0 },
    { CMD_ANIM, 4, 615, 0, 0, 14 },
    { CMD_MOVE, 2, 616, 438, 143, 120 },
    { CMD_MOVE, 2, 627, 383, 143, 200 },
    { CMD_MOVE, 2, 643, 269, 143, 200 },
    { CMD_SOUND, 0, 646, 0, 0, 56 },
    { CMD_MOVE, 2, 676, 137, 143, 200 },
    { CMD_SOUND, 0, 706, 0, 0, 1339 },
    { CMD_ANIM, 2, 718, 0, 0, 0 },
    { CMD_BACKGROUND, 0, 748, 0, 0, 0 },
    { CMD_ANIM, 6, 1007, 0, 0, 22 },
    { CMD_ANIM, 5, 1091, 0, 0, 18 },
    { CMD_ANIM, 5, 1106, 0, 0, 18 },
    { CMD_ANIM, 5, 1124, 0, 0, 17 },
    { CMD_PLACE, 6, 1132, 20, 163, 0 },
    { CMD_ANIM, 6, 1132, 0, 0, 22 },
    { CMD_ANIM, 6, 1257, 0, 0, 22 },
    { CMD_PLACE, 6, 1257, 68, 84, 0 },
    { CMD_END, 0, 1338, 0, 0, 0 },
};

VnmObject objects[8] = {
    { "StrtCrshButtHead", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshBeavis", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshTank", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshGirls", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshLights", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshBBStand", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshSmoke1", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "StrtCrshSmoke2", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
};

VnmPlacement placements[8] = {
    { { { COND_FALSE, 0, 0 } }, 5, 17, 151, 122 },
    { { { COND_FALSE, 0, 0 } }, 2, 19, 486, 143 },
    { { { COND_FALSE, 0, 0 } }, 3, 11, 552, 182 },
    { { { COND_FALSE, 0, 0 } }, 4, 14, 356, 59 },
    { { { COND_FALSE, 0, 0 } }, 1, 8, 487, 89 },
    { { { COND_FALSE, 0, 0 } }, 0, 7, 487, 89 },
    { { { COND_FALSE, 0, 0 } }, 6, 22, 83, 133 },
    { { { COND_FALSE, 0, 0 } }, 7, 23, 108, 179 },
};

VnmLoop loops[1] = {
    { { { 0 } }, 317 },
};

u32 sounds[5] = {
    56, 317, 1337, 1338, 1339,
};

VnmAnim anims[24] = {
    { 0 },
    { 4, anim1Frames, anim1Durations, anim1Hit, anim1Base },
    { 4, anim2Frames, anim2Durations, anim2Hit, anim2Base },
    { 13, anim3Frames, anim3Durations, anim3Hit, anim3Base },
    { 3, anim4Frames, anim4Durations, anim4Hit, anim4Base },
    { 3, anim5Frames, anim5Durations, anim5Hit, anim5Base },
    { 11, anim6Frames, anim6Durations, anim6Hit, anim6Base },
    { 1, anim7Frames, anim7Durations, anim7Hit, anim7Base },
    { 1, anim8Frames, anim8Durations, anim8Hit, anim8Base },
    { 1, anim9Frames, anim9Durations, anim9Hit, anim9Base },
    { 1, anim10Frames, anim10Durations, anim10Hit, anim10Base },
    { 6, anim11Frames, anim11Durations, anim11Hit, anim11Base },
    { 11, anim12Frames, anim12Durations, anim12Hit, anim12Base },
    { 1, anim13Frames, anim13Durations, anim13Hit, anim13Base },
    { 1, anim14Frames, anim14Durations, anim14Hit, anim14Base },
    { 1, anim15Frames, anim15Durations, anim15Hit, anim15Base },
    { 5, anim16Frames, anim16Durations, anim16Hit, anim16Base },
    { 1, anim17Frames, anim17Durations, anim17Hit, anim17Base },
    { 4, anim18Frames, anim18Durations, anim18Hit, anim18Base },
    { 1, anim19Frames, anim19Durations, anim19Hit, anim19Base },
    { 1, anim20Frames, anim20Durations, anim20Hit, anim20Base },
    { 5, anim21Frames, anim21Durations, anim21Hit, anim21Base },
    { 13, anim22Frames, anim22Durations, anim22Hit, anim22Base },
    { 8, anim23Frames, anim23Durations, anim23Hit, anim23Base },
};

VnmEvent events[1] = {
    { /* 0 */
        { { COND_FLAG_CLEAR, 0, 74 } },
        {
            { EFFECT_SET_FLAG, 0, 74 },
            { EFFECT_GO_TO_SCENE, 0, 1 },
        },
        87, event0Commands
    },
};
