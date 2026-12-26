// Vexx (GJXP51) - part_def
// Range: 0x800946F4 - 0x800955A4. CPartDef: the definition of a particle.
#include "game/load_particle_types.hpp"

struct NameValue {
    const char* name;
    int value;
};

extern "C" {
void* GetFunctionAddress__23CParticleFormulaHandlerFPCc(const char* formula);         // finds a formula by its text
int HasCause__6CLinksCFs(CLinks* links, int);
}

// The inline functions belong to this file: normal globals in .text after the static initializer, not linkonce copies.
#pragma implementation
#pragma interface

// Strings of the inline functions in x_debug.hpp, and a constant that no function here reads.
extern const char lbl_80264D58[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80264D84[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80264DA0[] = "Filename not saved in release builds.";
extern const int MAX_TEXTURES__8CPartDef = 64;

static NameValue sAlignTypes[] = {
    {"PARENT", 0},
    {"SCREEN", 1},
    {"SCREENEXACT", 2},
    {"COLLIDE", 3},
    {"GLOBAL_Y", 4},
    {"GLOBAL_UP", 5},
    {"GLOBAL_DOWN", 6},
    {"DIR", 7},
    {"POSITION", 8},
    {"PARENTSALIGN", 9},
};
static NameValue sPlayTypes[] = {
    {"LOOP", 0},
    {"LOOP_RAND", 1},
    {"ONCE", 2},
    {"ONCE_RAND", 3},
    {"TOEND", 4},
    {"TOEND_RAND", 5},
    {"PINGPONG", 6},
    {"PINGPONG_RAND", 7},
    {"RAND", 8},
    {"LIFE", 9},
    {"LIFE_RAND", 10},
};
static NameValue sTextureAlignTypes[] = {
    {"TOPLEFT", 0},
    {"TOPMID", 1},
    {"TOPRIGHT", 2},
    {"MIDLEFT", 3},
    {"CENTER", 4},
    {"MIDRIGHT", 5},
    {"BOTTOMLEFT", 6},
    {"BOTTOMMID", 7},
    {"BOTTOMRIGHT", 8},
};
static NameValue sTextureBlendTypes[] = {
    {"NORMAL", 0},
    {"ADD", 1},
    {"SUBTRACT", 2},
    {"MULTIPLY", 3},
    {"SATURATEX2", 4},
};
static NameValue sColorPickTypes[] = {
    {"NONE", 0},
    {"ONE", 1},
    {"TWO", 2},
    {"THREE", 3},
    {"FOUR", 4},
    {"FORMULA", 5},
};
static NameValue sColorRampTypes[] = {
    {"LINEAR", 0},
    {"ACCEL", 1},
    {"DECEL", 2},
};
static NameValue sPulsePlayTypes[] = {
    {"NONE", 0},
    {"LOOP", 1},
    {"LOOP_RAND", 2},
    {"PINGPONG", 3},
    {"PINGPONG_RAND", 4},
    {"RAND_HOLD", 5},
};
static NameValue sDrawOrderTypes[] = {
    {"DRAWORDER_BEHIND", 0},
    {"DRAWORDER_MIDDLE", 1},
    {"DRAWORDER_SORTED", 2},
    {"DRAWORDER_FRONT", 3},
    {"DRAWORDER_2NDRENDER", 4},
};

// Texture coordinates (left, top, right, bottom) of the frames in a texture that holds 1, 4, 16, 64 or 256 of them.
#define FRAME(n, x, top, bottom) {(x) / n##.0f, top, ((x) + 1) / n##.0f, bottom}
#define ROW2(n, x, top, bottom) FRAME(n, x, top, bottom), FRAME(n, x + 1, top, bottom)
#define ROW4(n, x, top, bottom) ROW2(n, x, top, bottom), ROW2(n, x + 2, top, bottom)
#define ROW8(n, x, top, bottom) ROW4(n, x, top, bottom), ROW4(n, x + 4, top, bottom)
#define ROW16(n, x, top, bottom) ROW8(n, x, top, bottom), ROW8(n, x + 8, top, bottom)
static float sFrames1[1][4] = {FRAME(1, 0, 0.0f, 1.0f)};
static float sFrames4[4][4] = {ROW2(2, 0, 0.0f, 0.5f), ROW2(2, 0, 0.5f, 1.0f)};
static float sFrames16[16][4] = {
    ROW4(4, 0, 0.0f, 0.25f), ROW4(4, 0, 0.25f, 0.5f), ROW4(4, 0, 0.5f, 0.75f), ROW4(4, 0, 0.75f, 1.0f),
};
static float sFrames64[64][4] = {
    ROW8(8, 0, 0.0f, 0.125f), ROW8(8, 0, 0.125f, 0.25f), ROW8(8, 0, 0.25f, 0.375f), ROW8(8, 0, 0.375f, 0.5f),
    ROW8(8, 0, 0.5f, 0.625f), ROW8(8, 0, 0.625f, 0.75f), ROW8(8, 0, 0.75f, 0.875f), ROW8(8, 0, 0.875f, 1.0f),
};
// Bug of the original: 0.5625 stands where 0.625 belongs, so the frames of the tenth row have no height and those of the next row are too high.
static float sFrames256[256][4] = {
    ROW16(16, 0, 0.0f, 0.0625f),    ROW16(16, 0, 0.0625f, 0.125f),  ROW16(16, 0, 0.125f, 0.1875f),  ROW16(16, 0, 0.1875f, 0.25f),
    ROW16(16, 0, 0.25f, 0.3125f),   ROW16(16, 0, 0.3125f, 0.375f),  ROW16(16, 0, 0.375f, 0.4375f),  ROW16(16, 0, 0.4375f, 0.5f),
    ROW16(16, 0, 0.5f, 0.5625f),    ROW16(16, 0, 0.5625f, 0.5625f), ROW16(16, 0, 0.5625f, 0.6875f), ROW16(16, 0, 0.6875f, 0.75f),
    ROW16(16, 0, 0.75f, 0.8125f),   ROW16(16, 0, 0.8125f, 0.875f),  ROW16(16, 0, 0.875f, 0.9375f),  ROW16(16, 0, 0.9375f, 1.0f),
};

// Not read here (INFERRED: the pattern of the texture file names).
const char* g_TextureNamePattern = "num.tga";
// INFERRED: retail has a zero word here that nothing reads.
int lbl_802A625C = 0;

CPartDef::CPartDef() : name(0) {
    flags.bits = 0;
    flags.Set(1, 1);
    flags.Set(16, 1);
    word244 = 0;
    word248 = -1;
    collisionRadius = 0.0f;
    float348 = 0.0f;
    killTime = Abs(0.0f);
    flags.Set(4, 0);
    randomSpeed = 0.0f;
    randomKillTime = Abs(0.0f);
    mass = 1.0f;
    previousCount = 0;
    align = 1;
    framesPerSecond = 1.0f;
    playType = 0;
    pulsePlay = 0;
    pulsesPerSecond = 1.0f;
    colorPick = 1;
    color = Color(255, 255, 255, 255);
    colorRamp = 0;
    drawOrder = 1;
    word444 = -1;
    geometry = 0;
    SetFormulaTime("");
    SetFormulaAlpha("");
    SetFormulaX("");
    SetFormulaY("");
    SetFormulaZ("");
    SetFormulaRed("");
    SetFormulaGreen("");
    SetFormulaBlue("");
    SetFormulaRotationX("");
    SetFormulaRotationY("");
    SetFormulaRotationZ("");
    SetFormulaScaleX("");
    SetFormulaScaleY("");
    SetFormulaScaleZ("");
    linkedTime = 0;
    linkedX = 0;
    linkedY = 0;
    linkedZ = 0;
    linkedRotationX = 0;
    linkedRotationY = 0;
    linkedRotationZ = 0;
    linkedScaleX = 0;
    linkedScaleY = 0;
    linkedScaleZ = 0;
    linked552 = 0;
    linked556 = 0;
    linked560 = 0;
    linked564 = 0;
    word620 = -1;
    oldest = 0;
    oldestAge = -1.0f;
}

CPartDef::~CPartDef() {}

void CPartDef::StreamlineData() {
    flags.Get(0x1000000);
    flags.Set(0x20000000, Rotation().x != 0.0f || Rotation().y != 0.0f || Rotation().z != 0.0f);
    flags.Set(0x40000000, *formulaScaleX.c_str() || *formulaScaleY.c_str() || *formulaScaleZ.c_str() || Vector316().x != -1.0f ||
                              Vector316().y != -1.0f || Vector316().z != -1.0f);
    if (!flags.Get(0x20000) && !flags.Get(0x800)) {
        if (frameCount <= 0)
            x_printf__FPCce("ERROR - Particle bad frame count[%8x].", name.value);
        if (firstFrame > firstFrame + frameCount - 1)
            x_printf__FPCce("ERROR - Particle bad first frame # or bad end frame #[%8x].", name.value);
    }
    if (frameCount <= 1) {
        float340 = 0.0f;
        framesPerSecond = 0.0f;
        float348 = 0.0f;
    }
    if (pulsesPerSecond == 0.0f)
        pulsesPerSecond = framesPerSecond / (float)frameCount;
    color2Percent *= 0.01f;
    if (flags.Get(0x20000))
        frameCount = 0;
    flags.Set(0x800000, HasCause__6CLinksCFs(&links, 1) != 0);
    LinkAllFormulae();
    if (frameCount == 1) {
        switch (playType) {
            case 1: playType = 0; break;
            case 3: playType = 2; break;
            case 5: playType = 4; break;
            case 7: playType = 6; break;
            case 10: playType = 9; break;
        }
    }
}

int CPartDef::LinkAllFormulae() {
    linkedTime = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaTime.c_str());
    linkedScaleX = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaScaleX.c_str());
    linkedScaleY = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaScaleY.c_str());
    linkedScaleZ = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaScaleZ.c_str());
    linked564 = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaAlpha.c_str());
    if (!flags.Get(0x1000)) {
        linkedX = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaX.c_str());
        linkedY = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaY.c_str());
        linkedZ = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaZ.c_str());
        linkedRotationX = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaRotationX.c_str());
        linkedRotationY = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaRotationY.c_str());
        linkedRotationZ = GetFunctionAddress__23CParticleFormulaHandlerFPCc(formulaRotationZ.c_str());
    }
    return 1;
}

