#include "game/follow_camera.hpp"

// The two-stage scaling and fallback are present in both original routines.
static bool normalize_relative(vector3& v)
{
    float length2 = v.X * v.X + v.Y * v.Y + v.Z * v.Z;
    if (!(length2 < 1.0e-7f)) {
        float inverse = x_1oversqrt(length2);
        v.X *= inverse; v.Y *= inverse; v.Z *= inverse;
        return true;
    }
    float x = v.X * 1000000.0f, y = v.Y * 1000000.0f, z = v.Z * 1000000.0f;
    length2 = x * x + y * y + z * z;
    if (!(length2 < 1.0e-7f)) {
        float inverse = x_1oversqrt(length2);
        v.X = x * inverse; v.Y = y * inverse; v.Z = z * inverse;
        return true;
    }
    return false;
}

void CFreeFollowCameraBehavior::MaintainVectorRelativeToFocusActor(
    const vector3& v, float a, float b, float c)
{
    maintainingRelativeVector = 1;
    relativeVector = v;
    relativeDistance = x_sqrt(v.X * v.X + v.Y * v.Y + v.Z * v.Z);
    parameter450 = a; parameter454 = b; parameter45c = c;
    elapsed460 = 0.0f;
    if (!normalize_relative(relativeVector)) relativeVector = vector3(0.0f, 0.0f, 1.0f);
    elapsed458 = 0.0f;
}

void CFreeFollowCameraBehavior::MaintainLookatVectorRelativeToFocusActor(const vector3& v)
{
    maintainingLookatVector = 1;
    lookatVector = v;
    if (!normalize_relative(lookatVector)) lookatVector = vector3(0.0f, 0.0f, -1.0f);
}

void CFreeFollowCameraBehavior::HaltMaintainingRelativeVector()
{
    maintainingRelativeVector = 0;
    relativeVector = vector3(0.0f, 0.0f, 0.0f);
}

void CFreeFollowCameraBehavior::HaltMaintainingLookatRelativeVector()
{
    maintainingLookatVector = 0;
    lookatVector = vector3(0.0f, 0.0f, 0.0f);
    lookatCurrent = lookatPrevious;
}
