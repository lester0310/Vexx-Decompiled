struct Vec3 {
    float x, y, z;
};

struct AnimParams {
    int f00;
    int f04;
    int f08;
    float f0c;
    int f10;
    float f14;
    int f18;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A3F0; // 3.0f
extern const float lbl_8027A3F4; // 0.001f
extern const float lbl_8027A3F8; // 0.0f
extern const float lbl_8027A3FC; // 1.5708f
extern const float lbl_8027A400; // 0.5f
extern const float lbl_8027A404; // 1.0f

void fn_801986F0(void* self);
float x_sqrt__Ff(float x);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
float x_ModAngle2__Ff(float angle);
void* ModeInfo__6CActorCFi(void* self, int id);
char* GetModeAnimation__6CActorCFPC14CActorModeInfo(void* self, void* anim);
char* Mesh__6CActorFv(void* self);
void Fall__13CPlayerObjectFi(void* self, int flag);

static inline const Vec3* GetVel(const char* self) {
    const char* phys = *(const char* const*)(self + 0x114);
    return (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
}

void SkidToStopAdvance__13CPlayerObjectFR6CActorf(char* self) {
    typedef void (*VFn1)(void*, int);
    typedef void (*VFnAnim)(void*, const AnimParams*);

    fn_801986F0(self);

    const Vec3* vel = GetVel(self);
    if (vel->x * vel->x + vel->y * vel->y + vel->z * vel->z < lbl_8027A3F4) {
        float zero = lbl_8027A3F8;
        bool zeroIn = (*(float*)(self + 0x5A4) == zero && *(float*)(self + 0x5A8) == zero);
        if (!zeroIn) {
            char* vt = *(char**)(self + 0x260);
            ((VFn1)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 5);
        } else {
            *(int*)(self + 0xA38) = 226;
            char* vt = *(char**)(self + 0x260);
            ((VFn1)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        }
        return;
    }

    const Vec3* vel2 = GetVel(self);
    if (x_sqrt__Ff(vel2->x * vel2->x + vel2->y * vel2->y + vel2->z * vel2->z) < lbl_8027A3F0 &&
        *(int*)(self + 0xA3C) == 224) {
        float zero = lbl_8027A3F8;
        bool zeroIn = (*(float*)(self + 0x5A4) == zero && *(float*)(self + 0x5A8) == zero);
        if (!zeroIn) {
            CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
            float a = x_ModAngle2__Ff(*(float*)(self + 0x59C));
            if (a < zero)
                a = -a;
            if (a > lbl_8027A3FC) {
                *(int*)(self + 0xA3C) = 228;
                if (x_ModAngle2__Ff(*(float*)(self + 0x59C)) < zero) {
                    *(int*)(self + 0xA3C) = 227;
                }
            } else {
                *(int*)(self + 0xA3C) = 225;
            }
        } else {
            *(int*)(self + 0xA3C) = 225;
        }

        struct {
            AnimParams params;
            int pad[2];
        } loc;
        float blend = lbl_8027A400;
        void* animId = ModeInfo__6CActorCFi(self, *(int*)(self + 0xA3C));
        int mode = 4;
        AnimParams* p = &loc.params;
        char* info = GetModeAnimation__6CActorCFPC14CActorModeInfo(self, animId);

        int f00 = *(int*)(info + 4);
        int f04 = *(int*)(info + 8);
        loc.params.f00 = f00;
        loc.params.f04 = f04;
        p->f08 = 0;
        loc.params.f0c = lbl_8027A404;
        p->f10 = mode;
        p->f14 = blend;
        p->f18 = 2;

        char* mgr = Mesh__6CActorFv(self);
        char* vt = *(char**)(mgr + 0x58);
        ((VFnAnim)*(void**)(vt + 0x84))(mgr + *(short*)(vt + 0x80), p);
    }

    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
    }
}
}