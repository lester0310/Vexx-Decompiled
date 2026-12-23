// Vexx (GJXP51) - part_def
// Range: 0x800946F4 - 0x80095578. CPartDef: the definition of a particle.
#include "game/load_particle_types.hpp"

inline void* operator new(unsigned int, x_std::string* place) { return place; }

struct NameValue {
    const char* name;
    int value;
};

extern "C" {
void* fn_8009FFDC(const char* formula);         // finds a formula by its text
int fn_80057360(CLinks* links, int);
extern const NameValue lbl_802A4B50[10];        // align types
extern const NameValue lbl_802A4BA0[11];        // play types
extern const NameValue lbl_802A4BF8[9];         // texture align types
extern const NameValue lbl_802A4C40[5];         // texture blend types
extern const NameValue lbl_802A4C68[6];         // color pick types
extern const NameValue lbl_802A4C98[3];         // color ramp types
extern const NameValue lbl_802A4CB0[6];         // pulse play types
extern const NameValue lbl_802A4CE0[5];         // draw order types
extern const float lbl_802A4D08[];              // corners of the frames in a texture of 1, 4, 16, 64 and 256 frames
extern const float lbl_802A4D18[];
extern const float lbl_802A4D58[];
extern const float lbl_802A4E58[];
extern const float lbl_802A5258[];
extern x_std::string lbl_80308220;
extern Vector3 lbl_80308224, lbl_80308230, lbl_8030823C;
}

inline void SetText(x_std::string& target, const char* text) { target = x_std::string(text); }

CPartDef::CPartDef() : name(0) {
    flags.bits = 0;
    flags.Set(1, 1);
    flags.Set(16, 1);
    word244 = 0;
    word248 = -1;
    collisionRadius = 0.0f;
    float348 = 0.0f;
    killTime = 0.0f;
    flags.Set(4, 0);
    randomSpeed = 0.0f;
    randomKillTime = 0.0f;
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
    SetText(formulaTime, "");
    SetText(formulaAlpha, "");
    SetText(formulaX, "");
    SetText(formulaY, "");
    SetText(formulaZ, "");
    SetText(formulaRed, "");
    SetText(formulaGreen, "");
    SetText(formulaBlue, "");
    SetText(formulaRotationX, "");
    SetText(formulaRotationY, "");
    SetText(formulaRotationZ, "");
    SetText(formulaScaleX, "");
    SetText(formulaScaleY, "");
    SetText(formulaScaleZ, "");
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
    flags.Set(0x800000, fn_80057360(&links, 1) != 0);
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
    linkedTime = fn_8009FFDC(formulaTime.c_str());
    linkedScaleX = fn_8009FFDC(formulaScaleX.c_str());
    linkedScaleY = fn_8009FFDC(formulaScaleY.c_str());
    linkedScaleZ = fn_8009FFDC(formulaScaleZ.c_str());
    linked564 = fn_8009FFDC(formulaAlpha.c_str());
    if (!flags.Get(0x1000)) {
        linkedX = fn_8009FFDC(formulaX.c_str());
        linkedY = fn_8009FFDC(formulaY.c_str());
        linkedZ = fn_8009FFDC(formulaZ.c_str());
        linkedRotationX = fn_8009FFDC(formulaRotationX.c_str());
        linkedRotationY = fn_8009FFDC(formulaRotationY.c_str());
        linkedRotationZ = fn_8009FFDC(formulaRotationZ.c_str());
    }
    return 1;
}

// Finds a name in a table. A name that is not there gives the first value.
#define FIND_VALUE(table, name)                                  \
    for (unsigned int i = 0; i < sizeof(table) / sizeof(table[0]); ++i) \
        if (x_strcmp__FPCcT0(name, table[i].name) == 0)          \
            return table[i].value;                               \
    return table[0].value

extern "C" {
// Makes and releases the constants of this file.
void fn_800950C8(int initialize, unsigned int priority) {
    if (priority == 0xFFFF) {
        if (initialize) {
            new (&lbl_80308220) x_std::string("");
            lbl_80308224.Set(0.0f, 0.0f, 0.0f);
            lbl_80308230.Set(1.0f, 1.0f, 1.0f);
            lbl_8030823C.Set(-1.0f, -1.0f, -1.0f);
        } else {
            lbl_80308220.~string();
        }
    }
}

// GetAlignType
int fn_80095188(const char* name) { FIND_VALUE(lbl_802A4B50, name); }
// GetPlayType
int fn_800951EC(const char* name) { FIND_VALUE(lbl_802A4BA0, name); }
// GetTexAlignType
int fn_80095250(const char* name) { FIND_VALUE(lbl_802A4BF8, name); }
// GetTexBlendType
int fn_800952B4(const char* name) { FIND_VALUE(lbl_802A4C40, name); }
// GetColorPickType
int fn_80095318(const char* name) { FIND_VALUE(lbl_802A4C68, name); }
// GetColorRampType
int fn_8009537C(const char* name) { FIND_VALUE(lbl_802A4C98, name); }
// GetPulsePlayType
int fn_800953E0(const char* name) { FIND_VALUE(lbl_802A4CB0, name); }
// GetDrawOrderType
int fn_80095444(const char* name) { FIND_VALUE(lbl_802A4CE0, name); }

// SetFramesPerTexture
void fn_800954A8(CPartDef* self, int frames) {
    if (frames == 0) {
        self->framesPerSide = 0;
        self->frameTable = lbl_802A4D08;
    } else if (frames == 1) {
        self->framesPerSide = 1;
        self->frameTable = lbl_802A4D08;
    } else if (frames == 4) {
        self->framesPerSide = 2;
        self->frameTable = lbl_802A4D18;
    } else if (frames == 16) {
        self->framesPerSide = 4;
        self->frameTable = lbl_802A4D58;
    } else if (frames == 64) {
        self->framesPerSide = 8;
        self->frameTable = lbl_802A4E58;
    } else if (frames == 256) {
        self->framesPerSide = 16;
        self->frameTable = lbl_802A5258;
    }
}

// ConsiderPossibleOldestParticle
void fn_80095534(CPartDef* self, void* particle, float age) {
    if (age > self->oldestAge) {
        self->oldest = particle;
        self->oldestAge = age;
    }
}

void fn_8009554C() { fn_800950C8(1, 0xFFFF); }
void fn_80095578() { fn_800950C8(0, 0xFFFF); }
}
