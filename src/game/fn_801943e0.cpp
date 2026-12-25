// Vexx (GJXP51)
extern "C" {
void ActivateAutoTargetSystem__13CPlayerObjectFv();
void fn_8017A820(void*, int);

void fn_801943E0(char* self) {
    if (*(int*)(self + 0xa34) != 0) {
        ActivateAutoTargetSystem__13CPlayerObjectFv();
        fn_8017A820(self, 1);
    }
}
}
