// Vexx (GJXP51) - the objects in the sky: asteroids, islands, clouds and meteors
// INFERRED: the file name. The class names are proven: the table of actor types gives each name with the function that makes the class.
// Range: 0x801AA3C0 - 0x801AA6D8 (792 bytes, 13 functions).
#include "game/backdrop_class.hpp"

// 0x801AA3C0 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
CAsteroidBelt::CAsteroidBelt(const char* name, const char* className, const char* geometryFileName)
    : CInitialPositionBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AA404 (36 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CAsteroidBelt::Initialize() { SetRenderOrder(5); }

// 0x801AA428 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
CCentralIsland::CCentralIsland(const char* name, const char* className, const char* geometryFileName)
    : CInitialPositionBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AA46C (36 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CCentralIsland::Initialize() { SetRenderOrder(7); }

// 0x801AA490 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
CClouds::CClouds(const char* name, const char* className, const char* geometryFileName)
    : CInitialPositionBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AA4D4 (36 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CClouds::Initialize() { SetRenderOrder(9); }

// 0x801AA4F8 (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
CInitialPositionBackdrop::CInitialPositionBackdrop(const char* name, const char* className, const char* geometryFileName)
    : CBackdrop(name, className, geometryFileName) {}

// 0x801AA534 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CInitialPositionBackdrop::Setup() {
    m_offset = m_position;
    CActor::Setup();
}

// 0x801AA578 (144 bytes)
void CInitialPositionBackdrop::UpdatePosition() {
    vector3 position;
    GetCurrentCameraPosition(position);
    vector3 to = position;
    to += m_offset;
    SetPosition(to);
}

// 0x801AA608 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
CMeteor::CMeteor(const char* name, const char* className, const char* geometryFileName)
    : CInitialPositionBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AA64C (36 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CMeteor::Initialize() { SetRenderOrder(8); }

// 0x801AA670 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
COuterIsland::COuterIsland(const char* name, const char* className, const char* geometryFileName)
    : CInitialPositionBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AA6B4 (36 bytes)
// Name INFERRED (not recovered): describes what the code does.
void COuterIsland::Initialize() { SetRenderOrder(6); }
