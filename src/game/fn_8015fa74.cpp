// Vexx (GJXP51)
extern "C" {
int x_stricmp__FPCcT0(const char*, const char*);

int ConditionIsTrue__23CVexxCountdownLinkCauseCFPC6CActorPC6CActorPCv(char* self, int dummy1, int dummy2, const char* str) {
    char* s = *(char**)(self + 0x14);
    int res = 0;
    if (*(int*)(s - 8) == 0 || x_stricmp__FPCcT0(s, str) == 0) {
        res = 1;
    }
    return res;
}
}
