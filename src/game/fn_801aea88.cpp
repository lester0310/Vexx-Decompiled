// Vexx (GJXP51) - Span Area 1: fn_801aea88
// Address: 0x801AEA88 - 0x801AED2C (size 0x2A4)
// Symbol: fn_801AEA88 (fn_801AEA88)

struct vector3 {
    float X, Y, Z;
};

extern "C" {
    void* Player__6CLevelCFi(void*, int);
    void fn_801CF960(void*);
    int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const void*);
    void* fn_800D5BB0(void*, int);
    int x_strcmp__FPCcT0(const char*, const char*);
    void fn_801C7148(void*, float);
    void fn_801C4A18(void*, float);
    void fn_801AEF60(void*);
    float x_1oversqrt__Ff(float);
    int fn_801CD650(void*, const vector3*, float, float, float, float);
    float fn_800EB5F4(void*, const vector3*);
}

extern "C" void fn_801AEA88(void* self, float dt) {
    void* pLevel = *(void**)((char*)self + 88);
    if (!Player__6CLevelCFi(pLevel, 0)) {
        return;
    }

    int* pState = *(int**)((char*)self + 324);
    int state = pState ? *pState : 0;
    if (state == 0) {
        fn_801CF960(self);
    }

    if (Player__6CLevelCFi(*(void**)((char*)self + 88), 0)) {
        if (*(void**)((char*)self + 1412) == 0) {
            void* r3 = *(void**)((char*)self + 520);
            int count = r3 ? size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor((char*)r3 + 60) : 0;
            for (int i = 0; i < count; i++) {
                void* actor = fn_800D5BB0(self, i);
                if (actor && x_strcmp__FPCcT0("ArenaBounds", *(char**)((char*)actor + 116)) == 0) {
                    *(void**)((char*)self + 1412) = actor;
                    break;
                }
            }
        }

        char* vtbl = *(char**)((char*)self + 608);
        char* desc = vtbl + 976;
        char* adj = (char*)self + *(short*)desc;
        (*(void (**)(void*, float))(desc + 4))(adj, dt);

        fn_801C7148(self, dt);
        fn_801C4A18(self, dt);
    }

    pState = *(int**)((char*)self + 324);
    state = pState ? *pState : 0;
    if (state == 19) {
        return;
    }

    float f13 = *(float*)((char*)self + 1424);
    if (f13 > 0.0f) {
        float f0 = *(float*)((char*)self + 1428) + dt;
        *(float*)((char*)self + 1428) = f0;
        if (f0 > f13) {
            *(int*)((char*)self + 1436) = 0;
            fn_801AEF60(self);
        }
    }

    pState = *(int**)((char*)self + 324);
    state = pState ? *pState : 0;
    if (state == 0) {
        return;
    }

    void* r9 = *(void**)((char*)self + 500);
    float f29 = *(float*)((char*)r9 + 36);
    float f31_val = *(float*)((char*)r9 + 40);

    vector3 pos = *(vector3*)((char*)self + 72);
    vector3 dir;
    dir.X = pos.X - *(float*)((char*)self + 196);
    dir.Y = 0.0f;
    dir.Z = pos.Z - *(float*)((char*)self + 204);

    float lenSq = dir.X * dir.X + dir.Z * dir.Z;
    if (lenSq >= 1e-25f) {
        float inv = x_1oversqrt__Ff(lenSq);
        dir.X *= inv;
        dir.Z *= inv;
    }

    if (fn_801CD650(self, &dir, f31_val, 0.0f, f29, 0.1f)) {
        void* bounds = *(void**)((char*)self + 1412);
        float res = fn_800EB5F4(bounds, &pos);
        if (res > -1.2f) {
            char* vtbl = *(char**)((char*)self + 608);
            char* desc = vtbl + 608;
            char* adj = (char*)self + *(short*)desc;
            (*(void (**)(void*, int))(desc + 4))(adj, 19);
        }
    }
}
