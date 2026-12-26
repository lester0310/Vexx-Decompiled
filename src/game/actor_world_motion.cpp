// CActor: region callbacks, directions in the world, movement and rendering.
#include "game/actor.hpp"

extern const vector3 m_Forward__6CActor, m_Backward__6CActor, m_Rightward__6CActor, m_Leftward__6CActor, m_Upward__6CActor;
extern const float lbl_80267C74;
extern "C" char NoMotion_12675[];
extern "C" void __dt__9CAutoSpinFv(void*, int);

int CActor::HandleCollisionFromParticle(CParticle&, const CCollision&) { return 1; }
void CActor::HandleEntryIntoRegion(CRegion&) {}
void CActor::HandleExitFromRegion(CRegion&) {}

void CActor::HandleNudge(unsigned int nudge, float) {
    if (nudge) m_isNudged = 1;
}

void CActor::HandleSpawnedParticle(CParticle&, const char*) {}

vector3 CActor::ForwardInWorld() const { return UnscaledWorldDirection(m_Forward__6CActor); }
vector3 CActor::BackwardInWorld() const { return UnscaledWorldDirection(m_Backward__6CActor); }
vector3 CActor::RightwardInWorld() const { return UnscaledWorldDirection(m_Rightward__6CActor); }
vector3 CActor::LeftwardInWorld() const { return UnscaledWorldDirection(m_Leftward__6CActor); }
vector3 CActor::UpwardInWorld() const { return UnscaledWorldDirection(m_Upward__6CActor); }

void CActor::HandleExitByActor(CActor& other) {
    if (m_isActive) HandleCause(13, &other, 0);
}

int CActor::Move(const vector3& movement, CCollisionSubspace* subspace, int flags) {
    CCollision collision;
    CCollisionResponse response;
    response.m_flags = flags;
    return Move(movement, collision, response, subspace);
}

void CActor::ClearShove() {
    vector3* shove = &m_shove;
    shove->x = shove->y = shove->z = lbl_80267C74;
}

void CActor::HandleBeingCrushed(CActor*) {}
void CActor::HandleCrushingOther(CActor&) {}

void CActor::SetRendered(int isRendered) {
    if (isRendered) AddPublicSetting(kIsRendered);
    else RemovePublicSetting(kIsRendered);
    int isIndependent = HasPrivateSetting(kParticlesAreIndependent);
    if (!isIndependent) SuppressParticles(!isRendered);
}

extern "C" void fn_800D3AE0() {
    __dt__9CAutoSpinFv(NoMotion_12675, 2);
}
