// Vexx (GJXP51) - Span Area 1: fn_80198adc
// Address: 0x80198ADC - 0x80198B50 (size 0x74)
// Symbol: CommonClimbSetup__13CPlayerObjectFv (CommonClimbSetup__13CPlayerObjectFv)

extern "C" {
void AddPhysics__6CActorFv(void*);
extern const float lbl_8027CF78;

struct vector3 {
    float x, y, z;
};

void CommonClimbSetup__13CPlayerObjectFv(char* self) {
    *(int*)(self + 0xFBC) = 1;
    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(self + 0x114);
    float zero = lbl_8027CF78;
    vector3* svel = (vector3*)(self + 0x11C);
    vector3* pvel = (vector3*)(phys + 0x1C);
    pvel->z = zero;
    pvel->y = zero;
    pvel->x = zero;
    svel->z = zero;
    svel->y = zero;
    svel->x = zero;
    *(int*)(self + 0xA64) = 2;
}
}
