// Vexx (GJXP51) - Span Area 1: fn_801aea88
// Address: 0x801AEA88 - 0x801AED2C (size 0x2A4)
// Symbol: Update__Q26Bosses10CMummyBallFf (Update__Q26Bosses10CMummyBallFf)

struct vector3 {
    float X, Y, Z;
};

extern "C" {
    extern const char lbl_8028120C[];
    extern float lbl_8028152C;
    extern const float lbl_80281530;
    extern const float lbl_80281534;
    extern const float lbl_80281538;

    void* Player__6CLevelCFi(void*, int);
    void ResetTargets__10CGeneralAiFv(void*);
    int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const void*);
    void* Region__6CActorCFi(void*, int);
    int x_strcmp__FPCcT0(const char*, const char*);
    int MoveTowardsTarget__9CCreatureFf(void*, float);
    void Update__9CCreatureFf(void*, float);
    void TransformBackIntoMummy__Q26Bosses10CMummyBallFv(void*);
    float x_1oversqrt__Ff(float);
    int CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(void*, const vector3*, float, float, float, float);
    float SignedDistanceToBoundary__7CRegionCFRC7vector3(void*, const vector3*);
}

extern "C" void Update__Q26Bosses10CMummyBallFf(void* self, float dt) {
    void* pLevel = *(void**)((char*)self + 88);
    if (!Player__6CLevelCFi(pLevel, 0)) {
        return;
    }

    int* pState = *(int**)((char*)self + 324);
    int state = pState ? *pState : 0;
    if (state == 0) {
        ResetTargets__10CGeneralAiFv(self);
    }

    if (Player__6CLevelCFi(*(void**)((char*)self + 88), 0)) {
        if (*(void**)((char*)self + 1412) == 0) {
            void* links = *(void**)((char*)self + 520);
            int count = links ? size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor((char*)links + 60) : 0;
            for (int i = 0; i < count; i++) {
                void* actor = Region__6CActorCFi(self, i);
                if (actor && x_strcmp__FPCcT0(lbl_8028120C, *(char**)((char*)actor + 116)) == 0) {
                    *(void**)((char*)self + 1412) = actor;
                    break;
                }
            }
        }

        float step = dt;
        char* vtbl = *(char**)((char*)self + 608);
        char* desc = vtbl + 976;
        char* adj = (char*)self + *(short*)desc;
        (*(void (**)(void*, float))(desc + 4))(adj, dt);

        MoveTowardsTarget__9CCreatureFf(self, step);
        Update__9CCreatureFf(self, dt);
    }

    pState = *(int**)((char*)self + 324);
    state = pState ? *pState : 0;
    if (state == 19) {
        return;
    }

    float delay = *(float*)((char*)self + 1424);
    if (delay > lbl_8028152C) {
        float elapsed = *(float*)((char*)self + 1428) + dt;
        *(float*)((char*)self + 1428) = elapsed;
        if (elapsed > delay) {
            *(int*)((char*)self + 1436) = 0;
            TransformBackIntoMummy__Q26Bosses10CMummyBallFv(self);
        }
    }

    pState = *(int**)((char*)self + 324);
    state = pState ? *pState : 0;
    if (state == 0) {
        return;
    }

    void* settings = *(void**)((char*)self + 500);
    const float* zeroPtr = &lbl_8028152C;
    float extent = *(float*)((char*)settings + 36);
    dt = *(float*)((char*)settings + 40);

    vector3 storage;
    const float* eps = &lbl_80281530;
    vector3* dir = &storage;
    const vector3* pos = (const vector3*)((char*)self + 72);
    *dir = *pos;
    dir->X -= *(float*)((char*)self + 196);
    float zero = *zeroPtr;
    dir->Y = zero;
    dir->Z -= *(float*)((char*)self + 204);
    float lenSq = dir->X * dir->X + dir->Z * dir->Z;
    bool valid = lenSq >= *eps;
    if (valid) {
        float inv = x_1oversqrt__Ff(lenSq);
        dir->X *= inv;
        dir->Z *= inv;
    }

    if (CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(self, dir, dt, zero, extent, lbl_80281534)) {
        void* bounds = *(void**)((char*)self + 1412);
        const float* threshold = &lbl_80281538;
        float res = SignedDistanceToBoundary__7CRegionCFRC7vector3(bounds, pos);
        if (res > *threshold) {
            char* vtbl = *(char**)((char*)self + 608);
            char* desc = vtbl + 608;
            char* adj = (char*)self + *(short*)desc;
            (*(void (**)(void*, int))(desc + 4))(adj, 19);
        }
    }
}
