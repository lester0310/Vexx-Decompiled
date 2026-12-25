// Vexx (GJXP51)
extern "C" {
void fn_802243C0(void*, int);
void fn_802507A4(void*, int);
void __builtin_delete(void*);

void __dt__20CRecentPlayerAttacksFv(char* self, int flags) {
    fn_802243C0(self + 0x10, 2);
    fn_802507A4(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}
