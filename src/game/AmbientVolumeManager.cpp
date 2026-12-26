// Vexx (GJXP51) - ambient light volume
// INFERRED: the file name, from the class.
// Range: 0x800708D8 - 0x80070C98. Owns .rodata 0x802607C0 - 0x802607D0.

#include "game/scene_materials_types.hpp"

// 0x800708D8 (264 bytes)
CLightManager::CLightManager()
    : isEnabled(1), unknown4(0.0f), ambient(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), lightCount(0), scale(1.0f, 1.0f, 1.0f),
      id(0), volume(0), lower(0.0f, 0.0f, 0.0f), upper(0.0f, 0.0f, 0.0f),
      cellX(0.0f), cellY(0.0f), cellZ(0.0f), width(0), height(0), depth(0), updateTime(0),      lowerColor(0.0f, 0.0f, 0.0f, 0.0f), upperColor(0.0f, 0.0f, 0.0f, 0.0f), position(0.0f, 0.0f, 0.0f), unknown156(1), root(0) {
}

extern "C" int GetRawVoxel__FPC21CAmbientVolumeManagerPUiUiUiUi(CLightManager* self, int* data, int x, int y, int z);

// 0x800709E0 (280 bytes)
void CLightManager::Reset() {
    lower.x = 0.0f;
    lower.y = 0.0f;
    lower.z = 0.0f;
    upper.x = 1.0f;
    upper.y = 1.0f;
    upper.z = 1.0f;
    lowerColor.x = 0.0f;
    lowerColor.y = 0.0f;
    lowerColor.z = 0.0f;
    lowerColor.w = 0.0f;
    upperColor.x = 1.0f;
    upperColor.y = 1.0f;
    upperColor.z = 1.0f;
    upperColor.w = 1.0f;
    width = 4;
    height = 4;
    depth = 4;
    unknown156 = 1;
    index = GetRawVoxel__FPC21CAmbientVolumeManagerPUiUiUiUi;
    if (root) {
        delete root;
        root = 0;
    }
    delete[] volume;
    volume = new int[width * width * width];
    x_memset(volume, 255, width * width * width * 4);
    isEnabled = 0;
    ambient.Set(0.0f, 0.0f, 0.0f);
    lightCount = 0;
}

// 0x80070AF8 (124 bytes)
CLightManager::~CLightManager() {
    if (volume) {
        delete[] volume;
        volume = 0;
    }
    if (root) {
        delete root;
        root = 0;
    }
}

void CLightManager::SetPosition() {}
void CLightManager::SetLights() {}
void CLightManager::SetMeshType() {}
void CLightManager::Update() {}
int CLightManager::GetLights() { return 0; }

// No code of the game reads these
extern "C" {
extern const char lbl_802607D0[] = "FILE";
extern const char lbl_802607D8[] = "HEAD";
extern const char lbl_802607E0[] = "AMBI";
extern const char lbl_802607E8[] = "LVNO";
extern const char lbl_802607F0[] = "LHVO";
extern const char lbl_802607F8[] = "BHVO";
extern const float lbl_80260800 = 0.0f;
extern const float lbl_80260804 = 1.0f;
extern const float lbl_80260808 = 176.0f;
extern const float lbl_8026080C = 0.0f;
extern const float lbl_80260810 = 28.0f;
extern const float lbl_80260814 = 0.0f;
extern const float lbl_80260818 = 176.0f;
extern const float lbl_8026081C = 0.0f;
extern const float lbl_80260820 = 255.0f;
extern const float lbl_80260824 = 0.0f;
extern const float lbl_80260828 = 28.0f;
extern const float lbl_8026082C = 0.0f;
}

// 0x80070B8C (108 bytes)
void CLightManager::DefaultVolume(int volumeId) {
    if (volumeId == id)
        Reset();
    ambient.Set(0.1f, 0.1f, 0.1f);
    lightCount = 0;
}

// 0x80070BF8 (40 bytes)
extern "C" int GetRawVoxel__FPC21CAmbientVolumeManagerPUiUiUiUi(CLightManager* self, int* data, int x, int y, int z) {
    return data[z * (self->width * self->height) + y * self->width + x];
}

// 0x80070C20 (120 bytes)
CVolumeNode::~CVolumeNode() {
    for (uint i = 0; i < 8; ++i)
        delete children[i];
    delete[] data;
}

// No code of the game reads these
extern "C" {
extern const float lbl_80260834 = 0.0f;
extern const char lbl_80260838[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260864[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80260880[] = "LVNO";
extern const char lbl_80260888[] = "LHVO";
extern const float lbl_80260890 = 2.0f;
extern const float lbl_80260894 = 1.0f;
extern const unsigned int lbl_80260898 = 0x0000001E;
extern const unsigned int lbl_8026089C = 0x0000001C;
extern const unsigned int lbl_802608A0 = 0x00000016;
extern const unsigned int lbl_802608A4 = 0x00000014;
extern const unsigned int lbl_802608A8 = 0x0000001A;
extern const unsigned int lbl_802608AC = 0x00000018;
extern const unsigned int lbl_802608B0 = 0x00000012;
extern const unsigned int lbl_802608B4 = 0x00000010;
extern const unsigned int lbl_802608B8 = 0x0000000E;
extern const unsigned int lbl_802608BC = 0x0000000C;
extern const unsigned int lbl_802608C0 = 0x00000006;
extern const unsigned int lbl_802608C4 = 0x00000004;
extern const unsigned int lbl_802608C8 = 0x0000000A;
extern const unsigned int lbl_802608CC = 0x00000008;
extern const unsigned int lbl_802608D0 = 0x00000002;
extern const float lbl_802608D4 = 0.0f;
}
