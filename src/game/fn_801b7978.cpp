struct Vec3 {
    float x, y, z;
};

extern "C" {
extern char m_pCitadelRegion__Q26Bosses9CBaseYabu;
extern void* lbl_802A7C68;
extern float lbl_802823E8; // 4.5f
extern const float lbl_802823EC; // 10.0f
extern const float lbl_802823F0; // -40.0f
extern const float lbl_802823F4; // 0.1f
extern const float lbl_802823F8; // 0.65f
extern float lbl_802823FC; // 0.0f
extern const float lbl_80282400; // 6.28319f
extern const float lbl_80282404; // 16.0f
extern const float lbl_80282408; // 1e-25f
extern const float lbl_8028240C; // 0.6f

void Begin__6CActorFv(void* self);
float x_frand__Fff(float lo, float hi);
void x_sincos__FfRfRf(float angle, float* s, float* c);
char* Player__6CLevelCFi(void* level, int idx);
char* __cl__Ct8safe_ptr1Z6CActor(const void* sp);
int ContainsPoint__7CRegionCFRC7vector3(void* region, const Vec3* pt);
float x_1oversqrt__Ff(float x);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void AddPhysics__6CActorFv(void* actor);
char* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* sp);
void SetHideTime__6CActorFf(void* self, float delay);

void fn_801B7978(char* self) {
    struct {
        Vec3 pos; // 8(r1)
        int pad0;
        float s;  // 24(r1)
        float c;  // 28(r1)
    } loc;

    const float* pHeight = &lbl_802823EC;
    Begin__6CActorFv(self);

    x_sincos__FfRfRf(x_frand__Fff(lbl_802823FC, lbl_80282400), &loc.s, &loc.c);
    loc.s *= x_frand__Fff(lbl_802823FC, lbl_802823E8);
    loc.c *= x_frand__Fff(lbl_802823FC, lbl_802823E8);

    char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    int height = *(const int*)pHeight;
    loc.pos = *(const Vec3*)(player + 0x48);
    *(int*)&loc.pos.y = height;
    loc.pos.x += loc.c;
    loc.pos.z += loc.s;

    char* region = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
    if (ContainsPoint__7CRegionCFRC7vector3(region, &loc.pos) == 0) {
        const Vec3* regPos = (const Vec3*)(region + 0x48);
        Vec3* d = &loc.pos;
        const float* pZero = &lbl_802823FC;
        const float* epsilon = &lbl_80282408;
        loc.pos.x -= *(float*)(region + 72);
        d->y -= regPos->y;
        d->z -= regPos->z;
        d->y = *pZero;

        float sq = loc.pos.x * loc.pos.x + d->z * d->z;
        bool ok = (sq >= *epsilon);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            loc.pos.x *= inv;
            d->z *= inv;
        }

        float rad = lbl_80282404;
        loc.pos.x *= rad;
        float y = d->y * rad;
        float z = d->z * rad;
        d->y = y;
        d->z = z;

        loc.pos.x += *(float*)(region + 72);
        d->y += regPos->y;
        d->z += regPos->z;
        *(int*)&loc.pos.y = height;
    }

    SetPosition__6CActorFRC7vector3(self, &loc.pos);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    Vec3* vel = (Vec3*)(*(char**)(self + 0x114) + 0x1C);
    float zero = lbl_802823FC;
    vel->x = zero;
    vel->y = lbl_802823F0;
    vel->z = zero;

    typedef void (*VFn4)(void*, int, void*, void*);
    const float* childHeight = &lbl_8028240C;
    char* vt = *(char**)(self + 0x260);
    short adj = *(short*)(vt + 0x68);
    VFn4 fn = *(VFn4*)(vt + 0x6C);
    fn(self + adj, 6, self, lbl_802A7C68);

    loc.pos.y = *childHeight;
    char* p520 = *(char**)(self + 0x208);
    char* child = (p520 != 0) ? __opP6CActor__Ct8safe_ptr1Z6CActor(p520 + 0x24) : 0;
    SetPosition__6CActorFRC7vector3(child, &loc.pos);

    SetHideTime__6CActorFf(self, x_frand__Fff(lbl_802823F4, lbl_802823F8));
}
}
