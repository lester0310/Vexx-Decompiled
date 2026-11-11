// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CF6C;
float fn_8016A064(void*);
void fn_80169CA0(void*, float, float);

void fn_801986F0(char* self, float dt) {
    volatile int pad;
    float f1 = fn_8016A064(self);
    *(float*)(self + 0x848) = lbl_8027CF6C;
    fn_80169CA0(self, dt, f1);
}
}
