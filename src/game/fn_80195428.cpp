#include "game/player.hpp"

extern "C" {
void fn_8016D960(CPlayerObject*);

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
        fn_8016D960(actor);
        actor->SetCarriedActorPositionRotation();
    }
}
