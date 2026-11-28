// Vexx (GJXP51) - Span Area 1: fn_8016f340
// Address: 0x8016F340 - 0x8016F5FC (size 0x2BC)
// Symbol: fn_8016F340 (fn_8016F340)

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct vector3 {
    float x, y, z;
};

extern "C" {
    void fn_8016A638(void*);
    void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
    float x_ModAngle2__Ff(float);
    void SetRotations__6CActorFRC7radian3(void*, const radian3*);
    void fn_800D5944(void*, int);
    void fn_80196B8C(void*, float);
    void ForwardInWorld__6CActorCFv(vector3*, void*);
    int fn_80178B20(void*);
    int fn_80196C74(void*);
    void fn_80198590(void*, float);
    void fn_8019863C(void*);
    int fn_801985E4(void*, void*);
    void AddPhysics__6CActorFv(void*);
}

extern "C" void fn_8016F340(char* self, float dt) {
    fn_8016A638(self);

    float f30 = *(float*)(self + 972) * 0.017453292f * dt;
    float f29 = f30;
    if (*(float*)(self + 1436) != 0.0f) {
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(self + 248));
        } else {
            rot = *(radian3*)(self + 264);
        }

        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (f29 != 0.0f) {
            float absDiff = (diff < 0.0f) ? -diff : diff;
            if (absDiff > f29) {
                if (diff < 0.0f) {
                    f30 = -f29;
                }
                *(float*)(self + 1436) = diff - f30;
                rot.y += f30;
            } else {
                rot.y += diff;
                *(float*)(self + 1436) = 0.0f;
            }
        } else {
            rot.y += diff;
        }
        SetRotations__6CActorFRC7radian3(self, &rot);
    }

    if (*(float*)(self + 1436) != 0.0f) {
        if (*(int*)(self + 2620) != 64) {
            *(int*)(self + 2620) = 64;
            fn_800D5944(self, 64);
        }
    } else {
        if (*(int*)(self + 2620) != 63) {
            *(int*)(self + 2620) = 63;
            fn_800D5944(self, 63);
        }
    }

    fn_80196B8C(self, dt);

    if (*(float*)(self + 3236) != 0.0f) {
        char* phys = *(char**)(self + 276);
        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);
        float speed = *(float*)(self + 3236);
        *(float*)(phys + 40) += fwd.x * speed;
        *(float*)(phys + 44) += fwd.y * speed;
        *(float*)(phys + 48) += fwd.z * speed;
    }

    if (fn_80178B20(self) != 0) {
        return;
    }

    if (fn_80196C74(self) == 0) {
        int state = (*(int*)(self + 2220) == 3) ? 219 : 65;
        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 608;
        char* adj = self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, state);
    }

    fn_80198590(self, dt);
    fn_8019863C(self);

    if (fn_801985E4(self, self + 72) == 0) {
        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 608;
        char* adj = self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, 1);
    }

    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(self + 276);
    *(float*)(phys + 32) = 0.0f;
}
