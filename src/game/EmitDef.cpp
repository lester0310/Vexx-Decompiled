// Vexx (GJXP51) - CEmitDef: the definition of an emitter
// INFERRED: the file name, from the class.
// Range: 0x8012AEDC - 0x8012B0B4 (472 bytes, 4 functions). Built with -mps-float. Owns .rodata 0x8026F744-0x8026F8D0.
#include "game/emit_def.hpp"

struct GameSettings {
    char unknown0[40];
    float m_drawDistance;  // 40
};
struct ParticleGame {
    char unknown0[156];
    GameSettings* m_settings;  // 156
};
extern "C" ParticleGame* _g_Game;

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026F744[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F770[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026F78C[] = "Filename not saved in release builds.";
}

// The names of the shapes in the text files. An unknown name gives the number of the first one.
struct ShapeName {
    const char* m_name;
    int m_shape;
};
extern "C" ShapeName lbl_802A6530[] = {
    {"POINT", 0},
    {"LINE", 1},
    {"RECT", 2},
    {"RECT_EDGE", 3},
    {"TRI", 4},
    {"TRI_EDGE", 5},
    {"TRI_CENTER", 6},
    {"CIRCLE", 7},
    {"SPHERE", 8},
    {"SPHERE_EDGE", 9},
    {"BOX", 10},
    {"BOX_EDGE", 11},
    {"CYLINDER", 12},
    {"CYLINDER_EDGE", 13},
    {"CONE", 14},
    {"CONE_EDGE", 15},
    {"CONIC", 16},
    {"CONIC_EDGE", 17},
    {"ENAGON", 18},
    {"ENAGON_EDGE", 19},
    {"PYRAMID", 20},
    {"PYRAMID_EDGE", 21},
};

// 0x8012AEDC (244 bytes)
void CEmitDef::Clear() {
    flags = 0;
    name = x_std::string();
    maxParticles = 0;
    totalParticles = 0;
    minDistance = 0.0f;
    shape = 0;
    firstDelay = 0.0f;
    delay = 0.0f;
    maxDistance = -1.0f;
    points = 1;
    SetFlag(1, 0);
    SetFlag(2, 0);
    effect = 0;
    chanceToChange = 0.0f;
    chanceToEmit = 1.0f;
    SetFlag(4, 1);
    randomAngle = 0.0f;
    SetFlag(8, 1);
}

// String of the inline functions that wait for a resource; not used in this build
extern "C" const char lbl_8026F89C[] = "Blocking on an async load for CRC=%x.\n";

// 0x8012AFD0 (64 bytes)
CEmitDef::CEmitDef() : name(0), effectName(0), simpleEffectName(0) { Clear(); }

// 0x8012B010 (64 bytes)
// Without a distance of its own, an emitter stops a little behind the last things that are drawn.
void CEmitDef::StreamlineData() {
    if (maxDistance <= 0.0f) {
        float distance = _g_Game->m_settings->m_drawDistance * 1.1f;
        maxDistance = distance * distance;
    }
}

// 0x8012B050 (100 bytes)
int CEmitDef::GetShapeType(char* text) {
    const ShapeName* at = lbl_802A6530;
    const ShapeName* last = lbl_802A6530 + 21;
    do {
        if (x_strcmp__FPCcT0(text, at->m_name) != 0) {
            at++;
        } else {
            return at->m_shape;
        }
    } while (at <= last);
    return lbl_802A6530[0].m_shape;
}

extern "C" const char lbl_8026F8CC[] = "";  // of another inline function of x_debug.hpp
