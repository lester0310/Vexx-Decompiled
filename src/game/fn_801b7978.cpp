struct Vec3 {
    float x, y, z;
};

extern "C" {
extern char lbl_8031EB48;
extern void* lbl_802A7C68;
extern const float lbl_802823E8; // 4.5f
extern const float lbl_802823EC; // 10.0f
extern const float lbl_802823F0; // -40.0f
extern const float lbl_802823F4; // 0.1f
extern const float lbl_802823F8; // 0.65f
extern const float lbl_802823FC; // 0.0f
extern const float lbl_80282400; // 6.28319f
extern const float lbl_80282404; // 16.0f
extern const float lbl_80282408; // 1e-25f
extern const float lbl_8028240C; // 0.6f

void fn_800BCCFC(void* self);
float x_frand__Fff(float lo, float hi);
void x_sincos__FfRfRf(float angle, float* s, float* c);
char* Player__6CLevelCFi(void* level, int idx);
char* __cl__Ct8safe_ptr1Z6CActor(const void* sp);
int ContainsPoint__7CRegionCFRC7vector3(void* region, const Vec3* pt);
float x_1oversqrt__Ff(float x);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void AddPhysics__6CActorFv(void* actor);
char* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* sp);
void fn_800BC8E4(void* self, float delay);

void fn_801B7978(char* self) {
    struct {
        Vec3 pos; // 8(r1)
        int pad0;
        float s;  // 24(r1)
        float c;  // 28(r1)
        int pad1;
    } loc;

    fn_800BCCFC(self);

    x_sincos__FfRfRf(x_frand__Fff(lbl_802823FC, lbl_80282400), &loc.s, &loc.c);
    loc.s *= x_frand__Fff(lbl_802823FC, lbl_802823E8);
    loc.c *= x_frand__Fff(lbl_802823FC, lbl_802823E8);

    char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    loc.pos = *(const Vec3*)(player + 0x48);
    loc.pos.y = lbl_802823EC;
    loc.pos.x += loc.c;
    loc.pos.z += loc.s;

    char* region = __cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
    if (ContainsPoint__7CRegionCFRC7vector3(region, &loc.pos) == 0) {
        const Vec3* regPos = (const Vec3*)(region + 0x48);
        loc.pos.x -= regPos->x;
        loc.pos.y -= regPos->y;
        loc.pos.y = lbl_802823FC;
        loc.pos.z -= regPos->z;

        float sq = loc.pos.x * loc.pos.x + loc.pos.z * loc.pos.z;
        bool ok = (sq >= lbl_80282408);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            loc.pos.x *= inv;
            loc.pos.z *= inv;
        }

        float rad = lbl_80282404;
        loc.pos.x *= rad;
        loc.pos.y *= rad;
        loc.pos.z *= rad;

        loc.pos.x += regPos->x;
        loc.pos.y += regPos->y;
        loc.pos.z += regPos->z;
        loc.pos.y = lbl_802823EC;
    }

    SetPosition__6CActorFRC7vector3(self, &loc.pos);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    Vec3* vel = (Vec3*)(*(char**)(self + 0x114) + 0x1C);
    float zero = lbl_802823FC;
    vel->x = zero;
    vel->z = zero;
    vel->y = lbl_802823F0;

    typedef void (*VFn4)(void*, int, void*, void*);
    char* vt = *(char**)(self + 0x260);
    ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 6, self, lbl_802A7C68);

    loc.pos.y = lbl_8028240C;
    char* p520 = *(char**)(self + 0x208);
    char* child = (p520 != 0) ? __opP6CActor__Ct8safe_ptr1Z6CActor(p520 + 0x24) : 0;
    SetPosition__6CActorFRC7vector3(child, &loc.pos);

    fn_800BC8E4(self, x_frand__Fff(lbl_802823F4, lbl_802823F8));
}
}
