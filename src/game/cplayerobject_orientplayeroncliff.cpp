#include "game/view.hpp"

extern "C" {
extern const float lbl_8027A45C; // 2.0f
extern const float lbl_8027A460; // 1.0f

void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);

class CWallClimber {
public:
    vector3 FaceNormal();
};

void OrientPlayerOnCliff__13CPlayerObject(void* self)
{
    char* p = (char*)self;
    CWallClimber** climbers = (CWallClimber**)(p + 0x9B4);

    vector3 n0 = climbers[0]->FaceNormal();
    vector3* pn0 = &n0;
    vector3 n1 = climbers[1]->FaceNormal();

    float factor = lbl_8027A460 / lbl_8027A45C;
    *(unsigned char*)(p + 0x32) |= 2;

    n0 += n1;
    n0 *= factor;

    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
    {
        *reinterpret_cast<int*>(p + 0xF4) = 0;
        float angles[3];
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
        int* dst = reinterpret_cast<int*>(p + 0x108);
        dst[0] = *reinterpret_cast<int*>(&angles[0]);
        dst[1] = *reinterpret_cast<int*>(&angles[1]);
        dst[2] = *reinterpret_cast<int*>(&angles[2]);
    }

    float* rot = (float*)(p + 0x108);
    rot[1] = x_atan2(n0.X, pn0->Z);
}
}
