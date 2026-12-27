// Vexx (GJXP51) - Dolphin SDK: mixer of the audio voices (MIX)
// Range: 0x801508C0 - 0x80152B44
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_8031B780[4];

struct Voice {
    u8 unknown0[24];
    u32 index;                          // 24
    u32 changed;                        // 28
    u8 unknown32[292];
    u16 mixerControl;                   // 324
    u8 unknown326[4];
    u16 mix[36];                        // 330
    u8 unknown402[10];
    u16 volume;                         // 412
    s16 volumeDelta;                    // 414
};
struct Ramp {
    u16 current;
    u16 target;
};
// Volumes are in tenths of a decibel
struct Channel {
    Voice* voice;                       // 0
    u32 flags;                          // 4
    int inputVolume;                    // 8
    int auxA;                           // 12
    int auxB;                           // 16
    int pan;                            // 20
    int span;                           // 24
    int fader;                          // 28
    int panLeft;                        // 32
    int panRight;                       // 36
    int spanFront;                      // 40
    int spanBack;                       // 44
    int surroundLeft;                   // 48
    int surroundRight;                  // 52
    Ramp input;                         // 56
    Ramp left;                          // 60
    Ramp right;                         // 64
    Ramp surround;                      // 68
    Ramp auxALeft;                      // 72
    Ramp auxARight;                     // 76
    Ramp auxASurround;                  // 80
    Ramp auxBLeft;                      // 84
    Ramp auxBRight;                     // 88
    Ramp auxBSurround;                  // 92
};
// Linear volumes for -90.4 dB to +6.0 dB
static u16 volumeTable[965] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10, 10, 10, 10, 11, 11, 11, 11, 11, 11, 11,
    12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 15, 15, 15, 15, 15, 16, 16, 16,
    16, 16, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 19, 19, 19, 19, 19, 20, 20, 20, 20, 21, 21, 21, 21, 22, 22, 22,
    22, 23, 23, 23, 24, 24, 24, 24, 25, 25, 25, 26, 26, 26, 26, 27, 27, 27, 28, 28, 28, 29, 29, 29, 30, 30, 30, 31,
    31, 32, 32, 32, 33, 33, 33, 34, 34, 35, 35, 35, 36, 36, 37, 37, 38, 38, 38, 39, 39, 40, 40, 41, 41, 42, 42, 43,
    43, 44, 44, 45, 45, 46, 46, 47, 47, 48, 49, 49, 50, 50, 51, 51, 52, 53, 53, 54, 55, 55, 56, 56, 57, 58, 58, 59,
    60, 61, 61, 62, 63, 63, 64, 65, 66, 66, 67, 68, 69, 70, 70, 71, 72, 73, 74, 75, 75, 76, 77, 78, 79, 80, 81, 82,
    83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 100, 101, 102, 103, 104, 106, 107, 108, 109,
    111, 112, 113, 114, 116, 117, 118, 120, 121, 123, 124, 126, 127, 128, 130, 131, 133, 135, 136, 138, 139, 141,
    143, 144, 146, 148, 149, 151, 153, 155, 156, 158, 160, 162, 164, 166, 168, 170, 171, 173, 175, 178, 180, 182,
    184, 186, 188, 190, 192, 195, 197, 199, 202, 204, 206, 209, 211, 214, 216, 219, 221, 224, 226, 229, 231, 234,
    237, 240, 242, 245, 248, 251, 254, 257, 260, 263, 266, 269, 272, 275, 278, 282, 285, 288, 292, 295, 298, 302,
    305, 309, 312, 316, 320, 323, 327, 331, 335, 339, 343, 347, 351, 355, 359, 363, 367, 371, 376, 380, 384, 389,
    393, 398, 403, 407, 412, 417, 422, 427, 431, 436, 442, 447, 452, 457, 462, 468, 473, 479, 484, 490, 495, 501,
    507, 513, 519, 525, 531, 537, 543, 550, 556, 562, 569, 576, 582, 589, 596, 603, 610, 617, 624, 631, 638, 646,
    653, 661, 669, 676, 684, 692, 700, 708, 716, 725, 733, 742, 750, 759, 768, 777, 786, 795, 804, 813, 823, 832,
    842, 852, 861, 871, 881, 892, 902, 912, 923, 934, 945, 955, 967, 978, 989, 1001, 1012, 1024, 1036, 1048, 1060,
    1072, 1085, 1097, 1110, 1123, 1136, 1149, 1162, 1176, 1189, 1203, 1217, 1231, 1245, 1260, 1274, 1289, 1304,
    1319, 1334, 1350, 1365, 1381, 1397, 1414, 1430, 1446, 1463, 1480, 1497, 1515, 1532, 1550, 1568, 1586, 1604,
    1623, 1642, 1661, 1680, 1700, 1719, 1739, 1759, 1780, 1800, 1821, 1842, 1864, 1885, 1907, 1929, 1951, 1974,
    1997, 2020, 2043, 2067, 2091, 2115, 2140, 2164, 2190, 2215, 2241, 2266, 2293, 2319, 2346, 2373, 2401, 2429,
    2457, 2485, 2514, 2543, 2573, 2602, 2632, 2663, 2694, 2725, 2757, 2789, 2821, 2853, 2887, 2920, 2954, 2988,
    3023, 3058, 3093, 3129, 3165, 3202, 3239, 3276, 3314, 3353, 3391, 3431, 3470, 3511, 3551, 3592, 3634, 3676,
    3719, 3762, 3805, 3849, 3894, 3939, 3985, 4031, 4078, 4125, 4173, 4221, 4270, 4319, 4369, 4420, 4471, 4523,
    4575, 4628, 4682, 4736, 4791, 4846, 4902, 4959, 5017, 5075, 5133, 5193, 5253, 5314, 5375, 5438, 5501, 5564,
    5629, 5694, 5760, 5827, 5894, 5962, 6031, 6101, 6172, 6243, 6316, 6389, 6463, 6538, 6613, 6690, 6767, 6846,
    6925, 7005, 7086, 7168, 7251, 7335, 7420, 7506, 7593, 7681, 7770, 7860, 7951, 8043, 8136, 8230, 8326, 8422,
    8520, 8618, 8718, 8819, 8921, 9025, 9129, 9235, 9342, 9450, 9559, 9670, 9782, 9895, 10010, 10126, 10243, 10362,
    10482, 10603, 10726, 10850, 10976, 11103, 11231, 11361, 11493, 11626, 11761, 11897, 12035, 12174, 12315, 12458,
    12602, 12748, 12895, 13045, 13196, 13349, 13503, 13659, 13818, 13978, 14140, 14303, 14469, 14636, 14806, 14977,
    15151, 15326, 15504, 15683, 15865, 16049, 16234, 16422, 16613, 16805, 17000, 17196, 17396, 17597, 17801, 18007,
    18215, 18426, 18640, 18856, 19074, 19295, 19518, 19744, 19973, 20204, 20438, 20675, 20914, 21156, 21401, 21649,
    21900, 22153, 22410, 22669, 22932, 23197, 23466, 23738, 24013, 24291, 24572, 24857, 25144, 25436, 25730, 26028,
    26329, 26634, 26943, 27255, 27570, 27890, 28213, 28539, 28870, 29204, 29542, 29884, 30230, 30580, 30934, 31293,
    31655, 32022, 32392, 32767, 33147, 33531, 33919, 34312, 34709, 35111, 35518, 35929, 36345, 36766, 37192, 37622,
    38058, 38499, 38944, 39395, 39851, 40313, 40780, 41252, 41730, 42213, 42702, 43196, 43696, 44202, 44714, 45232,
    45756, 46286, 46821, 47364, 47912, 48467, 49028, 49596, 50170, 50751, 51339, 51933, 52535, 53143, 53758, 54381,
    55011, 55648, 56292, 56944, 57603, 58270, 58945, 59627, 60318, 61016, 61723, 62438, 63161, 63892, 64632, 65380,
};
// Attenuations for the pan
static int panTable[128] = {
    0, 0, -1, -1, -1, -2, -2, -2, -3, -3, -4, -4, -4, -5, -5, -5, -6, -6, -7, -7, -7, -8, -8, -9, -9, -10, -10, -10,
    -11, -11, -12, -12, -13, -13, -14, -14, -14, -15, -15, -16, -16, -17, -17, -18, -18, -19, -20, -20, -21, -21,
    -22, -22, -23, -23, -24, -25, -25, -26, -26, -27, -28, -28, -29, -30, -30, -31, -32, -33, -33, -34, -35, -36,
    -36, -37, -38, -39, -40, -40, -41, -42, -43, -44, -45, -46, -47, -48, -49, -50, -51, -52, -54, -55, -56, -57,
    -59, -60, -61, -63, -64, -66, -67, -69, -71, -72, -74, -76, -78, -80, -83, -85, -87, -90, -93, -96, -99, -102,
    -106, -110, -115, -120, -126, -133, -140, -150, -163, -180, -210, -904,
};
// Attenuations for Dolby Pro Logic 2
static s16 proLogicFrontTable[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1, -1, -2, -2, -2, -2, -3, -3, -3, -4, -4, -4, -5, -5, -6,
    -6, -6, -7, -7, -8, -8, -9, -9, -10, -11, -11, -12, -12, -13, -14, -14, -15, -16, -17, -17, -18, -19, -20, -21,
    -21, -22, -23, -24, -25, -26, -27, -28, -29, -30, -31, -32, -34, -35, -36, -37, -38, -40, -41, -42, -44, -45,
    -47, -48, -50, -52, -53, -55, -57, -58, -60, -62, -64, -66, -68, -70, -73, -75, -77, -80, -82, -85, -88, -90,
    -93, -96, -100, -103, -106, -110, -114, -118, -122, -126, -131, -136, -141, -146, -152, -159, -166, -173, -181,
    -190, -201, -212, -225, -241, -261, -286, -321, -381, -960,
};
static s16 proLogicBackTable[128] = {
    -61, -61, -60, -59, -59, -58, -58, -57, -56, -56, -55, -55, -54, -53, -53, -52, -52, -51, -50, -50, -49, -49,
    -48, -48, -47, -47, -46, -46, -45, -45, -44, -44, -43, -43, -42, -42, -41, -41, -40, -40, -39, -39, -38, -38,
    -38, -37, -37, -36, -36, -35, -35, -35, -34, -34, -33, -33, -32, -32, -32, -31, -31, -31, -30, -30, -29, -29,
    -29, -28, -28, -28, -27, -27, -27, -26, -26, -26, -25, -25, -25, -24, -24, -24, -23, -23, -23, -22, -22, -22,
    -21, -21, -21, -20, -20, -20, -20, -19, -19, -19, -18, -18, -18, -18, -17, -17, -17, -17, -16, -16, -16, -16,
    -15, -15, -15, -15, -14, -14, -14, -14, -13, -13, -13, -13, -13, -12, -12, -12, -12, -11,
};
// Volume steps of the disc stream
static u8 streamVolumeTable[50] = {
    0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 8, 9, 10, 11, 12, 14, 16, 18, 20, 22, 25, 28, 32, 36,
    40, 45, 50, 57, 64, 71, 80, 90, 101, 113, 127, 143, 160, 180, 202, 227, 255,
};

