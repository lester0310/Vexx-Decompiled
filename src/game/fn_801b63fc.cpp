struct Vec3 {
    float x, y, z;
};

extern "C" {
extern char m_pCitadelRegion__Q26Bosses9CBaseYabu;
extern const float lbl_80282100; // 0.0f
extern const float lbl_80282104; // 1.0f
extern const float lbl_80282108; // -1.0f
extern const float lbl_8028210C; // 1.65806f
extern float lbl_80282110; // -5.0f

char* Player__6CLevelCFi(void* level, int idx);
int AttemptToAttackActor__17CBaseShadowWraithFP6CActor(void* self, void* player);
char* __cl__Ct8safe_ptr1Z6CActor(const void* sp);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_sqrt__Ff(float x);
float x_acos__Ff(float x);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void* actor, const Vec3* pos);

void AdvanceApproachMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf(char* self) {
    typedef void (*VFn)(void*, int);

    char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* p512 = *(float**)(player + 0x200);
    int dead = 0;
    if (p512 == 0 || p512[1] <= lbl_80282100) {
        dead = 1;
    }
    if (dead != 0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 2);
        return;
    }

    if (AttemptToAttackActor__17CBaseShadowWraithFP6CActor(self, Player__6CLevelCFi(*(void**)(self + 0x58), 0)) == 0)
        return;

    struct {
        Vec3 diff; // 8(r1)
        int pad0;
        Vec3 fwd;  // 24(r1)
        int pad1[5];
    } loc;

    Vec3* diff = &loc.diff;
    const float* values = (const float*)(self + 0x48);
    char* tgt = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);

    *diff = *(const Vec3*)(tgt + 0x48);
    loc.diff.x -= *(float*)(self + 0x48);
    diff->y -= values[1];
    diff->z -= values[2];
    const Vec3* pos = (const Vec3*)values;

    ForwardInWorld__6CActorCFv(&loc.fwd, self);

    float zero = lbl_80282100;
    loc.diff.y = zero;
    loc.fwd.y = zero;

    float len1 = x_sqrt__Ff(loc.diff.x * loc.diff.x + diff->y * diff->y + diff->z * diff->z);
    float len2 = x_sqrt__Ff(loc.fwd.x * loc.fwd.x + loc.fwd.y * loc.fwd.y + loc.fwd.z * loc.fwd.z);
    float denom = len1 * len2;

    float angle;
    if (denom == zero) {
        angle = zero;
    } else {
        float cosA = (loc.diff.x * loc.fwd.x + diff->y * loc.fwd.y + diff->z * loc.fwd.z) / denom;
        if (cosA > lbl_80282104) {
            cosA = lbl_80282104;
        } else if (cosA < lbl_80282108) {
            cosA = lbl_80282108;
        }
        angle = x_acos__Ff(cosA);
    }

    if (angle > lbl_8028210C) {
        values = &lbl_80282110;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(__cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu), pos) > *values) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 7);
        }
    }
}
}
