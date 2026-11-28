// Vexx (GJXP51) - Span Area 1: bosses_csumo
// Address: 0x801B22DC - 0x801B2574 (size 0x298)
// Symbol: Bosses::CSumo::EnterStunnedMode (EnterStunnedMode)

struct vector3 {
    float X, Y, Z;
    void Zero() {
        Y = 0.0f;
        Z = 0.0f;
        X = 0.0f;
    }
};

extern "C" {
    float x_frand__Fff(float, float);
    const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
    void fn_801CF960(void*);
    void* __rf__17safe_ptrCFv(void*);
    float x_1oversqrt__Ff(float);
    void fn_801D3550(void*, const vector3*);
    void AddPhysics__6CActorFv(void*);
    void SetGravityEffect__6CActorf(void*, float);
}

extern "C" void EnterStunnedMode(void* self) {
    ((vector3*)((char*)self + 1168))->Zero();

    float f0 = *(float*)((char*)self + 736);
    if (f0 > 0.0f) {
        float f1 = *(float*)((char*)self + 740);
        if (f1 > 0.0f) {
            float r = x_frand__Fff(-f1, f1);
            float sum = f0 + r;
            float minVal = 0.01f;
            f0 = max__H1Zf_5x_stdRCX01T1_RCX01(sum, minVal);
        }
    }
    float zero = 0.0f;
    f0 = max__H1Zf_5x_stdRCX01T1_RCX01(f0, zero);

    *(int*)((char*)self + 1304) = 0;
    *(float*)((char*)self + 1300) = f0;
    fn_801CF960(self);

    int* pState = *(int**)((char*)self + 324);
    if (pState != 0) {
        *(int*)((char*)pState + 36) = 1;
    }

    vector3 dir = *(vector3*)((char*)self + 72);
    void* sp = (char*)self + 1408;
    char* target = (char*)__rf__17safe_ptrCFv(sp);
    dir.X -= *(float*)(target + 72);
    dir.Y -= *(float*)(target + 76);
    dir.Z -= *(float*)(target + 80);

    float lenSq = dir.X * dir.X + dir.Y * dir.Y + dir.Z * dir.Z;
    if (lenSq >= 1e-25f) {
        float invLen = x_1oversqrt__Ff(lenSq);
        dir.X *= invLen;
        dir.Y *= invLen;
        dir.Z *= invLen;
    }
    dir.X *= 10000.0f;
    dir.Y *= 10000.0f;
    dir.Z *= 10000.0f;

    char* target2 = (char*)__rf__17safe_ptrCFv(sp);
    dir.X += *(float*)(target2 + 72);
    dir.Y += *(float*)(target2 + 76);
    dir.Z += *(float*)(target2 + 80);
    fn_801D3550((char*)self + 1368, &dir);

    *(float*)((char*)self + 900) = 10.0f;
    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* pPhys = *(char**)((char*)self + 276);
    ((vector3*)(pPhys + 28))->Zero();
    ((vector3*)((char*)self + 1168))->Zero();
    ((vector3*)((char*)self + 1180))->Zero();
    SetGravityEffect__6CActorf(self, 0.0f);
}
