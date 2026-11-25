struct Vec3 {
    float x, y, z;
};

class CWallClimber {
public:
    Vec3 Position();
};

extern "C" {
extern const float lbl_8027A498; // 0.0f
float x_sqrt__Ff(float x);

void fn_80175520(char* self) {
    struct {
        Vec3 tmp; // 8(r1)
        int pad[3];
    } loc;

    CWallClimber** climbers = (CWallClimber**)(self + 0x9B4);
    loc.tmp = climbers[0]->Position();
    *(Vec3*)(self + 0x9C0) = loc.tmp;

    loc.tmp = climbers[1]->Position();
    *(Vec3*)(self + 0x9CC) = loc.tmp;

    int idx = *(int*)(self + 0xA64);
    if (idx != 2) {
        loc.tmp = climbers[idx]->Position();
        *(Vec3*)(self + 0x9D8) = loc.tmp;

        int other;
        switch (*(int*)(self + 0xA64)) {
        case 0:
            other = 1;
            break;
        case 1:
            other = 0;
            break;
        default:
            other = 2;
            break;
        }
        loc.tmp = climbers[other]->Position();
        *(Vec3*)(self + 0x9E4) = loc.tmp;
    } else {
        float zero = lbl_8027A498;
        Vec3* v0 = (Vec3*)(self + 0x9D8);
        Vec3* v1 = (Vec3*)(self + 0x9E4);
        v0->y = zero;
        v0->z = zero;
        v0->x = zero;
        v1->y = zero;
        v1->z = zero;
        v1->x = zero;
    }

    float y0 = *(float*)(self + 0x9C4);
    float y1 = *(float*)(self + 0x9D0);
    *(int*)(self + 0x9F4) = 2;
    *(int*)(self + 0x9F0) = 2;
    *(int*)(self + 0x9F8) = 0;
    if (y0 > y1) {
        *(int*)(self + 0x9F4) = 0;
        *(int*)(self + 0x9F0) = 1;
    } else if (y0 < y1) {
        *(int*)(self + 0x9F0) = 0;
        *(int*)(self + 0x9F4) = 1;
    } else {
        *(int*)(self + 0x9F8) = 1;
    }

    *(float*)(self + 0xA00) = *(float*)(self + 0x9DC) - *(float*)(self + 0x9E8);

    Vec3* p0 = (Vec3*)(self + 0x9C0);
    Vec3* p1 = (Vec3*)(self + 0x9CC);
    loc.tmp = *p0;
    loc.tmp.x -= p1->x;
    loc.tmp.y -= p1->y;
    loc.tmp.z -= p1->z;
    *(float*)(self + 0x9FC) = x_sqrt__Ff(loc.tmp.x * loc.tmp.x + loc.tmp.y * loc.tmp.y + loc.tmp.z * loc.tmp.z);

    loc.tmp.y = lbl_8027A498;
    *(float*)(self + 0xA04) = x_sqrt__Ff(loc.tmp.x * loc.tmp.x + loc.tmp.y * loc.tmp.y + loc.tmp.z * loc.tmp.z);
}
}