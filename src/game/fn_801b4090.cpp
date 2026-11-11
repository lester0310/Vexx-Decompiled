// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281ED8;
void SetGravityEffect__6CActorf(void*, float);

void fn_801B4090(char* self) {
    *(int*)(self + 0x630) = 0;
    *(float*)(self + 0x384) = lbl_80281ED8;
    SetGravityEffect__6CActorf(self, lbl_80281ED8);
}
}
