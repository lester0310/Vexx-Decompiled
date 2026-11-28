// Vexx (GJXP51) - Span Area 1: fn_80170d80
// Address: 0x80170D80 - 0x801710F0 (size 0x370)

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

extern "C" {
int fn_80179CA8(void*);
void fn_80196D60(void*, float);
int fn_80179508(vector3*, void*);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3*, void*, int);
void GetRotations__6CActorCFP7radian3(void*, radian3*);
float fn_80196DEC(void*, void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
float fn_80178FF0(void*, void*);
void fn_801710F0(void*, float);
void fn_80194AF0(void*);

static inline void DispatchVtbl(void* self, int code) {
    char* vtbl = *(char**)((char*)self + 608);
    char* adj = (char*)self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, code);
}

void fn_80170D80(void* self, float dt) {
    if (fn_80179CA8(self) == 0) {
        int code = (*(int*)((char*)self + 2660) == 0) ? 77 : 78;
        DispatchVtbl(self, code);
        return;
    }

    void* r9 = *(void**)((char*)self + 324);
    float f13;
    if (r9 != 0) {
        f13 = *(float*)((char*)r9 + 16);
    } else {
        f13 = 0.0f;
    }

    if (f13 < 0.01f) {
        return;
    }

    void* r9_2704 = *(void**)((char*)self + 2704);
    if (*(char*)((char*)r9_2704 + 46) == 0) {
        DispatchVtbl(self, 1);
        return;
    }

    float f13_1444 = *(float*)((char*)self + 1444);
    float f12 = f13_1444;
    if (f13_1444 < 0.0f) {
        f12 = -f13_1444;
    }

    if (f12 > 0.3f) {
        float f1 = 360.0f * 0.017453292f * f13_1444 * dt;
        fn_80196D60(self, f1);

        vector3 v8;
        fn_80179508(&v8, self);

        vector3 v9 = v8;
        v9.x -= *(float*)((char*)self + 72);
        v9.y -= *(float*)((char*)self + 76);
        v9.z -= *(float*)((char*)self + 80);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &v9, 0, 0) == 0) {
            void* p2704 = *(void**)((char*)self + 2704);
            if (p2704 == 0) {
                return;
            }

            radian3 rot;
            vector3 pos;
            GetRotations__6CActorCFP7radian3(self, &rot);
            rot.y = fn_80196DEC(self, p2704);
            SetRotations__6CActorFRC7radian3(self, &rot);
            fn_80179508(&pos, self);
            SetPosition__6CActorFRC7vector3(self, &pos);
        }

        *(float*)((char*)self + 2748) = fn_80178FF0(self, *(void**)((char*)self + 2704));
    }

    if (*(float*)((char*)self + 1448) < -0.3f) {
        int idx = *(int*)((char*)self + 2660);
        vector3* arr = (vector3*)((char*)self + 2712);
        vector3 target = arr[idx];
        vector3 current = *(vector3*)((char*)self + 72);

        fn_801710F0(self, dt);

        vector3 v29;
        fn_80179508(&v29, self);

        v29.x -= *(float*)((char*)self + 72);
        v29.y -= *(float*)((char*)self + 76);
        v29.z -= *(float*)((char*)self + 80);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &v29, 0, 0) == 0) {
            if (*(void**)((char*)self + 2704) == 0) {
                return;
            }
            arr[idx] = target;
            SetPosition__6CActorFRC7vector3(self, &current);
        }

        if (*(int*)((char*)self + 2896) != 0) {
            fn_80196D60(self, 3.14159f);
            DispatchVtbl(self, 1);
            fn_80194AF0(self);
            return;
        }
    } else {
        int code = (*(int*)((char*)self + 2660) == 0) ? 77 : 78;
        DispatchVtbl(self, code);
    }

    fn_80194AF0(self);
}
}
