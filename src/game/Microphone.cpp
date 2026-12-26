// Microphone, 0x800E2014 - 0x800E2220.
// INFERRED: the file name, from the class.
#pragma implementation "microphone.hpp"
#include "game/microphone.hpp"

class CGame;
struct SoundVector {
    float x, y, z;
};
struct Listener {
    SoundVector position, velocity, forward, up;
    float unknown48[16];
};
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268B88[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268BB4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268BD0[] = "Filename not saved in release builds.";

CLevel* TopmostLevel__5CGameCFUiii(const CGame*, unsigned int, int, int);
void AAA_Set3dListenerValue(int, const Listener*);
extern CGame* _g_Game;
}

void CMicrophone::Update(float time) {
    CActor::Update(time);
    if (m_level->m_properties.m_flags & 0x400) return;
    CLevel* level = TopmostLevel__5CGameCFUiii(_g_Game, 1, 1, 1);
    if (m_isDisabled || (level && level != m_level)) return;
    Listener listener;
    vector3 position = m_position;
    listener.position.x = position.x;
    listener.position.y = position.y;
    listener.position.z = position.z;
    vector3 velocity = m_physics ? m_physics->m_velocity : m_ZeroVector;
    listener.velocity.x = velocity.x;
    listener.velocity.y = velocity.y;
    listener.velocity.z = velocity.z;
    vector3 forward = ForwardInWorld();
    listener.forward.x = forward.x;
    listener.forward.y = forward.y;
    listener.forward.z = forward.z;
    vector3 up = UpwardInWorld();
    listener.up.x = up.x;
    listener.up.y = -up.y;
    listener.up.z = up.z;
    AAA_Set3dListenerValue(15, &listener);
}

CMicrophone::CMicrophone(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
}

CMicrophone::~CMicrophone() {}

void CMicrophone::Initialize() {
    m_updateOrder = 127;
    m_isDisabled = 0;
    m_kinds |= 0x800;
    SetRendered(0);
}

// String of the inline functions that wait for a resource.
extern "C" {
extern const char lbl_80268BF8[] = "Blocking on an async load for CRC=%x.\n";
}
