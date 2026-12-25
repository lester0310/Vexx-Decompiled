struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027C37C;
extern const float lbl_8027C380;
extern const float lbl_8027C384;
extern const float lbl_8027C388;

float x_sqrt__Ff(float x);
void SlopeSlideAdvanceNormal__13CPlayerObjectFf(void* self, float dt);

static inline float GetSpeed(const char* self) {
    const char* phys = *(const char* const*)(self + 0x114);
    const Vec3* v = (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
    return x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
}

void SlopeSlideAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    float zero = lbl_8027C37C;
    *(float*)(self + 0x284) = zero;

    if (*(int*)(self + 0x854) == 0) {
        if (*(float*)(self + 0x3854) == zero) {
            float limit = (GetSpeed(self) * lbl_8027C380) / lbl_8027C384;
            *(float*)(self + 0x3850) = limit;
            if (limit < *(float*)(self + 0x490)) {
                *(float*)(self + 0x3850) = *(float*)(self + 0x490);
            }
        }
        *(float*)(self + 0x3854) += dt;
    } else {
        *(float*)(self + 0x3854) = zero;
    }

    if (*(float*)(self + 0x3854) >= *(float*)(self + 0x3850)) {
        typedef void (*VFn)(void*, int);
        if (*(int*)(self + 0xBC0) == 0) {
            if (*(float*)(self + 0x387C) > *(float*)(self + 0x48C)) {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 32);
            }
        } else {
            if (GetSpeed(self) > lbl_8027C388) {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 89);
            } else {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
            }
        }
    } else {
        SlopeSlideAdvanceNormal__13CPlayerObjectFf(self, dt);
    }
}
}
