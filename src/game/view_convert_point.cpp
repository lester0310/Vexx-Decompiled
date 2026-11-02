#include "game/view.hpp"

#ifdef TARGET_GC
extern "C" void GetW2VMatrix__4viewFR7matrix4(view*, matrix4&);
extern "C" void GetV2WMatrix__4viewFR7matrix4(view*, matrix4&);
#define GET_W2V(v, m) GetW2VMatrix__4viewFR7matrix4(v, m)
#define GET_V2W(v, m) GetV2WMatrix__4viewFR7matrix4(v, m)
#define VEXX_REGISTER register
#else
#define GET_W2V(v, m) (v)->GetW2VMatrix(m)
#define GET_V2W(v, m) (v)->GetV2WMatrix(m)
#define VEXX_REGISTER
#endif

void view::ConvertPoint(system DSTSystem, vector3& Dst,
                        system SRCSystem, const vector3& Src)
{
    vector3 World;
    matrix4 M;

    if (SRCSystem == DSTSystem)
    {
        Dst = Src;
        return;
    }

    if ((SRCSystem == V_WORLD) && (DSTSystem == V_CAMERA))
    {
        VEXX_REGISTER f32 WX, WY, WZ;

        GET_W2V(this, M);

        WX = Src.X;
        WY = Src.Y;
        WZ = Src.Z;

        Dst.X = (M.M[0][0] * WX) + (M.M[1][0] * WY) + (M.M[2][0] * WZ) + M.M[3][0];
        Dst.Y = (M.M[0][1] * WX) + (M.M[1][1] * WY) + (M.M[2][1] * WZ) + M.M[3][1];
        Dst.Z = (M.M[0][2] * WX) + (M.M[1][2] * WY) + (M.M[2][2] * WZ) + M.M[3][2];

        return;
    }

    if ((SRCSystem == V_CAMERA) && (DSTSystem == V_WORLD))
    {
        VEXX_REGISTER f32 WX, WY, WZ;

        GET_V2W(this, M);

        WX = Src.X;
        WY = Src.Y;
        WZ = Src.Z;

        Dst.X = (M.M[0][0] * WX) + (M.M[1][0] * WY) + (M.M[2][0] * WZ) + M.M[3][0];
        Dst.Y = (M.M[0][1] * WX) + (M.M[1][1] * WY) + (M.M[2][1] * WZ) + M.M[3][1];
        Dst.Z = (M.M[0][2] * WX) + (M.M[1][2] * WY) + (M.M[2][2] * WZ) + M.M[3][2];

        return;
    }

    switch (SRCSystem)
    {
        case V_WORLD:
            World = Src;
            break;

        case V_CAMERA:
            GET_V2W(this, M);
            M.Transform(&World, &Src, 1);
            break;
    }

    switch (DSTSystem)
    {
        case V_WORLD:
            Dst = World;
            break;

        case V_CAMERA:
            GET_W2V(this, M);
            M.Transform(&Dst, &World, 1);
            break;
    }
}
