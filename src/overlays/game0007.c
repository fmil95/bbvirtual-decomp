/* ROOM/07/GAME0007.BIN */
#include "vnm.h"

extern u32 anim1Frames[1];
extern u16 anim1Durations[1];
extern VnmRect anim1Hit[1];
extern VnmRect anim1Base[1];
extern u32 anim2Frames[1];
extern u16 anim2Durations[1];
extern VnmRect anim2Hit[1];
extern VnmRect anim2Base[1];
extern u32 anim3Frames[1];
extern u16 anim3Durations[1];
extern VnmRect anim3Hit[1];
extern VnmRect anim3Base[1];
extern u32 anim4Frames[1];
extern u16 anim4Durations[1];
extern VnmRect anim4Hit[1];
extern VnmRect anim4Base[1];
extern u32 anim5Frames[1];
extern u16 anim5Durations[1];
extern VnmRect anim5Hit[1];
extern VnmRect anim5Base[1];
extern u32 anim6Frames[1];
extern u16 anim6Durations[1];
extern VnmRect anim6Hit[1];
extern VnmRect anim6Base[1];
extern u32 anim7Frames[1];
extern u16 anim7Durations[1];
extern VnmRect anim7Hit[1];
extern VnmRect anim7Base[1];
extern u32 anim8Frames[7];
extern u16 anim8Durations[7];
extern VnmRect anim8Hit[7];
extern VnmRect anim8Base[7];
extern u32 anim9Frames[7];
extern u16 anim9Durations[7];
extern VnmRect anim9Hit[7];
extern VnmRect anim9Base[7];
extern u32 anim10Frames[7];
extern u16 anim10Durations[7];
extern VnmRect anim10Hit[7];
extern VnmRect anim10Base[7];
extern u32 anim11Frames[7];
extern u16 anim11Durations[7];
extern VnmRect anim11Hit[7];
extern VnmRect anim11Base[7];
extern u32 anim12Frames[7];
extern u16 anim12Durations[7];
extern VnmRect anim12Hit[7];
extern VnmRect anim12Base[7];
extern u32 anim13Frames[7];
extern u16 anim13Durations[7];
extern VnmRect anim13Hit[7];
extern VnmRect anim13Base[7];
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
extern VnmCommand event0Commands[2];
extern VnmCommand event1Commands[2];
extern VnmCommand event2Commands[2];
extern VnmCommand event3Commands[2];
extern VnmCommand event4Commands[2];
extern VnmCommand event5Commands[2];
extern VnmCommand event6Commands[3];
extern VnmCommand event7Commands[3];
extern VnmCommand event8Commands[3];
extern VnmCommand event9Commands[3];
extern VnmCommand event10Commands[3];
extern VnmCommand event11Commands[3];
extern VnmCommand event12Commands[2];
extern VnmCommand event13Commands[2];
extern VnmCommand event14Commands[2];
extern VnmCommand event15Commands[2];
extern VnmCommand event16Commands[2];
extern VnmCommand event17Commands[2];
extern VnmCommand event18Commands[2];
extern VnmCommand event19Commands[2];
extern VnmCommand event20Commands[2];
extern VnmCommand event21Commands[2];
extern VnmCommand event22Commands[2];
extern VnmCommand event23Commands[2];
extern VnmCommand event24Commands[2];
extern VnmCommand event25Commands[2];
extern VnmCommand event26Commands[2];
extern VnmCommand event27Commands[2];
extern VnmCommand event28Commands[3];
extern VnmCommand event29Commands[3];
extern VnmCommand event30Commands[3];
extern VnmCommand event31Commands[3];
extern VnmCommand event32Commands[3];
extern VnmCommand event33Commands[7];
extern VnmCommand event34Commands[7];
extern VnmCommand event35Commands[7];
extern VnmCommand event36Commands[10];
extern VnmCommand event37Commands[7];
extern VnmCommand event38Commands[7];
extern VnmCommand event39Commands[3];
extern VnmCommand event40Commands[2];
extern VnmObject objects[6];
extern VnmPlacement placements[7];
extern VnmRegion regions[6];
extern VnmLoop loops[1];
extern u32 sounds[2];
extern VnmAnim anims[14];
extern VnmEvent events[41];

