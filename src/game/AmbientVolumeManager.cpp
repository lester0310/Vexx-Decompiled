// Vexx (GJXP51) - ambient light volume
// INFERRED: the file name, from the class.
// Range: 0x800708D8 - 0x80070C98. Owns .rodata 0x802607C0 - 0x802607D0.

#include "game/scene_materials_types.hpp"

extern "C" const float lbl_80260830;  // 0.1f. Constants of removed functions stand between it and the range of this unit.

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

// 0x80070B8C (108 bytes)
void CLightManager::DefaultVolume(int volumeId) {
    if (volumeId == id)
        Reset();
    ambient.Set(lbl_80260830, lbl_80260830, lbl_80260830);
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
