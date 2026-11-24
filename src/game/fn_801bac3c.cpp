
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80282A34; // 5.0f
extern const float lbl_80282A38; // 0.0f
extern const float lbl_80282A3C; // 1e-25f
extern const float lbl_80282A40; // 1.0472f

void* Player__6CLevelCFi(void* level, int index);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_1oversqrt__Ff(float x);
float x_acos__Ff(float x);

void fn_801BAC3C(char* self) {
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    struct {
        Vec3 v0;
        int pad0;
        Vec3 diff;
        int pad1[4];
    } loc;

    const Vec3* myPos = (const Vec3*)(self + 0x48);
    const Vec3* pPos = (const Vec3*)(player + 0x48);
    float dy = myPos->y - pPos->y;
    float dx = myPos->x - pPos->x;
    float dz = myPos->z - pPos->z;
    loc.v0.x = dx;
    loc.v0.y = dy;
    loc.v0.z = dz;

    float r = lbl_80282A34;
    typedef void (*VFn)(void*, int);
    if (dy * dy + dx * dx + dz * dz < r * r) {
        ForwardInWorld__6CActorCFv(&loc.v0, self);
        Vec3* pFwd = &loc.v0;

        char* p2 = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        const Vec3* ref = (const Vec3*)(self + 0x634);
        loc.diff = *(const Vec3*)(p2 + 0x48);

        float eps = lbl_80282A3C;
        float zero = lbl_80282A38;

        loc.diff.x -= ref->x;
        float sq1 = pFwd->z * pFwd->z + pFwd->x * pFwd->x;
        loc.diff.y -= ref->y;
        bool ok1 = (sq1 >= eps);
        pFwd->y = zero;
        loc.diff.z -= ref->z;
        if (ok1) {
            float inv = x_1oversqrt__Ff(sq1);
            pFwd->x *= inv;
            pFwd->z *= inv;
        }

        loc.diff.y = zero;
        float sq2 = loc.diff.z * loc.diff.z + loc.diff.x * loc.diff.x;
        bool ok2 = (sq2 >= eps);
        if (ok2) {
            float inv = x_1oversqrt__Ff(sq2);
            loc.diff.x *= inv;
            loc.diff.z *= inv;
        }

        float dot = pFwd->y * loc.diff.y + pFwd->x * loc.diff.x + pFwd->z * loc.diff.z;
        if (x_acos__Ff(dot) > lbl_80282A40) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 34);
            return;
        }
    }

    if (*(unsigned char*)(self + 0x6C) != 0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 4);
    }
}
}
