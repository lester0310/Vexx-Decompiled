extern "C" {
extern const float lbl_8027A498; // 0.0f
float x_sqrt__Ff(float x);
}

struct Vec3 {
    float x, y, z;

    inline void Zero() {
        float zero = lbl_8027A498;
        x = y = z = zero;
    }

    inline Vec3& operator-=(const Vec3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    inline float Length() const {
        return x_sqrt__Ff(x * x + y * y + z * z);
    }
};

class CWallClimber {
public:
    Vec3 Position();
};

struct Self80175520 {
    char pad0[0x9B4];
    CWallClimber* climbers[3];
    Vec3 pos0;    // 0x9C0
    Vec3 pos1;    // 0x9CC
    Vec3 posA;    // 0x9D8
    Vec3 posB;    // 0x9E4
    int lowIdx;   // 0x9F0
    int highIdx;  // 0x9F4
    int equal;    // 0x9F8
    float dist;   // 0x9FC
    float dy;     // 0xA00
    float distXZ; // 0xA04
    char pad1[0xA64 - 0xA08];
    int idx;      // 0xA64
};

extern "C" void GetClimbState__13CPlayerObjectFv(Self80175520* self) {
    self->pos0 = self->climbers[0]->Position();
    self->pos1 = self->climbers[1]->Position();

    if (self->idx != 2) {
        self->posA = self->climbers[self->idx]->Position();

        int other;
        switch (self->idx) {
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
        self->posB = self->climbers[other]->Position();
    } else {
        self->posA.Zero();
        self->posB.Zero();
    }

    float y0 = self->pos0.y;
    float y1 = self->pos1.y;
    self->lowIdx = 2;
    self->highIdx = 2;
    self->equal = 0;
    if (y0 > y1) {
        self->highIdx = 0;
        self->lowIdx = 1;
    } else if (y0 < y1) {
        self->lowIdx = 0;
        self->highIdx = 1;
    } else {
        self->equal = 1;
    }

    self->dy = self->posA.y - self->posB.y;

    Vec3 diff = self->pos0;
    diff -= self->pos1;
    self->dist = diff.Length();

    diff.y = lbl_8027A498;
    self->distXZ = diff.Length();
}