VnmModule module = {
    VNM_MAGIC, VNM_VERSION, 0x2bd0,
    320, 240,
    1, layerSprites, layerDepths,
    {
        { 0, 0, { -1, -1, -1, -1, -1, -1, -1, -1 }, {
            { 0, 0, 0, 0 },
        } },
        { 0, 0, { -1, -1, -1, -1, -1, -1, -1, -1 }, {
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
    6, regions,
    14, anims,
    6, objects,
    7, placements,
    41, events,
    cursorSprites, itemSprites, itemRects, menuSprites,
    2, sounds,
    1, loops,
    -1,
};

u32 anim1Frames[1] = {
    1,
};

u16 anim1Durations[1] = {
    6,
};

VnmRect anim1Hit[1] = {
    { -23, -17, 48, 32 },
};

VnmRect anim1Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim2Frames[1] = {
    2,
};

u16 anim2Durations[1] = {
    6,
};

VnmRect anim2Hit[1] = {
    { -40, -29, 65, 35 },
};

VnmRect anim2Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim3Frames[1] = {
    3,
};

u16 anim3Durations[1] = {
    6,
};

VnmRect anim3Hit[1] = {
    { -40, -29, 65, 35 },
};

VnmRect anim3Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim4Frames[1] = {
    4,
};

u16 anim4Durations[1] = {
    6,
};

VnmRect anim4Hit[1] = {
    { -44, -22, 64, 29 },
};

VnmRect anim4Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim5Frames[1] = {
    5,
};

u16 anim5Durations[1] = {
    6,
};

VnmRect anim5Hit[1] = {
    { -30, -20, 71, 31 },
};

VnmRect anim5Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim6Frames[1] = {
    6,
};

u16 anim6Durations[1] = {
    6,
};

VnmRect anim6Hit[1] = {
    { -40, -17, 79, 29 },
};

VnmRect anim6Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim7Frames[1] = {
    7,
};

u16 anim7Durations[1] = {
    6,
};

VnmRect anim7Hit[1] = {
    { -23, -15, 51, 36 },
};

VnmRect anim7Base[1] = {
    { 0, 0, 0, 0 },
};

u32 anim8Frames[7] = {
    8, 9, 10, 11, 12, 13, 1,
};

u16 anim8Durations[7] = {
    8, 8, 8, 8, 8, 8, 24,
};

VnmRect anim8Hit[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim8Base[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim9Frames[7] = {
    14, 15, 16, 17, 18, 19, 4,
};

u16 anim9Durations[7] = {
    8, 8, 8, 8, 8, 8, 24,
};

VnmRect anim9Hit[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim9Base[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim10Frames[7] = {
    20, 21, 22, 23, 24, 25, 26,
};

u16 anim10Durations[7] = {
    8, 8, 8, 8, 8, 8, 24,
};

VnmRect anim10Hit[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim10Base[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim11Frames[7] = {
    27, 28, 29, 30, 31, 32, 5,
};

u16 anim11Durations[7] = {
    8, 8, 8, 8, 8, 8, 24,
};

VnmRect anim11Hit[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim11Base[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim12Frames[7] = {
    33, 34, 35, 36, 37, 38, 7,
};

u16 anim12Durations[7] = {
    8, 8, 8, 8, 8, 8, 32,
};

VnmRect anim12Hit[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim12Base[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

u32 anim13Frames[7] = {
    39, 40, 41, 42, 43, 44, 3,
};

u16 anim13Durations[7] = {
    8, 8, 8, 8, 8, 8, 32,
};

VnmRect anim13Hit[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmRect anim13Base[7] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
};

VnmCommand unusedCommands0[9] = {
    { 45, 0, 46, 47, 0, 48 },
    { 49, 0, 50, 51, 0, 51 },
    { 52, 0, 53, 54, 0, 55 },
    { 56, 0, 57, 58, 0, 59 },
    { 60, 0, 61, 62, 0, 63 },
    { 64, 0, 393222, 6, 6, 393222 },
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
    45, 46, 47, 48, 49, 50, 51, 51, 52, 53, 54, 55, 56, 57, 58, 59,
    60, 61, 62, 63, 64,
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
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80,
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96,
    97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112,
    113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128,
    129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144,
    145, 146, 147, 148,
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
    149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164,
    165, 166, 167, 168, 169, 170, 171, 172, 173, 174,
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
    175,
};

u16 layerDepths[1] = {
    0,
};

VnmCommand unusedCommands21[1] = {
    { CMD_END },
};

VnmCommand event0Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event1Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event2Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event3Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event4Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event5Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event6Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 277 },
    { CMD_END, 0, 406, 0, 0, 0 },
};

VnmCommand event7Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 279 },
    { CMD_END, 0, 511, 0, 0, 0 },
};

VnmCommand event8Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 276 },
    { CMD_END, 0, 581, 0, 0, 0 },
};

VnmCommand event9Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 274 },
    { CMD_END, 0, 416, 0, 0, 0 },
};

VnmCommand event10Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 275 },
    { CMD_END, 0, 376, 0, 0, 0 },
};

VnmCommand event11Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 278 },
    { CMD_END, 0, 371, 0, 0, 0 },
};

VnmCommand event12Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event13Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event14Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event15Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event16Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event17Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event18Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event19Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event20Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event21Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event22Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event23Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event24Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event25Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event26Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event27Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 31, 0, 0, 0 },
};

