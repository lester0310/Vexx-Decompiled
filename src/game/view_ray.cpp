#include "game/view.hpp"

void view::GetScreenRay(system System, f32 SX, f32 SY, vector3& Dir)
{
    vector3 Eye(0.0f, 0.0f, 0.0f);
    f32 XC0, XC1;
    f32 YC0, YC1;

    GetProjection(XC0, XC1, YC0, YC1);

    Dir.Z = 1000.0f;
    Dir.X = (SX - XC0) * (Dir.Z / XC1);
    Dir.Y = (SY - YC0) * (Dir.Z / YC1);

    ConvertPoint(System, Dir, V_CAMERA, Dir);
    ConvertPoint(System, Eye, V_CAMERA, Eye);

    Dir -= Eye;
    Dir.Normalize();
}
