// ClimbingLegsBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv (1440 B), bone callback in the CPlayerObject family
// (PS2 name suggestion: CPlayerObject::ClimbingLegsBoneCallBack, low).
// Probes forward from the bone with a 0.2 radius sphere; on a hit, yaws the
// bone matrix at this+3768 by (0.7 - distance) * 100 degrees, then returns
// b * bone. Matrix inlines follow the engine math library (RotateY, RADIAN); the
// reach/radius constants are const locals declared first, which puts them
// first in the .rodata pool (owned: 0x8027C268..0x8027C288).

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

#define PI (3.141592653589793238462643f)
#define RADIAN(A) ((float)(((A) * (PI / 180.0f))))

extern "C" {
float x_sqrt__Ff(float);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
void fn_802213BC(matrix4*, const matrix4*, const matrix4*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
}

static inline void RotateY(matrix4& m, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f) return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    matrix4 Result;
    fn_802213BC(&Result, &T, &m);
    m = Result;
}

static inline const matrix4& GetBone(CPlayerObject* player) {
    if (player->m_oldParts) {
        CActor* parent = player->m_parent;
        player->RecomputeMatrices(parent ? parent->Refresh() : 0);
        player->m_oldParts = 0;
    }
    return player->m_objectToWorld;
}

const matrix4* CPlayerObject::ClimbingLegsBoneCallBack(const matrix4*, const matrix4* b, const vector3&, int, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    const float radius = 0.2f;
    const float reach = 0.7f;
    CCollision col;
    player->m_boneMatrix.Identity();
    vector3 v1(0.0f, -0.3f, reach);
    vector3 v2(0.0f, 0.0f, -0.7f);
    v1 = GetBone(player).TransformNoTranslate(v1);
    v2 = GetBone(player).TransformNoTranslate(v2);
    const vector3& pos = player->m_position;
    vector3 p = pos + v1;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(player->m_level, col, player, 3, p, v2, radius)) {
        vector3 src = SourcePosition__10CCollisionCFv(&col);
        vector3 delta = src - p;
        float dist = x_sqrt__Ff(delta.LengthSquared());
        RotateY(player->m_boneMatrix, RADIAN((reach - dist) * 100.0f));
    }
    player->m_boneMatrix = MultiplyAffine(*b, player->m_boneMatrix);
    return &player->m_boneMatrix;
}
