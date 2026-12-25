// Vexx (GJXP51)
extern "C" {
void Begin__6CActorFv(void);

void fn_801AC27C(char* self) {
    int flag = 1;
    if ((*(int*)(self + 0x44) & 0x400) == 0) {
        flag = 0;
    }
    if (flag == 0) {
        Begin__6CActorFv();
    }
}
}
