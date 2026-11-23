struct radian3 {
    float x, y, z;
};

struct PlayerSub {
    int mode;
    int prevMode;
};

extern "C" {
radian3 BuildAngles__15CSchizoRotationFRC10quaternion(const void*);
}

struct CSchizoRotation {
    int dirty;
    char quat[16];
    radian3 angles;

    inline radian3 GetAngles() const {
        if (dirty != 0)
            return BuildAngles__15CSchizoRotationFRC10quaternion(quat);
        return angles;
    }
};

struct Player {
    char pad[0xF4];
    CSchizoRotation rot;
    char pad2[0x144 - (0xF4 + sizeof(CSchizoRotation))];
    PlayerSub* sub;

    inline int GetPrevMode() const {
        return sub != 0 ? sub->prevMode : 0;
    }
};

extern "C" {
extern const float lbl_8027A1F0;
extern const float lbl_8027A1F4;
extern const float lbl_8027A1F8;

void AddPhysics__6CActorFv(void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
char* fn_80197AB0(void*);
void fn_801AC824(void*, float);
void fn_8019863C(void*);
int fn_801782D8(void*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);

void fn_8016F20C(Player* self) {
    char* p = (char*)self;

    if (*(void**)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)(*(char**)(p + 0x114) + 0x20) = lbl_8027A1F0;

    radian3 angles = self->rot.GetAngles();
    angles.z = lbl_8027A1F0;
    angles.x = lbl_8027A1F0;
    SetRotations__6CActorFRC7radian3(self, &angles);

    char* obj = fn_80197AB0(self);
    char* vtable = *(char**)(obj + 0x260);
    short offset = *(short*)(vtable + 0x368);
    typedef void (*method_t)(void*, float, float);
    method_t method = *(method_t*)(vtable + 0x36C);
    method(obj + offset, lbl_8027A1F4, lbl_8027A1F8);

    fn_801AC824(fn_80197AB0(self), lbl_8027A1F0);

    volatile int pad1;
    volatile int pad2;

    if (self->GetPrevMode() != 0x40) {
        *(float*)(p + 0xCA8) = lbl_8027A1F0;
        fn_8019863C(self);
    }

    if (fn_801782D8(self) != 0) {
        char* camera = fn_80197AB0(self);
        if (camera != 0) {
            UseUnderwaterSwimCam__13CJinxedCameraFi(camera, 0);
        }
    }
}
}