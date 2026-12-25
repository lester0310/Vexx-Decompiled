// Vexx (GJXP51) - Span Area 1: fn_80170d80
// Address: 0x80170D80 - 0x801710F0 (size 0x370)
// Suggested PS2 name: CPlayerObject::PoleClimbAdvance (medium confidence)
// Build: needs -mps-float (frame 112) and .rodata 0x8027A2B4-0x8027A2CC owned
// by this unit (pool: 0, 0.01, 0.3, DEG2RAD, -0.3, PI).

struct vector3 {
    float x, y, z;
    vector3& operator-=(const vector3& b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
};

struct radian3 {
    float x, y, z;
};

extern "C" {
int KeepOnPoleWhileClimbingIt__13CPlayerObjectFv(void*);
void TurnPlayerByRadians__13CPlayerObjectFf(void*, float);
vector3 PositionBetweenHandsOnPole__13CPlayerObjectCFv(void*);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3*, void*, int);
void GetRotations__6CActorCFP7radian3(void*, radian3*);
float fn_80196DEC(void*, void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
float ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(void*, void*);
void MoveActiveHandPoleClimbing__13CPlayerObjectFf(void*, float);
void TestForGoingToPoleSit__13CPlayerObjectFv(void*);
extern float lbl_802A7B04;

static inline void DispatchVtbl(void* self, int code) {
    char* vtbl = *(char**)((char*)self + 608);
    char* adj = (char*)self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, code);
}

void PoleClimbAdvance__13CPlayerObjectFR6CActorf(void* self, float dt) {
    if (KeepOnPoleWhileClimbingIt__13CPlayerObjectFv(self) == 0) {
        if (*(int*)((char*)self + 2660) == 0) {
            DispatchVtbl(self, 77);
        } else {
            DispatchVtbl(self, 78);
        }
        return;
    }

    void* r9 = *(void**)((char*)self + 324);
    float f13 = r9 ? *(float*)((char*)r9 + 16) : 0.0f;
    if (f13 < 0.01f) {
        return;
    }

    if (*(char*)(*(char**)((char*)self + 2704) + 46) == 0) {
        DispatchVtbl(self, 1);
        return;
    }

    float rate = *(float*)((char*)self + 1444);
    float arate = rate;
    if (rate < 0.0f) {
        arate = -rate;
    }

    if (arate > 0.3f) {
        TurnPlayerByRadians__13CPlayerObjectFf(self, rate * (lbl_802A7B04 * 0.017453292f) * dt);

        vector3 v8 = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
        vector3 v9 = v8;
        const vector3& p = *(vector3*)((char*)self + 72);
        float px = p.x, py = p.y, pz = p.z;
        v9.x -= px;
        v9.y -= py;
        v9.z -= pz;

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &v9, 0, 0) == 0) {
            if (*(void**)((char*)self + 2704) == 0) {
                return;
            }
            radian3 rot;
            GetRotations__6CActorCFP7radian3(self, &rot);
            rot.y = fn_80196DEC(self, *(void**)((char*)self + 2704));
            SetRotations__6CActorFRC7radian3(self, &rot);
            vector3 pos = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
            SetPosition__6CActorFRC7vector3(self, &pos);
        }

        *(float*)((char*)self + 2748) = ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(self, *(void**)((char*)self + 2704));
    }

    if (*(float*)((char*)self + 1448) < -0.3f) {
        vector3 target = ((vector3*)((char*)self + 2712))[*(int*)((char*)self + 2660)];
        vector3 current = *(vector3*)((char*)self + 72);

        MoveActiveHandPoleClimbing__13CPlayerObjectFf(self, dt);

        vector3 v29 = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
        v29 -= *(vector3*)((char*)self + 72);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &v29, 0, 0) == 0) {
            if (*(void**)((char*)self + 2704) == 0) {
                return;
            }
            ((vector3*)((char*)self + 2712))[*(int*)((char*)self + 2660)] = target;
            SetPosition__6CActorFRC7vector3(self, &current);
        }

        if (*(int*)((char*)self + 2896) != 0) {
            TurnPlayerByRadians__13CPlayerObjectFf(self, 3.1415927f);
            DispatchVtbl(self, 1);
        }
    } else {
        if (*(int*)((char*)self + 2660) == 0) {
            DispatchVtbl(self, 77);
        } else {
            DispatchVtbl(self, 78);
        }
    }

    TestForGoingToPoleSit__13CPlayerObjectFv(self);
}
}
