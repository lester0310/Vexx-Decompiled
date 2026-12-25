

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

// The caller forwards its own fourth argument `e`. It is already in r6, so both copies disappear after allocation, but the extra
// instruction gives the retail register order.
void CPlayerObject::LeaningSpineBoneCallBack(const matrix4* a, const matrix4* b, const vector3&, int e, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 m = MultiplyAffine(player->m_objectToWorld, *a);
    m.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
    player->ActualLeaningSpineBoneCallBack(&m, b, e);
}
