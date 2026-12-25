// MATCHING

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float PlayerIsViableTargetWhileFlying;
extern float fPLAYER_MAX_STEP_HEIGHT;

int WasInWater__13CPlayerObjectCFv(void*);
void ExitWater__13CPlayerObjectFv(void*);
void ZeroPitchAndRoll__13CPlayerObjectFv(void*);
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void SetCollides__6CActorFi(void*, int);
void* GetBlendedCamera__13CPlayerObjectFv(void*);
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);
void Activate__17CVexxFireBallModeFi(void*, int);

void FlySetup__13CPlayerObjectFR6CActor(char* self) {
    float f31 = PlayerIsViableTargetWhileFlying;
    vector3 vec;
    vector3* r30 = &vec;
    vec.x = f31;
    *(int*)(self + 0xC48) = 1;
    r30->y = f31;
    r30->z = f31;

    if (WasInWater__13CPlayerObjectCFv(self) != 0) {
        ExitWater__13CPlayerObjectFv(self);
    }

    vector3* v1c = (vector3*)(*(char**)(self + 0x114) + 0x1C);
    v1c->z = f31;
    v1c->y = f31;
    v1c->x = f31;

    ZeroPitchAndRoll__13CPlayerObjectFv(self);

    *(vector3*)(*(char**)(self + 0x114) + 0x28) = *r30;

    vector3* v11c = (vector3*)(self + 0x11C);
    v11c->z = f31;
    v11c->y = f31;
    v11c->x = f31;

    float f1 = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, f1, f1);
    SetCollides__6CActorFi(self, 0);

    *(unsigned int*)(self + 0x40) &= ~0x20;

    if (GetBlendedCamera__13CPlayerObjectFv(self) != 0) {
        void* r9 = GetBlendedCamera__13CPlayerObjectFv(self);
        *(unsigned int*)((char*)r9 + 0x5C4) |= 2;
        if (GetJinxedCamera__13CPlayerObjectFv(self) != 0) {
            void* cam = GetJinxedCamera__13CPlayerObjectFv(self);
            UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 0);
        }
    }

    *(int*)(self + 0xB10) = 1;
    *(int*)(self + 0xB14) = 1;
    Activate__17CVexxFireBallModeFi(self + 0xDA0, 0);
}
}
