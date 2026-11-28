// Vexx (GJXP51) - Span Area 1: fn_80170988
// Address: 0x80170988 - 0x80170D80 (size 0x3F8)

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
void ForwardInWorld__6CActorCFv(vector3*, void*);
float x_sqrt__Ff(float);
void fn_8019945C(void*, float, void*, int);

static inline void DispatchVtbl(void* self, int code) {
    char* vtbl = *(char**)((char*)self + 608);
    char* adj = (char*)self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, code);
}

void fn_80170988(void* self, float dt) {
    fn_80179CA8(self);

    void* r9_324 = *(void**)((char*)self + 324);
    float s = r9_324 ? *(float*)((char*)r9_324 + 16) : 0.0f;
    if (s < 0.01f) {
        return;
    }

    void* p2704 = *(void**)((char*)self + 2704);
    if (*(char*)((char*)p2704 + 46) == 0) {
        DispatchVtbl(self, 1);
        return;
    }

    float f13_1444 = *(float*)((char*)self + 1444);
    float f30 = *(float*)((char*)self + 76);
    float abs1444 = (f13_1444 < 0.0f) ? -f13_1444 : f13_1444;

    if (abs1444 > 0.3f) {
        float f1 = 360.0f * 0.017453292f * f13_1444 * dt;
        fn_80196D60(self, f1);

        vector3 v8;
        fn_80179508(&v8, self);

        vector3 v24;
        v24.x = v8.x - *(float*)((char*)self + 72);
        v24.y = v8.y - *(float*)((char*)self + 76);
        v24.z = v8.z - *(float*)((char*)self + 80);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &v24, 0, 0) == 0) {
            void* p2704_2 = *(void**)((char*)self + 2704);
            if (p2704_2 == 0) {
                return;
            }

            radian3 rot;
            vector3 pos;
            GetRotations__6CActorCFP7radian3(self, &rot);
            rot.y = fn_80196DEC(self, p2704_2);
            SetRotations__6CActorFRC7radian3(self, &rot);
            fn_80179508(&pos, self);
            SetPosition__6CActorFRC7vector3(self, &pos);
        }

        *(float*)((char*)self + 2748) = fn_80178FF0(self, *(void**)((char*)self + 2704));
    }

    if (*(float*)((char*)self + 1448) > 0.3f) {
        int idx = *(int*)((char*)self + 2660);
        vector3* arr = (vector3*)((char*)self + 2712);
        vector3 target = arr[idx];
        vector3 current = *(vector3*)((char*)self + 72);

        fn_801710F0(self, dt);

        vector3 v40;
        fn_80179508(&v40, self);

        v40.x -= *(float*)((char*)self + 72);
        v40.y -= *(float*)((char*)self + 76);
        v40.z -= *(float*)((char*)self + 80);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &v40, 0, 0) == 0) {
            if (*(void**)((char*)self + 2704) == 0) {
                return;
            }
            arr[idx] = target;
            SetPosition__6CActorFRC7vector3(self, &current);
        }

        if (*(int*)((char*)self + 2896) != 0) {
            fn_80196D60(self, 3.14159f);

            vector3 fwd;
            ForwardInWorld__6CActorCFv(&fwd, self);

            float len = x_sqrt__Ff(fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z);
            float scale = (len > 0.0f) ? (6.0f / len) : 0.0f;
            fwd.x *= scale;
            fwd.y *= scale;
            fwd.z *= scale;

            fn_8019945C(self, 0.2f, &fwd, 1);
            DispatchVtbl(self, 1);
            *(float*)((char*)self + 2708) = 0.25f;
            return;
        }

        if (*(float*)((char*)self + 76) == f30) {
            DispatchVtbl(self, 30);
            return;
        }
    } else {
        int code = (*(int*)((char*)self + 2660) == 0) ? 77 : 78;
        DispatchVtbl(self, code);
    }
}
}
