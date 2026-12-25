

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

const matrix4* CPlayerObject::ClimbingRightHandBoneCallBack(const matrix4* a, const matrix4* b, const vector3& c, int e, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    if (player->m_hasAutoTarget != 0) {
        return player->ActualArmTrackEnemyCallBack(a, b, c, e, static_cast<ePlayerCurrentlyMovingHand>(1));
    } else {
        matrix4 m = MultiplyAffine(player->m_objectToWorld, *a);
        m.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
        CActorMode* mode = player->m_mode.Get();
        int type = mode ? mode->m_current : 0;
        if (type == 52) {
            return &(player->m_boneMatrix = *b);
        } else {
            return player->m_climb.ClimbingArmIKResolve(&m, e, static_cast<ePlayerCurrentlyMovingHand>(1));
        }
    }
}
