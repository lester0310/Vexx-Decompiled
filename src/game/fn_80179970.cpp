
extern "C" {
extern const float lbl_8027A61C;

float x_atan2__Fff(float x, float z);
void SetRotations__6CActorFfff(void* self, float rx, float ry, float rz);
void fn_8016A2E8(void* self, int a, void* b);
void AddPhysics__6CActorFv(void* self);

static inline void ZeroVec(char* p, int val) {
    *(int*)(p + 4) = val;
    *(int*)(p + 8) = val;
    *(int*)(p + 0) = val;
}

void fn_80179970(char* self, const char* arg1, char* arg2) {
    char* p30 = self;
    const float* pConst = &lbl_8027A61C;
    *(char**)(p30 + 2752) = arg2;
    float yaw = x_atan2__Fff(*(const float*)(arg1 + 36), *(const float*)(arg1 + 44));
    float zero_val = *pConst;
    SetRotations__6CActorFfff(p30, zero_val, yaw, zero_val);
    fn_8016A2E8(p30, 0, p30 + 2368);

    char* other = *(char**)(p30 + 2752);
    if (*(void**)(other + 276) == 0)
        AddPhysics__6CActorFv(other);
    int zero_int = *(int*)pConst;
    ZeroVec(*(char**)(other + 276) + 28, zero_int);
    ZeroVec(other + 284, zero_int);

    if (*(void**)(p30 + 276) == 0)
        AddPhysics__6CActorFv(p30);
    ZeroVec(*(char**)(p30 + 276) + 28, zero_int);

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(p30 + 608);
    ((VFn)*(void**)(vt + 612))(p30 + *(short*)(vt + 608), 6);
}
}
