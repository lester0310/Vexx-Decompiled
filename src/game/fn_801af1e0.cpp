
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern int lbl_8031EAC8;
extern float lbl_8031EAC4;
extern int lbl_8031EAD0;
extern float lbl_8031EACC;
extern const float lbl_80281558; // 3.0f
extern const float lbl_8028155C; // 0.392699f
extern const float lbl_80281560; // 0.0f
extern const float lbl_80281564; // 1e-25f

void* Player__6CLevelCFi(void* level, int index);
float x_cos__Ff(float angle);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_1oversqrt__Ff(float x);

void AdvanceAttackMode__Q26Bosses10CMummyBallFf(char* self) {
    if (lbl_8031EAC8 == 0) {
        float r = lbl_80281558;
        lbl_8031EAC8 = 1;
        lbl_8031EAC4 = r * r;
    }

    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float dx = *(float*)(self + 0x48) - *(float*)(player + 0x48);
    float dz = *(float*)(self + 0x50) - *(float*)(player + 0x50);
    if (!(dx * dx + dz * dz < lbl_8031EAC4))
        return;

    if (lbl_8031EAD0 == 0) {
        lbl_8031EACC = x_cos__Ff(lbl_8028155C);
        lbl_8031EAD0 = 1;
    }

    struct {
        Vec3 fwd;
        int pad0;
        Vec3 diff;
        int pad1[4];
    } loc;

    ForwardInWorld__6CActorCFv(&loc.fwd, self);
    Vec3* pFwd = &loc.fwd;

    char* p2 = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    const Vec3* myPos = (const Vec3*)(self + 0x48);
    loc.diff = *(const Vec3*)(p2 + 0x48);

    // Separate the constant addresses from their loads for retail scheduling.
    const float* epsPtr = &lbl_80281564;
    const float* zeroPtr = &lbl_80281560;
    float eps = *epsPtr;
    float zero = *zeroPtr;

    float sq1 = pFwd->x * pFwd->x + pFwd->z * pFwd->z;
    loc.diff.x -= myPos->x;
    loc.diff.y -= myPos->y;
    loc.diff.z -= myPos->z;

    bool ok1 = (sq1 >= eps);
    pFwd->y = zero;
    if (ok1) {
        float inv = x_1oversqrt__Ff(sq1);
        pFwd->x *= inv;
        pFwd->z *= inv;
    }

    loc.diff.y = zero;
    float sq2 = loc.diff.x * loc.diff.x + loc.diff.z * loc.diff.z;
    bool ok2 = (sq2 >= eps);
    if (ok2) {
        float inv = x_1oversqrt__Ff(sq2);
        loc.diff.x *= inv;
        loc.diff.z *= inv;
    }

    float dot = pFwd->x * loc.diff.x + pFwd->y * loc.diff.y + pFwd->z * loc.diff.z;
    if (dot > lbl_8031EACC) {
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 20);
    }
}
}
