// Vexx (GJXP51)
extern "C" {
void fn_802521B8(void*, int);
void __builtin_delete(void*);

void __dt__14CRecentVictimsFv(char* self, int flags) {
    fn_802521B8(self + 0x10, 2);
    fn_802521B8(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}