// Finds a name in a table. A name that is not there gives the first value.
#define FIND_VALUE(table, name)                                  \
    for (unsigned int i = 0; i < sizeof(table) / sizeof(table[0]); ++i) \
        if (x_strcmp__FPCcT0(name, table[i].name) == 0)          \
            return table[i].value;                               \
    return table[0].value

// String of the inline functions that wait for a resource.
extern const char lbl_80265074[] = "Blocking on an async load for CRC=%x.\n";

// Not read by the functions of this file (INFERRED names).
x_std::string g_EmptyText("");
Vector3 g_NoVector(0.0f, 0.0f, 0.0f);
Vector3 g_OneVector(1.0f, 1.0f, 1.0f);
Vector3 g_MinusOneVector(-1.0f, -1.0f, -1.0f);

inline int CPartDef::GetAlignType(const char* name) { FIND_VALUE(sAlignTypes, name); }
inline int CPartDef::GetPlayType(const char* name) { FIND_VALUE(sPlayTypes, name); }
inline int CPartDef::GetTexAlignType(const char* name) { FIND_VALUE(sTextureAlignTypes, name); }
inline int CPartDef::GetTexBlendType(const char* name) { FIND_VALUE(sTextureBlendTypes, name); }
inline int CPartDef::GetColorPickType(const char* name) { FIND_VALUE(sColorPickTypes, name); }
inline int CPartDef::GetColorRampType(const char* name) { FIND_VALUE(sColorRampTypes, name); }
inline int CPartDef::GetPulsePlayType(const char* name) { FIND_VALUE(sPulsePlayTypes, name); }
inline int CPartDef::GetDrawOrderType(const char* name) { FIND_VALUE(sDrawOrderTypes, name); }

inline void CPartDef::SetFramesPerTexture(int frames) {
    if (frames == 0) {
        framesPerSide = 0;
        frameTable = sFrames1[0];
    } else if (frames == 1) {
        framesPerSide = 1;
        frameTable = sFrames1[0];
    } else if (frames == 4) {
        framesPerSide = 2;
        frameTable = sFrames4[0];
    } else if (frames == 16) {
        framesPerSide = 4;
        frameTable = sFrames16[0];
    } else if (frames == 64) {
        framesPerSide = 8;
        frameTable = sFrames64[0];
    } else if (frames == 256) {
        framesPerSide = 16;
        frameTable = sFrames256[0];
    }
}

inline void CPartDef::ConsiderPossibleOldestParticle(void* particle, float age) {
    if (age > oldestAge) {
        oldest = particle;
        oldestAge = age;
    }
}
