// Vexx (GJXP51) - Span Area 1: fn_8016e194
// Address: 0x8016E194 - 0x8016E2C8 (size 0x134)
// Symbol: LongJumpSetup__13CPlayerObjectFR6CActor (LongJumpSetup__13CPlayerObjectFR6CActor)

struct vector3 { float x; float y; float z; };
extern "C" {
extern const float lbl_8027A188;
void AddPhysics__6CActorFv(void*);
void ForwardInWorld__6CActorCFv(vector3* out, const void* self);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void fn_8017A108(void*, float);
void LongJumpSetup__13CPlayerObjectFR6CActor(void* self) {
    char* p = (char*)self;
    vector3 forward;
    if (*(void**)(p + 0x114) == 0) AddPhysics__6CActorFv(self);
    char* physics = *(char**)(p + 0x114);
    ForwardInWorld__6CActorCFv(&forward, self);
    vector3* f = &forward;
    float* position = (float*)(physics + 0x1C);
    float offset = *(float*)(p + 0x2BC)
        - (position[0] * forward.x + position[1] * f->y + position[2] * f->z);
    vector3 delta;
    delta.x = forward.x * offset;
    delta.y = f->y * offset;
    delta.z = f->z * offset;
    position[0] += delta.x;
    position[1] += delta.y;
    position[2] += delta.z;
    if (*(void**)(p + 0x114) == 0) AddPhysics__6CActorFv(self);
    const float* pk = &lbl_8027A188;
    *(float*)(*(char**)(p + 0x114) + 0x20) = *(float*)(p + 0x2B8);
    *(int*)(p + 0xA6C) = 13;
    float zero = *pk;
    int stop = 0;
    if (*(float*)(p + 0x5A4) == zero) stop = (*(float*)(p + 0x5A8) == zero);
    if (!stop) { CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self); fn_8017A108(self, zero); }
}
}