VnmCommand event28Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 273 },
    { CMD_END, 0, 601, 0, 0, 0 },
};

VnmCommand event29Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 963 },
    { CMD_END, 0, 781, 0, 0, 0 },
};

VnmCommand event30Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 1355 },
    { CMD_END, 0, 516, 0, 0, 0 },
};

VnmCommand event31Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 441 },
    { CMD_END, 0, 391, 0, 0, 0 },
};

VnmCommand event32Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 962 },
    { CMD_END, 0, 811, 0, 0, 0 },
};

VnmCommand event33Commands[7] = {
    { CMD_SOUND, 0, 0, 0, 0, 834 },
    { CMD_ANIM, 1, 0, 0, 0, 0 },
    { CMD_PLACE, 1, 0, 281, 110, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_ANIM, 1, 30, 0, 0, 8 },
    { CMD_ANIM, 1, 101, 0, 0, 1 },
    { CMD_END, 0, 136, 0, 0, 0 },
};

VnmCommand event34Commands[7] = {
    { CMD_SOUND, 0, 0, 0, 0, 834 },
    { CMD_ANIM, 5, 0, 0, 0, 0 },
    { CMD_PLACE, 5, 0, 241, 198, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_ANIM, 5, 30, 0, 0, 12 },
    { CMD_ANIM, 5, 110, 0, 0, 7 },
    { CMD_END, 0, 141, 0, 0, 0 },
};

VnmCommand event35Commands[7] = {
    { CMD_SOUND, 0, 0, 0, 0, 834 },
    { CMD_ANIM, 0, 0, 0, 0, 0 },
    { CMD_PLACE, 0, 0, 46, 94, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_ANIM, 0, 30, 0, 0, 13 },
    { CMD_ANIM, 0, 109, 0, 0, 3 },
    { CMD_END, 0, 146, 0, 0, 0 },
};

VnmCommand event36Commands[10] = {
    { CMD_SOUND, 0, 0, 0, 0, 834 },
    { CMD_ANIM, 4, 0, 0, 0, 0 },
    { CMD_PLACE, 4, 0, 259, 28, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_PLACE, 4, 30, 260, 30, 0 },
    { CMD_ANIM, 4, 30, 0, 0, 10 },
    { CMD_PLACE, 4, 61, 259, 30, 0 },
    { CMD_PLACE, 4, 102, 259, 28, 0 },
    { CMD_ANIM, 4, 102, 0, 0, 6 },
    { CMD_END, 0, 141, 0, 0, 0 },
};

