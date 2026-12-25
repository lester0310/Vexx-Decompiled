// Vexx (GJXP51): the fog manager of the GameCube
// Range: 0x80204170 - 0x802046AC. Owns .rodata 0x802891E0-0x80289250, so the constants must stay literals.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_802891E0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028920C[] = "OS HALTED in DebugHalt()\n";
}

struct packed_color {
    u8 r, g, b, a;
    packed_color(u8 red, u8 green, u8 blue, u8 alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};
static inline packed_color Pack(const vector3& v) {
    return packed_color((u8)(int)(v.x * 255.99f), (u8)(int)(v.y * 255.99f), (u8)(int)(v.z * 255.99f), 255);
}

// 0x80204170 (392 bytes)
CPS2FogManager::CPS2FogManager() {
    unknown16 = 1;
    unknown20 = 0;
    unknown24 = 0;
    if (lbl_8030AA38.useFog) {
        start = lbl_8030AA38.fogStart;
        end = lbl_8030AA38.fogEnd;
        density = lbl_8030AA38.fogDensity;
        *(packed_color*)&fogColor = Pack(lbl_8030AA38.fogColor);
    }
    vectors[0].Zero();
    vectors[1].Zero();
    vectors[2].Zero();
    vectors[3].Zero();
    fn_80014604(0);
    fn_80014668(2);
    fn_800146B8(fogColor);
    fn_80014744(start);
    fn_80014794(end);
}

// 0x802042F8 (368 bytes)
void CPS2FogManager::SetColor(color c) {
    if (IsEnabled() && lbl_8030AA38.copyFog) {
        lbl_8030AA38.fogColor.Set((c.value >> 24) / 255.0f, ((c.value >> 16) & 255) / 255.0f, ((c.value >> 8) & 255) / 255.0f);
    }
    if (lbl_8030AA38.useFog)
        *(packed_color*)&fogColor = Pack(lbl_8030AA38.fogColor);
    else
        fogColor = c;
    fn_800146B8(fogColor);
}

// 0x80204468 (48 bytes)
CPS2FogManager::~CPS2FogManager() {}

// 0x80204498 (112 bytes)
void CPS2FogManager::Enable() {
    if (IsActive()) {
        fn_80014604(1);
        enabled = 1;
    } else {
        Disable();
    }
}

// 0x80204508 (56 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2FogManager::Disable() {
    fn_80014604(0);
    enabled = 0;
}

static inline float AdjustedEnd(float start, float end, float density) {
    if (density <= 0.01f)
        return 100000.0f;
    return start + ((end - start) / density - start);
}

// 0x80204540 (280 bytes)
void CPS2FogManager::SetRange(float start_, float end_, float density_) {
    if (IsEnabled() && lbl_8030AA38.copyFog) {
        lbl_8030AA38.fogStart = start_;
        lbl_8030AA38.fogEnd = end_;
        lbl_8030AA38.fogDensity = density_;
    }
    if (lbl_8030AA38.useFog) {
        start = lbl_8030AA38.fogStart;
        end = lbl_8030AA38.fogEnd;
        density = lbl_8030AA38.fogDensity;
    } else {
        start = start_;
        end = end_;
        density = density_;
    }
    scale = start != end ? 1.0f / (end - start) : 0.0f;
    fn_80014744(start);
    fn_80014794(AdjustedEnd(start, end, density));
}

// 0x80204658 (4 bytes)
void CPS2FogManager::unused4() {}

// 0x8020465C (28 bytes)
void CPS2FogManager::SetVector(int i, float x, float y, float z, float w) { vectors[i].Set(x, y, z, w); }

// 0x80204678 (4 bytes)
void CPS2FogManager::unused6() {}

// 0x8020467C (48 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2FogManager::SetVector(int i, const vector4& value) { vectors[i] = value; }
