// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281178;
void Setup__15CCameraBehaviorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

void fn_801AE028(char* self) {
    Setup__15CCameraBehaviorFv(self);
    SetMass__13CBasicPhysicsFf(*(void**)(self + 0x114), lbl_80281178);
}
}
