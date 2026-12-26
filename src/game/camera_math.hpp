#ifndef GAME_CAMERA_MATH_HPP
#define GAME_CAMERA_MATH_HPP
// Small inline functions that the camera files share. INFERRED: their names. In the original, most of them were methods.
#include "game/camera.hpp"

extern "C" {
float x_atan2__Fff(float, float);
float x_1oversqrt__Ff(float);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const void* properties);
}

// Functions that the vector class of the camera files has. INFERRED: the names.
inline float Heading(const vector3& v) { return x_atan2__Fff(v.x, v.z); }
inline void SetAll(vector3& v, float value) { v.x = v.y = v.z = value; }
inline void RotateY(vector3& v, float sine, float cosine) {
    float oldX = v.x, oldZ = v.z;
    v.x = cosine * oldX + sine * oldZ;
    v.z = cosine * oldZ - sine * oldX;
}

inline vector3& Divide(vector3& v, float divisor) { return v *= 1.0f / divisor; }
inline float Pitch(const vector3& v) {
    float horizontal = x_sqrt__Ff(v.x * v.x + v.z * v.z);
    return x_atan2__Fff(v.y, horizontal);
}
// Scales a very short vector up before the second try. Returns 0 when there is no direction.
inline int Normalize(vector3& v) {
    float square = v.LengthSquared();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    square = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(bigX * scale, bigY * scale, bigZ * scale);
        return 1;
    }
    return 0;
}
// Scales to a given length; a zero vector stays zero.
inline vector3& SetLength(vector3& v, float length) {
    float current = v.Length();
    float scale = current > 0.0f ? length / current : 0.0f;
    return v *= scale;
}

inline CBlendedCamera::ePositionPriority Priority(int number) { return static_cast<CBlendedCamera::ePositionPriority>(number); }
inline const vector3& Position(const CActor* actor) { return actor->m_position; }
inline vector3 CopyOfPosition(const CActor* actor) { return actor->m_position; }

// Is the actor of this class, or of one that derives from it?
template <const CActor::dynamic_cast_info_type* Type>
inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* wanted = Type;
    if (wanted == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent)))
        result = true;
    return result;
}

template <class T, const CActor::dynamic_cast_info_type* Type>
inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? static_cast<T*>(actor) : 0;
}

#endif
