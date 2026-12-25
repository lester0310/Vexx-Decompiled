#include "game/player.hpp"

extern "C" {
void JumpAdvance__13CPlayerObjectFR6CActorf(CPlayerObject*);

}

void CPlayerObject::JumpCarryingActorAdvance(CActor& owner, float) {
    CPlayerObject* actor = static_cast<CPlayerObject*>(&owner);
    if (actor->m_carried == 0)
    {
        actor->m_privateSettings &= 0xFEFFFFFF;

        actor->SetMode(0x1E);
    }
    else
    {
        JumpAdvance__13CPlayerObjectFR6CActorf(actor);
        actor->SetCarriedActorPositionRotation();
    }
}
