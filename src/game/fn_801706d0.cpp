// Vexx (GJXP51) - Span Area 1: fn_801706d0
// Address: 0x801706D0 - 0x80170988 (size 0x2B8)
// Symbol: fn_801706D0 (fn_801706D0)

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

struct radian3 {
    float X, Y, Z;
};

extern "C" {
    extern const float lbl_802A7B04; // 360.0f

    int fn_80179CA8(void*, float);
    void fn_80196D60(void*, float);
    void fn_80179508(vector3*, void*);
    int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);
    void GetRotations__6CActorCFP7radian3(void*, radian3*);
    float fn_80196DEC(void*, void*);
    void SetRotations__6CActorFRC7radian3(void*, const radian3&);
    void SetPosition__6CActorFRC7vector3(void*, const vector3&);
    float fn_80178FF0(void*, void*);
    int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        void*, void*, void*, int, const vector3&, const vector3&, float);
}

extern "C" void fn_801706D0(void* self, float dt) {
    int res = fn_80179CA8(self, dt);
    int r28 = (res != 0) ? 1 : 0;

    char* pState = *(char**)((char*)self + 324);
    float timer = pState ? *(float*)(pState + 16) : 0.0f;
    if (timer < 0.01f) {
        return;
    }

    char* r9 = *(char**)((char*)self + 2704);
    if (r9[46] == 0) {
        char* vtbl = *(char**)((char*)self + 608);
        char* desc = vtbl + 608;
        char* adj = (char*)self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, 1);
        return;
    }

    float f0 = *(float*)((char*)self + 1448);
    if (f0 > 0.3f) {
        int r0 = *(int*)((char*)self + 2660);
        int state;
        if (r0 == 1) {
            state = 75;
        } else if (r0 == 0) {
            state = 74;
        } else {
            *(int*)((char*)self + 2660) = 0;
            state = 74;
        }
        char* vtbl = *(char**)((char*)self + 608);
        char* desc = vtbl + 608;
        char* adj = (char*)self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, state);
        return;
    }

    float f13 = *(float*)((char*)self + 1444);
    float absF13 = f13 >= 0.0f ? f13 : -f13;
    if (absF13 > 0.3f) {
        float speed = lbl_802A7B04 * 0.017453292f * f13 * dt;
        fn_80196D60(self, speed);

        vector3 newPos;
        fn_80179508(&newPos, self);

        vector3 delta;
        delta.X = newPos.X - *(float*)((char*)self + 72);
        delta.Y = newPos.Y - *(float*)((char*)self + 76);
        delta.Z = newPos.Z - *(float*)((char*)self + 80);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, delta, 0, 0) == 0) {
            radian3 rot;
            GetRotations__6CActorCFP7radian3(self, &rot);
            rot.Y = fn_80196DEC(self, *(void**)((char*)self + 2704));
            SetRotations__6CActorFRC7radian3(self, rot);

            vector3 pos2;
            fn_80179508(&pos2, self);
            SetPosition__6CActorFRC7vector3(self, pos2);
        }

        *(float*)((char*)self + 2748) = fn_80178FF0(self, *(void**)((char*)self + 2704));
    }

    float f13_p = *(float*)((char*)self + 1448);
    float absF13_p = f13_p >= 0.0f ? f13_p : -f13_p;
    if (absF13_p > 0.3f && r28 == 0) {
        vector3 start = *(vector3*)((char*)self + 72);
        vector3 dir(0.0f, 0.7f, 0.0f);
        char col[112];
        void* pLevel = *(void**)((char*)self + 88);
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                pLevel, col, self, 3, start, dir, 0.1f) == 0) {
            char* vtbl = *(char**)((char*)self + 608);
            char* desc = vtbl + 608;
            char* adj = (char*)self + *(short*)desc;
            (*(void (**)(void*, int))(desc + 4))(adj, 73);
        }
    }
}
