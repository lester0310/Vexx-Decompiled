// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281EDC;

void fn_801CF960(void*);
void SetGravityEffect__6CActorf(void*, float);

void fn_801B4138(char* self) {
    fn_801CF960(self);
    *(int*)(self + 0x5D0) += 1;
    char* p = *(char**)(self + 0x144);
    bool present = p != 0;
    if (present)
        *(int*)(p + 0x24) = 1;
    SetGravityEffect__6CActorf(self, lbl_80281EDC);
}
}
