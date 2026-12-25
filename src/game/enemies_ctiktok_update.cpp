// Vexx (GJXP51) - TikTok: update
// Range: 0x801E10D0 - 0x801E11D0 (256 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80286398-0x802863A0, so the constants must stay literals.
#include "game/creature_species.hpp"

// 0x801E10D0 (256 bytes)
void CTikTok::Update(float time) {
    if (!fn_801CD7E8())
        return;
    if (Mode(this) != 5) {
        float scale = Mode(this) == 12 || Mode(this) == 8 || Mode(this) == 10 ? 1.0f : 0.0f;
        m_nudgeScale = scale;
        m_nudgeScaleRate = scale;
        m_increaseScale = 0.0f;
    }
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
}
