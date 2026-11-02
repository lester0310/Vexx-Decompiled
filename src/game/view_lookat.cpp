#include "game/view.hpp"

radian vector3::Pitch(void) const
{
    f32 L = (f32)x_sqrt((X * X) + (Z * Z));
    return -x_atan2(Y, L);
}

radian vector3::Yaw(void) const
{
    return x_atan2(X, Z);
}

void vector3::PitchYaw(radian& aPitch, radian& aYaw) const
{
    aPitch = Pitch();
    aYaw   = Yaw();
}

void view::HorizLookAt(system System, const vector3& To)
{
    vector3 V;
    vector3 WorldTo;
    radian  RX, RY;

    ConvertPoint(V_WORLD, WorldTo, System, To);
    V = WorldTo - m_WorldPos;
    V.PitchYaw(RX, RY);

    m_WorldOrient.Identity();
    m_WorldOrient.RotateX(RX);
    m_WorldOrient.RotateY(RY);

    m_CleanCount = VIEW_CLEAN_COUNT;
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

void view::OrbitPoint(const vector3& Point, f32 Dist, radian Pitch, radian Yaw)
{
    vector3 Pos(0.0f, 0.0f, Dist);

    SetPosition(V_WORLD, Pos);
    Rotate     (V_WORLD, V_AXIS_X, Pitch);
    Rotate     (V_WORLD, V_AXIS_Y, Yaw);
    Translate  (V_WORLD, Point);
    HorizLookAt(V_WORLD, Point);
}

void view::GetPitchYaw(radian& Pitch, radian& Yaw)
{
    matrix4 V2W;
    GetV2WMatrix(V2W);

    vector3 V;
    V.Set(V2W.M[2][0], V2W.M[2][1], V2W.M[2][2]);
    V.PitchYaw(Pitch, Yaw);
}

void view::GetYaw(radian& Yaw)
{
    matrix4 V2W;
    GetV2WMatrix(V2W);

    vector3 V;
    V.Set(V2W.M[2][0], V2W.M[2][1], V2W.M[2][2]);
    Yaw = V.Yaw();
}

extern "C" void fn_8001166C(view* self, s32 flag)
{
    // Destructor cleanup helper
}
