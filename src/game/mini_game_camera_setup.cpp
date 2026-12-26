// Vexx (GJXP51) - CMiniGameCameraBehavior: the end of MiniGameCameraBehavior.cpp, after the constructor
// Range: 0x801ADEB0 - 0x801AE064 (436 bytes, 6 functions). Owns .rodata 0x80281170-0x8028117C.
#include "game/camera_math.hpp"
#include "game/mini_game_camera.hpp"

// 0x801ADEB0 (108 bytes)
void CMiniGameCameraBehavior::Initialize() {
    m_lineOfSightMode = LINE_OF_SIGHT_OF_START;
    m_lineOfSight.Set(0.0f, 0.0f, -1.0f);
    unknown740.Set(0.0f, 0.0f, -1.0f);
    SetAll(m_averagePosition, 0.0f);
    AddPhysics();
}

// 0x801ADF1C (96 bytes)
int CMiniGameCameraBehavior::AddActorToKeepInView(CActor* actor) {
    int isAdded = 0;
    if (!m_actors.Has(actor) && !actor->m_hasEnded) {
        m_actors.Add(actor);
        isAdded = 1;
    }
    return isAdded;
}

// 0x801ADF7C (84 bytes)
int CMiniGameCameraBehavior::RemoveActorToKeepInView(CActor* actor) {
    int isRemoved = 0;
    if (m_actors.Has(actor)) {
        m_actors.Erase(actor);
        isRemoved = 1;
    }
    return isRemoved;
}

// 0x801ADFD0 (36 bytes)
void CMiniGameCameraBehavior::RemoveAllActorsToKeepInView() { m_actors.clear(); }

// 0x801ADFF4 (52 bytes)
void CMiniGameCameraBehavior::TurnOn() {
    CCameraBehavior::TurnOn();
    m_hasLineOfSight = 0;
}

// 0x801AE028 (60 bytes)
void CMiniGameCameraBehavior::Setup() {
    CCameraBehavior::Setup();
    SetMass__13CBasicPhysicsFf(m_physics, 1.0f);
}
