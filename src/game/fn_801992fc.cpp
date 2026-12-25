// Vexx (GJXP51) - Span Area 1: fn_801992fc
// Address: 0x801992FC - 0x8019938C (size 0x90)
// Symbol: SlopeSlideSetup__13CPlayerObjectFR6CActor (SlopeSlideSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern const float m_ZeroVector__6CActor[3];
extern const float lbl_8027CF9C;

float x_sqrt__Ff(float);

void SlopeSlideSetup__13CPlayerObjectFR6CActor(char* self) {
    char* phys = *(char**)(self + 276);
    const float* v = (phys != 0) ? (const float*)(phys + 28) : m_ZeroVector__6CActor;
    float len = x_sqrt__Ff(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    float zero = lbl_8027CF9C;
    *(float*)(self + 3368) = len;
    *(float*)(self + 3364) = zero;
    char* p276 = *(char**)(self + 276);
    *(float*)(p276 + 16) = *(float*)(self + 1132);
    *(float*)(self + 14456) = zero;
    *(int*)(self + 14412) = 1;
    *(int*)(self + 14404) = 1;
    *(float*)(self + 14416) = *(float*)(self + 1168);
}
}
