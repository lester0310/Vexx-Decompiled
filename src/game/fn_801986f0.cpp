// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CF6C;
float ReduceVelocity__13CPlayerObjectFf(void*);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void*, float, float);

void fn_801986F0(char* self, float dt) {
    float f1 = ReduceVelocity__13CPlayerObjectFf(self);
    *(float*)(self + 0x848) = lbl_8027CF6C;
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, f1);
}
}
