// Vexx (GJXP51)
extern "C" {
extern void* __vt__Q26Bosses10CBaseMummy;
void fn_801CF850(void*);

void __dt__Q26Bosses10CMummyBallFv(void* self) {
    *(void**)((char*)self + 0x260) = &__vt__Q26Bosses10CBaseMummy;
    fn_801CF850(self);
}
}
