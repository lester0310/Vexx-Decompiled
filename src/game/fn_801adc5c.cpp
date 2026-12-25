// Vexx (GJXP51) - Span Area 1: fn_801adc5c
// Address: 0x801ADC5C - 0x801ADDD8 (size 0x17C)
// Symbol: Update__23CMiniGameCameraBehaviorFf

extern "C" {
extern const float lbl_8028112C;
extern const float lbl_80281130;

char* Camera__15CCameraBehaviorCFv(void* self);
void CalculateLineOfSight__23CMiniGameCameraBehaviorFv(void* self);
void Reduce__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_Fv(void*);
void CalculateActorsToKeepInViewAvePosition__23CMiniGameCameraBehaviorFv(void* self);
void AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(void*, void*, float, int, int, int);
int size__Q25x_std192list(void*);
void UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv(void*);
void UpdateVelocity__23CMiniGameCameraBehaviorFf(void*, float);
void AdjustLineOfSight__23CMiniGameCameraBehaviorFv(void*);
void AdjustYCoordinate__23CMiniGameCameraBehaviorFv(void*);
void Update__15CCameraBehaviorFf(void*, float);
void AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(void*, void*, int, int, int);

void Update__23CMiniGameCameraBehaviorFf(char* self, float dt) {

    if (*(int*)(self + 0x2F4) == 0 ||
        *(int*)(Camera__15CCameraBehaviorCFv(self) + 0x574) != 0 ||
        *(int*)(Camera__15CCameraBehaviorCFv(self) + 0x57C) != 0)
    {
        CalculateLineOfSight__23CMiniGameCameraBehaviorFv(self);
        return;
    }

    if (*(int*)(Camera__15CCameraBehaviorCFv(self) + 0x578) != 0) {
        return;
    }

    char* targetList = self + 0x2F8;
    int flag = 0;

    char* target = Camera__15CCameraBehaviorCFv(self);
    *(unsigned int*)(target + 0x5C4) |= 4;
    Reduce__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_Fv(targetList);
    CalculateActorsToKeepInViewAvePosition__23CMiniGameCameraBehaviorFv(self);

    AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(Camera__15CCameraBehaviorCFv(self), self + 0x30C, lbl_8028112C, 1, 0, 0);

    if (dt != lbl_80281130) {
        typedef float (*GetSpeedFn)(char*);
        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x1E8);
        GetSpeedFn fn = *(GetSpeedFn*)(vtable + 0x1EC);
        float speed = fn(self + offset) * *(float*)(self + 0x28C);

        if (speed != lbl_80281130 && size__Q25x_std192list(targetList) != 0) {
            flag = 1;
            UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv(self);
            UpdateVelocity__23CMiniGameCameraBehaviorFf(self, dt);
            AdjustLineOfSight__23CMiniGameCameraBehaviorFv(self);
            AdjustYCoordinate__23CMiniGameCameraBehaviorFv(self);
        }
    }

    Update__15CCameraBehaviorFf(self, dt);

    if (flag != 0) {
        AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(self, self + 0x48, 1, 0, 0);
    }
}
}
