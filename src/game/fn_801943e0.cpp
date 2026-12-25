// Vexx (GJXP51)
extern "C" {
void ActivateAutoTargetSystem__13CPlayerObjectFv();
void Fall__13CPlayerObjectFi(void*, int);

void fn_801943E0(char* self) {
    if (*(int*)(self + 0xa34) != 0) {
        ActivateAutoTargetSystem__13CPlayerObjectFv();
        Fall__13CPlayerObjectFi(self, 1);
    }
}
}
