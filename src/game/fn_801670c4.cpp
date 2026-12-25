// Vexx (GJXP51)
extern "C" {
void __dt__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(void*, int);
void __dt__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(void*, int);
void __builtin_delete(void*);

void __dt__20CRecentPlayerAttacksFv(char* self, int flags) {
    __dt__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(self + 0x10, 2);
    __dt__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}
