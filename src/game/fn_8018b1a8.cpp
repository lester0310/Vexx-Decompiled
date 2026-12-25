// ActualLeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i (5760 B), bone callback in the CPlayerObject family
// (PS2 name suggestion: CPlayerObject::ActualLeaningRootBoneCallBack, medium).
// Smooths the ground normal at this+0x3858 toward the collision/ground
// normal, then builds the lean: tilt about the horizontal axis (plus an
// optional roll about the bone's forward axis), compensates the 0.35 pivot,
// and writes rotation * base to the matrix at this+0xEB8.
//
// Matrix inlines follow the engine math library (Identity, SetupAxisRotate, InvertSRT,
// operator*(vector3)); the matrix product is the paired-single affine product.
// Owns .rodata 0x8027C42C..0x8027C454.

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
}

static inline vector3 AverageGroundNormal(const CPlayerObject* player) { return player->m_averageGroundNormal; }

static inline const matrix4& GetBone(CPlayerObject* player) {
    if (player->m_oldParts) {
        CActor* parent = player->m_parent;
        player->RecomputeMatrices(parent ? parent->Refresh() : 0);
        player->m_oldParts = 0;
    }
    return player->m_objectToWorld;
}

inline matrix4 operator*(const matrix4& a, const matrix4& b) { return MultiplyAffine(a, b); }

const matrix4* CPlayerObject::ActualLeaningRootBoneCallBack(const matrix4* orient, const matrix4* base, int) {
    vector3 normal(0.0f, 1.0f, 0.0f);
    float blend = 0.26f;

    if (!HasAnyModeFlags(0x400000)) {
        if (unknown14404) {
            CCollision col;
            blend = 0.13f;
            const float radius = 0.07f;
            vector3 down(0.0f, -1.5f, 0.0f);
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    m_level, col, this, 3, m_position, down, radius))
                normal = col.FaceNormal();
        } else {
            normal = AverageGroundNormal(this);
        }
    }

    vector3 smoothed = unknown14424;
    smoothed.x += x_MinAngleDiff__Fff(normal.x, smoothed.x) * blend;
    smoothed.y += x_MinAngleDiff__Fff(normal.y, smoothed.y) * blend;
    smoothed.z += x_MinAngleDiff__Fff(normal.z, smoothed.z) * blend;
    Normalize(smoothed);
    unknown14424 = smoothed;

    matrix4 inverse = *orient;
    inverse.ClearTranslation();
    unknown14436 = 0.0f;

    vector3 axis(-smoothed.z, 0.0f, smoothed.x);
    if (!Normalize(axis)) {
        m_boneMatrix = *base;
        return &m_boneMatrix;
    }

    vector3 tangent = axis.Cross(smoothed);
    Normalize(tangent);

    m_boneMatrix = inverse;
    m_boneMatrix.InvertSRT();

    float horiz = x_sqrt__Ff(tangent.x * tangent.x + tangent.z * tangent.z);
    float tilt = -x_atan2__Fff(tangent.y, horiz);
    unknown14436 = tilt;

    matrix4 rotation;
    rotation.Identity();
    vector3 v = axis;
    rotation.SetupAxisRotate(tilt, v);
    if (unknown14456 != 0.0f) {
        matrix4 roll;
        roll.Identity();
        v.x = GetBone(this).M[2][0];
        v.y = GetBone(this).M[2][1];
        v.z = GetBone(this).M[2][2];
        Normalize(v);
        roll.SetupAxisRotate(unknown14456, v);
        rotation = rotation * roll;
    }

    vector3 pivot(0.0f, 0.35f, 0.0f);
    pivot = rotation * pivot;
    pivot.y -= 0.35f;
    pivot = m_boneMatrix.TransformNoTranslate(pivot);

    rotation.Identity();
    v = axis;
    v = m_boneMatrix * v;
    Normalize(v);
    rotation.SetupAxisRotate(unknown14436, v);
    if (unknown14456 != 0.0f) {
        matrix4 roll;
        roll.Identity();
        v.x = GetBone(this).M[2][0];
        v.y = GetBone(this).M[2][1];
        v.z = GetBone(this).M[2][2];
        v = m_boneMatrix * v;
        Normalize(v);
        roll.SetupAxisRotate(unknown14456, v);
        rotation = rotation * roll;
    }

    rotation.SetTranslation(pivot);
    m_boneMatrix = *base;
    m_boneMatrix = rotation * m_boneMatrix;
    return &m_boneMatrix;
}
