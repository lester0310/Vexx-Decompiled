#include "game/player.hpp"

extern "C" {
unsigned int FollowBehavior__13CJinxedCameraCFv(void* self);

}

int CPlayerObject::ShouldCollideWith(const CActor& target) const {
    if (FollowBehavior__13CJinxedCameraCFv(m_level) & 0x10) {
        MiniGame::CMiniGameReferee* referee = *(MiniGame::CMiniGameReferee**)(reinterpret_cast<char*>(m_level) + 0x3ac);
        if (referee->NoCollisionWith(this, &target) != 0) {
            return 0;
        }
    }

    CActorMode* sub = m_mode.Get();
    int type = sub != 0 ? sub->m_current : 0;
    if (type == 0x29 && &target == m_grip.m_left) {
        return 0;
    }

    return unknown3472.m_target != &target;
}