extern "C" {
Channel __MIXChannel[64];
int __MIXDvdStreamAttenCurrent;                // stream volume
int __MIXDvdStreamAttenUser;                // stream volume to reach
u32 __MIXSoundMode;                // sound mode

void AISetStreamVolLeft(u8 volume);
void AISetStreamVolRight(u8 volume);

static inline u16 GetVolume(int volume) {
    int index = volume;
    if (index <= -904)
        return 0;
    if (index >= 60)
        return 0xFF64;
    return volumeTable[index + 904];
}

// 0x801508C0: attenuations for the pan and span of a channel
// Name from the official library, identified by use; not in the PS2 symbols.
void __MIXSetPan(Channel* channel) {
    int pan = channel->pan;
    int span = channel->span;
    int left = 127 - pan;
    int front = 127 - span;
    if (__MIXSoundMode == 3) {
        channel->panLeft = proLogicFrontTable[pan];
        channel->panRight = proLogicFrontTable[left];
        channel->spanFront = proLogicFrontTable[front];
        channel->spanBack = proLogicFrontTable[span];
        channel->surroundLeft = proLogicBackTable[left];
        channel->surroundRight = proLogicBackTable[pan];
    } else {
        channel->panLeft = panTable[pan];
        channel->panRight = panTable[left];
        channel->spanFront = panTable[front];
        channel->spanBack = panTable[span];
    }
}

static inline void ResetChannel(Channel* channel) {
    channel->flags = 0x50000000;
    channel->inputVolume = 0;
    channel->auxA = -960;
    channel->auxB = -960;
    channel->fader = 0;
    channel->pan = 64;
    channel->span = 127;
    channel->auxBSurround.current = 0;
    channel->auxBRight.current = 0;
    channel->auxBLeft.current = 0;
    channel->auxASurround.current = 0;
    channel->auxARight.current = 0;
    channel->auxALeft.current = 0;
    channel->surround.current = 0;
    channel->right.current = 0;
    channel->left.current = 0;
    channel->input.current = 0;
        __MIXSetPan(channel);
}

// 0x8015097C: start the mixer
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXInit() {
    int i;
    for (i = 0; i < 64; i++)
        ResetChannel(&__MIXChannel[i]);
    __MIXDvdStreamAttenCurrent = 0;
    __MIXDvdStreamAttenUser = 0;
    __MIXSoundMode = 1;
}

// 0x80150A44: stop the mixer
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXQuit() {}

// 0x80150A48: set the sound mode
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetSoundMode(u32 mode) { __MIXSoundMode = mode; }

// 0x80150A50: give a voice its first settings
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXInitChannel(Voice* voice, u32 flags, int input, int auxA, int auxB, int pan, int span, int fader) {
    Channel* channel;
    u32 control;
    u16* mix;
    int enabled;
    channel = &__MIXChannel[voice->index];
    channel->voice = voice;
    channel->flags = flags & 7;
    channel->inputVolume = input;
    channel->auxA = auxA;
    channel->auxB = auxB;
    channel->pan = pan;
    channel->span = span;
    channel->fader = fader;
    __MIXSetPan(channel);
    if (channel->flags & 4)
        channel->input.current = 0;
    else
        channel->input.current = GetVolume(input);
    control = 0;
    switch (__MIXSoundMode) {
    case 0: // mono
        channel->left.current = GetVolume(channel->fader + channel->spanFront);
        channel->right.current = GetVolume(channel->fader + channel->spanFront);
        channel->surround.current = GetVolume(channel->fader + channel->spanBack);
        if (channel->flags & 1) {
            channel->auxALeft.current = GetVolume(channel->auxA + channel->spanFront);
            channel->auxARight.current = GetVolume(channel->auxA + channel->spanFront);
            channel->auxASurround.current = GetVolume(channel->auxA + channel->spanBack - 60);
        } else {
            channel->auxALeft.current = GetVolume(channel->fader + channel->auxA + channel->spanFront);
            channel->auxARight.current = GetVolume(channel->fader + channel->auxA + channel->spanFront);
            channel->auxASurround.current = GetVolume(channel->fader + channel->auxA + channel->spanBack - 60);
        }
        if (channel->flags & 2) {
            channel->auxBLeft.current = GetVolume(channel->auxB + channel->spanFront);
            channel->auxBRight.current = GetVolume(channel->auxB + channel->spanFront);
            channel->auxBSurround.current = GetVolume(channel->auxB + channel->spanBack - 60);
        } else {
            channel->auxBLeft.current = GetVolume(channel->fader + channel->auxB + channel->spanFront);
            channel->auxBRight.current = GetVolume(channel->fader + channel->auxB + channel->spanFront);
            channel->auxBSurround.current = GetVolume(channel->fader + channel->auxB + channel->spanBack - 60);
        }
        break;
    case 1: // stereo
    case 2: // surround
        channel->left.current = GetVolume(channel->fader + channel->panLeft + channel->spanFront);
        channel->right.current = GetVolume(channel->fader + channel->panRight + channel->spanFront);
        channel->surround.current = GetVolume(channel->fader + channel->spanBack);
        if (channel->flags & 1) {
            channel->auxALeft.current = GetVolume(channel->auxA + channel->panLeft + channel->spanFront);
            channel->auxARight.current = GetVolume(channel->auxA + channel->panRight + channel->spanFront);
            channel->auxASurround.current = GetVolume(channel->auxA + channel->spanBack - 60);
        } else {
            channel->auxALeft.current = GetVolume(channel->fader + channel->auxA + channel->panLeft + channel->spanFront);
            channel->auxARight.current = GetVolume(channel->fader + channel->auxA + channel->panRight + channel->spanFront);
            channel->auxASurround.current = GetVolume(channel->fader + channel->auxA + channel->spanBack - 60);
        }
        if (channel->flags & 2) {
            channel->auxBLeft.current = GetVolume(channel->auxB + channel->panLeft + channel->spanFront);
            channel->auxBRight.current = GetVolume(channel->auxB + channel->panRight + channel->spanFront);
            channel->auxBSurround.current = GetVolume(channel->auxB + channel->spanBack - 60);
        } else {
            channel->auxBLeft.current = GetVolume(channel->fader + channel->auxB + channel->panLeft + channel->spanFront);
            channel->auxBRight.current = GetVolume(channel->fader + channel->auxB + channel->panRight + channel->spanFront);
            channel->auxBSurround.current = GetVolume(channel->fader + channel->auxB + channel->spanBack - 60);
        }
        break;
    case 3: // Dolby Pro Logic 2
        channel->left.current = GetVolume(channel->fader + channel->panLeft + channel->spanFront);
        channel->right.current = GetVolume(channel->fader + channel->panRight + channel->spanFront);
        channel->auxBLeft.current = GetVolume(channel->fader + channel->surroundLeft + channel->spanBack);
        channel->auxBRight.current = GetVolume(channel->fader + channel->surroundRight + channel->spanBack);
        if (channel->flags & 1) {
            channel->auxALeft.current = GetVolume(channel->auxA + channel->panLeft + channel->spanFront);
            channel->auxARight.current = GetVolume(channel->auxA + channel->panRight + channel->spanFront);
            channel->auxASurround.current = GetVolume(channel->auxA + channel->surroundLeft + channel->spanBack);
            channel->auxBSurround.current = GetVolume(channel->auxA + channel->surroundRight + channel->spanBack);
        } else {
            channel->auxALeft.current = GetVolume(channel->fader + channel->auxA + channel->panLeft + channel->spanFront);
            channel->auxARight.current = GetVolume(channel->fader + channel->auxA + channel->panRight + channel->spanFront);
            channel->auxASurround.current = GetVolume(channel->fader + channel->auxA + channel->surroundLeft + channel->spanBack);
            channel->auxBSurround.current = GetVolume(channel->fader + channel->auxA + channel->surroundRight + channel->spanBack);
        }
        control |= 0x4000;
        break;
    }
    enabled = OSDisableInterrupts();
    voice->volume = channel->input.current;
    voice->volumeDelta = 0;
    mix = voice->mix;
    if ((*mix++ = channel->left.current))
        control |= 1;
    *mix++ = 0;
    if ((*mix++ = channel->right.current))
        control |= 2;
    *mix++ = 0;
    if ((*mix++ = channel->auxALeft.current))
        control |= 0x10;
    *mix++ = 0;
    if ((*mix++ = channel->auxARight.current))
        control |= 0x20;
    *mix++ = 0;
    if ((*mix++ = channel->auxBLeft.current))
        control |= 0x200;
    *mix++ = 0;
    if ((*mix++ = channel->auxBRight.current))
        control |= 0x400;
    *mix++ = 0;
    if ((*mix++ = channel->auxBSurround.current))
        control |= 0x1000;
    *mix++ = 0;
    if ((*mix++ = channel->surround.current))
        control |= 4;
    *mix++ = 0;
    if ((*mix++ = channel->auxASurround.current))
        control |= 0x80;
    *mix++ = 0;
    voice->mixerControl = control;
    voice->changed |= 0x212;
    OSRestoreInterrupts(enabled);
}

// 0x801518C4: release the channel of a voice
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXReleaseChannel(Voice* voice) { __MIXChannel[voice->index].voice = 0; }

// 0x801518E4: input volume
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetInput(Voice* voice, int volume) {
    Channel* channel = &__MIXChannel[voice->index];
    channel->inputVolume = volume;
    channel->flags |= 0x10000000;
}

// 0x8015190C: send to auxiliary bus A after the fader
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXAuxAPostFader(Voice* voice) {
    Channel* channel = &__MIXChannel[voice->index];
    channel->flags &= ~1;
    channel->flags |= 0x40000000;
}

// 0x8015193C: volume of auxiliary bus A
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetAuxA(Voice* voice, int volume) {
    Channel* channel = &__MIXChannel[voice->index];
    channel->auxA = volume;
    channel->flags |= 0x40000000;
}

// 0x80151964: send to auxiliary bus B after the fader
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXAuxBPostFader(Voice* voice) {
    Channel* channel = &__MIXChannel[voice->index];
    channel->flags &= ~2;
    channel->flags |= 0x40000000;
}

// 0x80151994: volume of auxiliary bus B
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetAuxB(Voice* voice, int volume) {
    if (__MIXSoundMode == 3)
        return;
    Channel* channel = &__MIXChannel[voice->index];
    channel->auxB = volume;
    channel->flags |= 0x40000000;
}

// 0x801519C8: pan, 0 (left) to 127 (right)
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetPan(Voice* voice, int pan) {
    Channel* channel = &__MIXChannel[voice->index];
    if (pan < 0)
        pan = 0;
    else if (pan > 127)
        pan = 127;
    channel->pan = pan;
    __MIXSetPan(channel);
    channel->flags |= 0x40000000;
}

// 0x80151A34: span, 0 (back) to 127 (front)
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetSPan(Voice* voice, int span) {
    Channel* channel = &__MIXChannel[voice->index];
    if (span < 0)
        span = 0;
    else if (span > 127)
        span = 127;
    channel->span = span;
    __MIXSetPan(channel);
    channel->flags |= 0x40000000;
}

// 0x80151AA0: fader
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXSetFader(Voice* voice, int volume) {
    Channel* channel = &__MIXChannel[voice->index];
    channel->fader = volume;
    channel->flags |= 0x40000000;
}

// 0x80151AC8: send changed settings to the voices, once per audio frame
// Name from the official library, identified by use; not in the PS2 symbols.
void MIXUpdateSettings() {
    int i;
    for (i = 0; i < 64; i++) {
        Channel* channel = &__MIXChannel[i];
        Voice* voice = channel->voice;
        int mixChanged;
        int inputChanged;
        u16 control;
        inputChanged = 0;
        mixChanged = 0;
        if (voice == 0)
            continue;
        control = 0;
        if (channel->flags & 0x20000000) {
            channel->input.current = channel->input.target;
            inputChanged = 1;
            channel->flags &= ~0x20000000;
        }
        if (channel->flags & 0x10000000) {
            if (channel->flags & 4)
                channel->input.target = 0;
            else
                channel->input.target = GetVolume(channel->inputVolume);
            inputChanged = 1;
            channel->flags &= ~0x10000000;
            channel->flags |= 0x20000000;
        }
        if (channel->flags & 0x80000000) {
            channel->left.current = channel->left.target;
            channel->right.current = channel->right.target;
            channel->surround.current = channel->surround.target;
            channel->auxALeft.current = channel->auxALeft.target;
            channel->auxARight.current = channel->auxARight.target;
            channel->auxASurround.current = channel->auxASurround.target;
            channel->auxBLeft.current = channel->auxBLeft.target;
            channel->auxBRight.current = channel->auxBRight.target;
            channel->auxBSurround.current = channel->auxBSurround.target;
            mixChanged = 1;
            channel->flags &= ~0x80000000;
        }
        if (channel->flags & 0x40000000) {
            switch (__MIXSoundMode) {
            case 0: // mono
                channel->left.target = GetVolume(channel->fader + channel->spanFront);
                channel->right.target = GetVolume(channel->fader + channel->spanFront);
                channel->surround.target = GetVolume(channel->fader + channel->spanBack - 60);
                if (channel->flags & 1) {
                    channel->auxALeft.target = GetVolume(channel->auxA + channel->spanFront);
                    channel->auxARight.target = GetVolume(channel->auxA + channel->spanFront);
                    channel->auxASurround.target = GetVolume(channel->auxA + channel->spanBack - 60);
                } else {
                    channel->auxALeft.target = GetVolume(channel->fader + channel->auxA + channel->spanFront);
                    channel->auxARight.target = GetVolume(channel->fader + channel->auxA + channel->spanFront);
                    channel->auxASurround.target = GetVolume(channel->fader + channel->auxA + channel->spanBack - 60);
                }
                if (channel->flags & 2) {
                    channel->auxBLeft.target = GetVolume(channel->auxB + channel->spanFront);
                    channel->auxBRight.target = GetVolume(channel->auxB + channel->spanFront);
                    channel->auxBSurround.target = GetVolume(channel->auxB + channel->spanBack - 60);
                } else {
                    channel->auxBLeft.target = GetVolume(channel->fader + channel->auxB + channel->spanFront);
                    channel->auxBRight.target = GetVolume(channel->fader + channel->auxB + channel->spanFront);
                    channel->auxBSurround.target = GetVolume(channel->fader + channel->auxB + channel->spanBack - 60);
                }
                break;
            case 1: // stereo
            case 2: // surround
                channel->left.target = GetVolume(channel->fader + channel->panLeft + channel->spanFront);
                channel->right.target = GetVolume(channel->fader + channel->panRight + channel->spanFront);
                channel->surround.target = GetVolume(channel->fader + channel->spanBack - 60);
                if (channel->flags & 1) {
                    channel->auxALeft.target = GetVolume(channel->auxA + channel->panLeft + channel->spanFront);
                    channel->auxARight.target = GetVolume(channel->auxA + channel->panRight + channel->spanFront);
                    channel->auxASurround.target = GetVolume(channel->auxA + channel->spanBack - 60);
                } else {
                    channel->auxALeft.target = GetVolume(channel->fader + channel->auxA + channel->panLeft + channel->spanFront);
                    channel->auxARight.target = GetVolume(channel->fader + channel->auxA + channel->panRight + channel->spanFront);
                    channel->auxASurround.target = GetVolume(channel->fader + channel->auxA + channel->spanBack - 60);
                }
                if (channel->flags & 2) {
                    channel->auxBLeft.target = GetVolume(channel->auxB + channel->panLeft + channel->spanFront);
                    channel->auxBRight.target = GetVolume(channel->auxB + channel->panRight + channel->spanFront);
                    channel->auxBSurround.target = GetVolume(channel->auxB + channel->spanBack - 60);
                } else {
                    channel->auxBLeft.target = GetVolume(channel->fader + channel->auxB + channel->panLeft + channel->spanFront);
                    channel->auxBRight.target = GetVolume(channel->fader + channel->auxB + channel->panRight + channel->spanFront);
                    channel->auxBSurround.target = GetVolume(channel->fader + channel->auxB + channel->spanBack - 60);
                }
                break;
            case 3: // Dolby Pro Logic 2
                channel->left.target = GetVolume(channel->fader + channel->panLeft + channel->spanFront);
                channel->right.target = GetVolume(channel->fader + channel->panRight + channel->spanFront);
                channel->auxBLeft.target = GetVolume(channel->fader + channel->surroundLeft + channel->spanBack);
                channel->auxBRight.target = GetVolume(channel->fader + channel->surroundRight + channel->spanBack);
                if (channel->flags & 1) {
                    channel->auxALeft.target = GetVolume(channel->auxA + channel->panLeft + channel->spanFront);
                    channel->auxARight.target = GetVolume(channel->auxA + channel->panRight + channel->spanFront);
                    channel->auxASurround.target = GetVolume(channel->auxA + channel->surroundLeft + channel->spanBack);
                    channel->auxBSurround.target = GetVolume(channel->auxA + channel->surroundRight + channel->spanBack);
                } else {
                    channel->auxALeft.target = GetVolume(channel->fader + channel->auxA + channel->panLeft + channel->spanFront);
                    channel->auxARight.target = GetVolume(channel->fader + channel->auxA + channel->panRight + channel->spanFront);
                    channel->auxASurround.target = GetVolume(channel->fader + channel->auxA + channel->surroundLeft + channel->spanBack);
                    channel->auxBSurround.target = GetVolume(channel->fader + channel->auxA + channel->surroundRight + channel->spanBack);
                }
                control |= 0x4000;
                break;
            }
            mixChanged = 1;
            channel->flags &= ~0x40000000;
            channel->flags |= 0x80000000;
        }
        if (inputChanged) {
            voice->volume = channel->input.current;
            voice->volumeDelta = (channel->input.target - channel->input.current) / 160;
            voice->changed |= 0x200;
        }
        if (mixChanged) {
            u16* mix = voice->mix;
            if ((*mix++ = channel->left.current))
                control |= 1;
            if ((*mix++ = (channel->left.target - channel->left.current) / 160))
                control |= 8;
            if ((*mix++ = channel->right.current))
                control |= 2;
            if ((*mix++ = (channel->right.target - channel->right.current) / 160))
                control |= 8;
            if ((*mix++ = channel->auxALeft.current))
                control |= 0x10;
            if ((*mix++ = (channel->auxALeft.target - channel->auxALeft.current) / 160))
                control |= 0x40;
            if ((*mix++ = channel->auxARight.current))
                control |= 0x20;
            if ((*mix++ = (channel->auxARight.target - channel->auxARight.current) / 160))
                control |= 0x40;
            if ((*mix++ = channel->auxBLeft.current))
                control |= 0x200;
            if ((*mix++ = (channel->auxBLeft.target - channel->auxBLeft.current) / 160))
                control |= 0x800;
            if ((*mix++ = channel->auxBRight.current))
                control |= 0x400;
            if ((*mix++ = (channel->auxBRight.target - channel->auxBRight.current) / 160))
                control |= 0x800;
            if ((*mix++ = channel->auxBSurround.current))
                control |= 0x1000;
            if ((*mix++ = (channel->auxBSurround.target - channel->auxBSurround.current) / 160))
                control |= 0x2000;
            if ((*mix++ = channel->surround.current))
                control |= 4;
            if ((*mix++ = (channel->surround.target - channel->surround.current) / 160))
                control |= 8;
            if ((*mix++ = channel->auxASurround.current))
                control |= 0x80;
            if ((*mix++ = (channel->auxASurround.target - channel->auxASurround.current) / 160))
                control |= 0x100;
            voice->mixerControl = control;
            voice->changed |= 0x12;
        }
    }
    if (__MIXDvdStreamAttenUser > __MIXDvdStreamAttenCurrent) {
        __MIXDvdStreamAttenCurrent++;
        AISetStreamVolLeft(streamVolumeTable[__MIXDvdStreamAttenCurrent]);
        AISetStreamVolRight(streamVolumeTable[__MIXDvdStreamAttenCurrent]);
    } else if (__MIXDvdStreamAttenUser < __MIXDvdStreamAttenCurrent) {
        __MIXDvdStreamAttenCurrent--;
        AISetStreamVolLeft(streamVolumeTable[__MIXDvdStreamAttenCurrent]);
        AISetStreamVolRight(streamVolumeTable[__MIXDvdStreamAttenCurrent]);
    }
}
}