VnmCommand event37Commands[7] = {
    { CMD_SOUND, 0, 0, 0, 0, 834 },
    { CMD_ANIM, 2, 0, 0, 0, 0 },
    { CMD_PLACE, 2, 0, 75, 41, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_ANIM, 2, 36, 0, 0, 9 },
    { CMD_ANIM, 2, 107, 0, 0, 4 },
    { CMD_END, 0, 146, 0, 0, 0 },
};

VnmCommand event38Commands[7] = {
    { CMD_SOUND, 0, 0, 0, 0, 834 },
    { CMD_ANIM, 3, 0, 0, 0, 0 },
    { CMD_PLACE, 3, 0, 125, 63, 0 },
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_ANIM, 3, 30, 0, 0, 11 },
    { CMD_ANIM, 3, 101, 0, 0, 5 },
    { CMD_END, 0, 136, 0, 0, 0 },
};

VnmCommand event39Commands[3] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_SPEECH, 0, 30, 0, 0, 132 },
    { CMD_END, 0, 241, 0, 0, 0 },
};

VnmCommand event40Commands[2] = {
    { CMD_BACKGROUND, 0, 0, 0, 0, 0 },
    { CMD_END, 0, 1, 0, 0, 0 },
};

VnmObject objects[6] = {
    { "MapVFWHall", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "MapCoffeeHouse", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "MapFarm", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "MapSltrHouse", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "MapPrison", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { "MapTaxidremist", 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
};

VnmPlacement placements[7] = {
    { { { COND_FLAG_SET, 0, 2 } }, 1, 1, 281, 110 },
    { {
        { COND_FLAG_SET, 0, 3 },
        { COND_FLAG_SET, 0, 32 },
    }, 0, 2, 46, 94 },
    { { { COND_FLAG_SET, 0, 27 } }, 2, 4, 75, 41 },
    { { { COND_FLAG_SET, 0, 30 } }, 4, 6, 259, 28 },
    { { { COND_FLAG_SET, 0, 31 } }, 3, 5, 125, 63 },
    { { { COND_FLAG_SET, 0, 34 } }, 5, 7, 241, 198 },
    { {
        { COND_FLAG_SET, 0, 3 },
        { COND_FLAG_CLEAR, 0, 32 },
    }, 0, 3, 46, 94 },
};

VnmRegion regions[6] = {
    { "School", { 104, 98, 91, 31 } },
    { "House", { 148, 141, 79, 37 } },
    { "FoodMart", { 8, 134, 47, 31 } },
    { "BurgerWorld", { 64, 172, 55, 43 } },
    { "Park", { 210, 70, 73, 31 } },
    { "GoCell", { 203, 39, 15, 15 } },
};

VnmLoop loops[1] = {
    { { { 0 } }, 1 },
};

u32 sounds[2] = {
    1, 834,
};

VnmAnim anims[14] = {
    { 0 },
    { 1, anim1Frames, anim1Durations, anim1Hit, anim1Base },
    { 1, anim2Frames, anim2Durations, anim2Hit, anim2Base },
    { 1, anim3Frames, anim3Durations, anim3Hit, anim3Base },
    { 1, anim4Frames, anim4Durations, anim4Hit, anim4Base },
    { 1, anim5Frames, anim5Durations, anim5Hit, anim5Base },
    { 1, anim6Frames, anim6Durations, anim6Hit, anim6Base },
    { 1, anim7Frames, anim7Durations, anim7Hit, anim7Base },
    { 7, anim8Frames, anim8Durations, anim8Hit, anim8Base },
    { 7, anim9Frames, anim9Durations, anim9Hit, anim9Base },
    { 7, anim10Frames, anim10Durations, anim10Hit, anim10Base },
    { 7, anim11Frames, anim11Durations, anim11Hit, anim11Base },
    { 7, anim12Frames, anim12Durations, anim12Hit, anim12Base },
    { 7, anim13Frames, anim13Durations, anim13Hit, anim13Base },
};

VnmEvent events[41] = {
    { /* 0 */
        { { COND_VERB_OBJECT, 1, 1 } },
        { { EFFECT_GO_TO_SCENE, 0, 6 } },
        2, event0Commands
    },
    { /* 1 */
        { { COND_VERB_OBJECT, 1, 0 } },
        { { EFFECT_GO_TO_SCENE, 0, 8 } },
        2, event1Commands
    },
    { /* 2 */
        { { COND_VERB_REGION, 1, 3 } },
        { { EFFECT_GO_TO_SCENE, 0, 5 } },
        2, event2Commands
    },
    { /* 3 */
        { { COND_VERB_REGION, 1, 2 } },
        { { EFFECT_GO_TO_SCENE, 0, 2 } },
        2, event3Commands
    },
    { /* 4 */
        { { COND_VERB_REGION, 1, 1 } },
        { { EFFECT_GO_TO_SCENE, 0, 4 } },
        2, event4Commands
    },
    { /* 5 */
        { { COND_VERB_REGION, 1, 4 } },
        { { EFFECT_GO_TO_SCENE, 0, 1 } },
        2, event5Commands
    },
    { /* 6 */
        { { COND_VERB_REGION, 0, 3 } },
        { { 0 } },
        3, event6Commands
    },
    { /* 7 */
        { { COND_VERB_OBJECT, 0, 1 } },
        { { 0 } },
        3, event7Commands
    },
    { /* 8 */
        { { COND_VERB_REGION, 0, 2 } },
        { { 0 } },
        3, event8Commands
    },
    { /* 9 */
        { { COND_VERB_REGION, 0, 1 } },
        { { 0 } },
        3, event9Commands
    },
    { /* 10 */
        { { COND_VERB_REGION, 0, 4 } },
        { { 0 } },
        3, event10Commands
    },
    { /* 11 */
        { { COND_VERB_OBJECT, 0, 0 } },
        { { 0 } },
        3, event11Commands
    },
    { /* 12 */
        { { COND_VERB_REGION, 3, 3 } },
        { { EFFECT_GO_TO_SCENE, 0, 5 } },
        2, event12Commands
    },
    { /* 13 */
        { { COND_VERB_OBJECT, 3, 1 } },
        { { EFFECT_GO_TO_SCENE, 0, 6 } },
        2, event13Commands
    },
    { /* 14 */
        { { COND_VERB_REGION, 3, 2 } },
        { { EFFECT_GO_TO_SCENE, 0, 2 } },
        2, event14Commands
    },
    { /* 15 */
        { { COND_VERB_REGION, 3, 1 } },
        { { EFFECT_GO_TO_SCENE, 0, 4 } },
        2, event15Commands
    },
    { /* 16 */
        { { COND_VERB_OBJECT, 3, 0 } },
        { { EFFECT_GO_TO_SCENE, 0, 8 } },
        2, event16Commands
    },
    { /* 17 */
        { { COND_VERB_REGION, 3, 4 } },
        { { EFFECT_GO_TO_SCENE, 0, 1 } },
        2, event17Commands
    },
    { /* 18 */
        { { COND_VERB_OBJECT, 1, 2 } },
        { { EFFECT_GO_TO_SCENE, 0, 13 } },
        2, event18Commands
    },
    { /* 19 */
        { { COND_VERB_OBJECT, 1, 4 } },
        { { EFFECT_GO_TO_SCENE, 0, 17 } },
        2, event19Commands
    },
    { /* 20 */
        { { COND_VERB_OBJECT, 1, 5 } },
        { { EFFECT_GO_TO_SCENE, 0, 9 } },
        2, event20Commands
    },
    { /* 21 */
        { { COND_VERB_OBJECT, 1, 3 } },
        { { EFFECT_GO_TO_SCENE, 0, 16 } },
        2, event21Commands
    },
    { /* 22 */
        { { COND_VERB_OBJECT, 3, 3 } },
        { { EFFECT_GO_TO_SCENE, 0, 16 } },
        2, event22Commands
    },
    { /* 23 */
        { { COND_VERB_OBJECT, 3, 2 } },
        { { EFFECT_GO_TO_SCENE, 0, 13 } },
        2, event23Commands
    },
    { /* 24 */
        { { COND_VERB_OBJECT, 3, 4 } },
        { { EFFECT_GO_TO_SCENE, 0, 17 } },
        2, event24Commands
    },
    { /* 25 */
        { { COND_VERB_OBJECT, 3, 5 } },
        { { EFFECT_GO_TO_SCENE, 0, 9 } },
        2, event25Commands
    },
    { /* 26 */
        { { COND_VERB_REGION, 3, 0 } },
        { { EFFECT_GO_TO_SCENE, 0, 20 } },
        2, event26Commands
    },
    { /* 27 */
        { { COND_VERB_REGION, 1, 0 } },
        { { EFFECT_GO_TO_SCENE, 0, 20 } },
        2, event27Commands
    },
    { /* 28 */
        { { COND_VERB_REGION, 0, 0 } },
        { { 0 } },
        3, event28Commands
    },
    { /* 29 */
        { { COND_VERB_OBJECT, 0, 2 } },
        { { 0 } },
        3, event29Commands
    },
    { /* 30 */
        { { COND_VERB_OBJECT, 0, 4 } },
        { { 0 } },
        3, event30Commands
    },
    { /* 31 */
        { { COND_VERB_OBJECT, 0, 3 } },
        { { 0 } },
        3, event31Commands
    },
    { /* 32 */
        { { COND_VERB_OBJECT, 0, 5 } },
        { { 0 } },
        3, event32Commands
    },
    { /* 33 */
        {
            { COND_FLAG_SET, 0, 26 },
            { COND_FLAG_CLEAR, 0, 2 },
        },
        { { EFFECT_SET_FLAG, 0, 2 } },
        7, event33Commands
    },
    { /* 34 */
        {
            { COND_FLAG_SET, 0, 33 },
            { COND_FLAG_CLEAR, 0, 34 },
        },
        { { EFFECT_SET_FLAG, 0, 34 } },
        7, event34Commands
    },
    { /* 35 */
        {
            { COND_FLAG_SET, 0, 25 },
            { COND_FLAG_CLEAR, 0, 3 },
        },
        { { EFFECT_SET_FLAG, 0, 3 } },
        7, event35Commands
    },
    { /* 36 */
        {
            { COND_FLAG_SET, 0, 29 },
            { COND_FLAG_CLEAR, 0, 30 },
        },
        { { EFFECT_SET_FLAG, 0, 30 } },
        10, event36Commands
    },
    { /* 37 */
        {
            { COND_FLAG_SET, 0, 28 },
            { COND_FLAG_CLEAR, 0, 27 },
        },
        { { EFFECT_SET_FLAG, 0, 27 } },
        7, event37Commands
    },
    { /* 38 */
        {
            { COND_FLAG_SET, 0, 32 },
            { COND_FLAG_CLEAR, 0, 31 },
        },
        { { EFFECT_SET_FLAG, 0, 31 } },
        7, event38Commands
    },
    { /* 39 */
        {
            { COND_FLAG_SET, 0, 201 },
            { COND_FLAG_CLEAR, 0, 202 },
            { COND_FLAG_CLEAR, 0, 203 },
        },
        { { EFFECT_SET_FLAG, 0, 202 } },
        3, event39Commands
    },
    { /* 40 */
        {
            { COND_FLAG_SET, 0, 201 },
            { COND_FLAG_SET, 0, 202 },
            { COND_FLAG_SET, 0, 203 },
        },
        {
            { EFFECT_CLEAR_FLAG, 0, 201 },
            { EFFECT_CLEAR_FLAG, 0, 202 },
            { EFFECT_CLEAR_FLAG, 0, 203 },
        },
        2, event40Commands
    },
};
