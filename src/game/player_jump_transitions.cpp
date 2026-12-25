

#include "game/player.hpp"

extern "C" const float lbl_8027CD0C;
extern "C" const float lbl_8027CD10;
extern "C" const float lbl_8027CD14;
extern "C" float lbl_8027CD18;
extern "C" const float lbl_8027CD1C;
extern "C" void fn_8017A108(void* player, float value);
extern "C" void fn_80251C3C(void* list, void* first);

// The preceding jump setup selects the configured vertical speed and records
// whether the previous mode was 0x56 before entering the jump state.
void CPlayerObject::JumpSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    player->ZeroPitchAndRoll();
    float verticalSpeed = player->m_parameters.fJumpInitialYVelocity;
    if (player->m_physics == 0)
        player->AddPhysics();
    CBasicPhysics* physics = player->m_physics;
    physics->m_velocity.y = verticalSpeed;
    player->unknown2668 = 0x0F;
    CActorMode* mode = player->m_mode.Get();
    int previousMode = mode != 0 ? mode->m_previous : 0;
    if (previousMode == 0x56)
        player->unknown1432 = 1;
    else
        player->unknown1432 = 0;
    player->m_cliffGrabDelay = lbl_8027CD0C;
}

// A button that the opponent of a mini game wants to press. INFERRED: the names.
struct QueuedButton {
    unsigned int m_button;
    int unknown4[3];
};

// JumpExit: the object at 0x288 owns a contiguous 16-byte-entry list.
// Only its first entry is removed, and only when its first word is nonzero.
extern "C" void fn_80193DE4(CPlayerObject* player) {
    if ((player->unknown2668 & 0x20U) != 0)
        player->m_yawStep = lbl_8027CD10;

    char* owner = reinterpret_cast<char*>(player->m_miniGameAI);
    bool valid=owner!=0;
    if(valid)
    {
        VectorOf<QueuedButton>* list = reinterpret_cast<VectorOf<QueuedButton>*>(owner + 0x2B0);
        QueuedButton* first = list->m_first;
        QueuedButton* end = list->m_last;
        int remove=0; if(end>first)remove=(first->m_button==0);
        if(remove)
            fn_80251C3C(list, first);
    }
}

// Starts the adjacent jump transition with the configured vertical speed.
void CPlayerObject::DoubleJumpSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    float verticalSpeed = player->m_parameters.fDoubleJumpInitialYVelocity;
    if (player->m_physics == 0)
        player->AddPhysics();

    CBasicPhysics* physics = player->m_physics;
    physics->m_velocity.y = verticalSpeed;
    unsigned int& jump = player->unknown2668;
    float& delay = player->m_cliffGrabDelay;
    jump = 0x0F;
    delay = lbl_8027CD14;
    float zero=lbl_8027CD18;
    int stopped=(player->m_stickX==zero && player->m_stickY==zero);
    if(!stopped)
    {
        player->CalculateDesiredChangeInYawScreenRelative();
        fn_8017A108(player, zero);
    }
}

void CPlayerObject::FallSetup(CActor&) {}

void CPlayerObject::FallExit(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    player->unknown1432 = 0;
    player->unknown2808 = lbl_8027CD1C;
}
