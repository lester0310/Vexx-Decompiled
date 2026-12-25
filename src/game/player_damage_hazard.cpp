// ActualArmTrackEnemyCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3i26ePlayerCurrentlyMovingHand (2768 B, -mps-float)
// PS2 name suggestion (high): CPlayerObject::ActualArmTrackEnemyCallBack(
//   const matrix4*, const matrix4*, const vector3&, int, ePlayerCurrentlyMovingHand)
//
// Arm bone callback that aims the arm at the target position at this+0x3834.
// For hand 1 it just copies the parent matrix into this+0xEB8. Otherwise it
// builds the arm matrix (bone this+0x148 times the local matrix, lifted by
// this+0xC0 along the bone's Y), composes it with the parent plus offset, and
// takes pitch and yaw to the target. It inverts the composed rotation, adds a
// fixed (PI, yaw - PI/2, pitch) rotation, and stores
// parent * inverse * rotation at this+0xEB8.
//
// Matching levers:
// - The out-of-line matrix product fn_802213BC is called through inline
//   wrappers (PreTransform, Rotate). That way &arm stays in one register.
// - pos is a named local, and the x_sqrt distance is a local before
//   x_atan2. Both shape the stack slots and the reloads.
// - The aim fields are assigned Roll, Pitch, Yaw, so PI comes before PI/2
//   in the .rodata pool.
// - The hand test goes through bool isLeft, and the InvertSRT result is kept
//   in bool inverted. Each adds 2 RTL insns that later vanish (797 -> 801), which
//   grows GCSE's expression table from 399 to 401 buckets. The
//   hoisted this+0xEE8/0xEF0 pointers and the sincos slot at 0x1B8 are
//   numbered in bucket order, which decides r16..r18.
// Owns .rodata 0x8027C254..0x8027C268 (0, 1e-4, 1, PI, PI/2).

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
matrix4 fn_802213BC(const matrix4&, const matrix4&);
}

static inline void SetRotation(matrix4& m, const radian3& R) {
        float sx, cx;
        float sy, cy;
        float sz, cz;
        float sxsz;
        float sxcz;

        x_sincos__FfRfRf(R.x, sx, cx);
        x_sincos__FfRfRf(R.y, sy, cy);
        x_sincos__FfRfRf(R.z, sz, cz);
        sxsz = sx * sz;
        sxcz = sx * cz;

        m.M[0][0] = cy * cz + sy * sxsz;
        m.M[0][1] = cx * sz;
        m.M[0][2] = cy * sxsz - sy * cz;

        m.M[1][0] = sy * sxcz - sz * cy;
        m.M[1][1] = cx * cz;
        m.M[1][2] = sy * sz + sxcz * cy;

        m.M[2][0] = cx * sy;
        m.M[2][1] = -sx;
        m.M[2][2] = cx * cy;

        m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
        m.M[0][3] = m.M[1][3] = m.M[2][3] = 0.0f;
        m.M[3][3] = 1.0f;
    }

static inline void PreTransform(matrix4& m, const matrix4& by) { m = fn_802213BC(by, m); }

static inline void Rotate(matrix4& m, const radian3& angles) {
    matrix4 rotation;
    SetRotation(rotation, angles);
    m = fn_802213BC(rotation, m);
}

const matrix4* CPlayerObject::ActualArmTrackEnemyCallBack(const matrix4* local, const matrix4* parent, const vector3& offset, int, ePlayerCurrentlyMovingHand hand) {
    bool isLeft = (hand == 1);
    if (isLeft) {
        m_boneMatrix = *parent;
        return &m_boneMatrix;
    }

    matrix4 arm = MultiplyAffine(m_objectToWorld, *local);
    arm.AddTranslate(m_objectToWorld.TransformNoTranslate(vector3(0.0f, m_height, 0.0f)));

    matrix4 world = *parent;
    world.AddTranslate(offset);
    PreTransform(world, arm);

    vector3 pos = world.GetTranslation();
    vector3 delta = m_autoTarget - pos;
    radian3 aim;
    float dist = x_sqrt__Ff(delta.x * delta.x + delta.z * delta.z);
    aim.x = -x_atan2__Fff(delta.y, dist);
    aim.y = x_atan2__Fff(delta.x, delta.z);

    world.ClearTranslation();
    bool inverted = world.InvertSRT();

    aim.z = aim.x;
    aim.x = 3.1415927f;
    aim.y -= 1.5707964f;
    matrix4 rot;
    rot.Identity();
    Rotate(rot, aim);

    m_boneMatrix = *parent;
    m_boneMatrix = MultiplyAffine(m_boneMatrix, world);
    m_boneMatrix = MultiplyAffine(m_boneMatrix, rot);
    return &m_boneMatrix;
}
