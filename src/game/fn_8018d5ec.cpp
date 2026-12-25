// Vexx (GJXP51): FootTrackingBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, 0x8018D5EC..0x8018EEA0 (6324 retail bytes).
// Paired-single (-mps-float) reconstruction following the engine matrix4/vector3 inlines.

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
}

// As matrix4::InvertSRT, but it copies the translation first.
static inline bool InvertSRT(matrix4& m) {
    matrix4 Src(m);
    float Determinant;
    float c1 = m.M[1][1] * m.M[2][2] - m.M[1][2] * m.M[2][1];
    float c0 = m.M[1][0] * m.M[2][2] - m.M[1][2] * m.M[2][0];
    float c2 = m.M[1][0] * m.M[2][1] - m.M[1][1] * m.M[2][0];

    Determinant = m.M[0][0] * c1 - m.M[0][1] * c0 + m.M[0][2] * c2;

    if (x_abs(Determinant) < 0.0001f)
        return false;

    Determinant = 1.0f / Determinant;

    m.M[0][0] =  Determinant * c1;
    m.M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
    m.M[0][2] =  Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
    m.M[0][3] = 0.0f;

    m.M[1][0] = -Determinant * c0;
    m.M[1][1] =  Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
    m.M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
    m.M[1][3] = 0.0f;

    m.M[2][0] =  Determinant * c2;
    m.M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
    m.M[2][2] =  Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
    m.M[2][3] = 0.0f;

    float tx = Src.M[3][0], ty = Src.M[3][1], tz = Src.M[3][2];
    m.M[3][0] = -(tx * m.M[0][0] + ty * m.M[1][0] + tz * m.M[2][0]);
    m.M[3][1] = -(tx * m.M[0][1] + ty * m.M[1][1] + tz * m.M[2][1]);
    m.M[3][2] = -(tx * m.M[0][2] + ty * m.M[1][2] + tz * m.M[2][2]);
    m.M[3][3] = 1.0f;

    return true;
}

inline matrix4 operator*(const matrix4& a, const matrix4& b) { return MultiplyAffine(a, b); }

const matrix4* CPlayerObject::FootTrackingBoneCallBack(const matrix4* input, const matrix4*, const vector3&, int mode, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 product = player->m_objectToWorld * (*input);
    product.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
    matrix4 productCopy = product;
    vector3 position = productCopy.GetTranslation();
    product.ClearTranslation();

    matrix4 basis;
    basis.Identity();
    matrix4 invBasis;
    invBasis.Identity();
    vector3 rad;
    vector3 axis;
    if (mode == 51) {
        axis.Set(62.0f, -40.0f, 56.0f);
        rad.Set(axis.x * 0.017453292f, axis.y * 0.017453292f, axis.z * 0.017453292f);
    } else {
        axis.Set(-118.0f, 8.0f, 36.0f);
        rad.Set(axis.x * 0.017453292f, axis.y * 0.017453292f, axis.z * 0.017453292f);
    }
    basis.SetupEulerRotate(rad);
    axis.Set(0.0f, 1.0f, 0.0f);
    matrix4 temp;
    temp = basis;
    temp.Invert();

    axis = temp * axis;
    invBasis.SetupAxisRotate(player->m_rotation.Angles().y, axis);
    invBasis = basis * invBasis;

    const float kRadius = 0.05f;
    CCollision collision;
    vector3 upOff(0.0f, 0.3f, 0.0f);
    vector3 down(0.0f, -1.0f, 0.0f);
    vector3 origin(position.x + upOff.x, position.y + upOff.y, position.z + upOff.z);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            player->m_level, collision, player, 3, origin, down, kRadius)) {
        vector3 normal = collision.FaceNormal();
        vector3 tangent(-normal.z, 0.0f, normal.x);
        float length = x_sqrt__Ff(tangent.x * tangent.x + tangent.y * tangent.y + tangent.z * tangent.z);
        if (length > 0.0001f) {
            Normalize(tangent);
            tangent = tangent.Cross(normal);
            Normalize(tangent);
            axis.Set(-normal.z, 0.0f, normal.x);
            temp = invBasis;
            InvertSRT(temp);
            axis = temp * axis;
            float xz = x_sqrt__Ff(tangent.x * tangent.x + tangent.z * tangent.z);
            float tilt = -x_atan2__Fff(tangent.y, xz);
            basis.SetupAxisRotate(tilt, axis);
            invBasis = invBasis * basis;
        }
    }

    player->m_boneMatrix = product;
    InvertSRT(player->m_boneMatrix);
    player->m_boneMatrix = player->m_boneMatrix * invBasis;
    return &player->m_boneMatrix;
}
