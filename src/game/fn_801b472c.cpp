// Vexx (GJXP51) - Span Area 1: fn_801b472c
// Address: 0x801B472C - 0x801B47AC (size 0x80)
// Symbol: __dt__Q26Bosses6CSumo1Fv (__dt__Q26Bosses6CSumo1Fv)

extern "C" {
extern void* __vt__Q26Bosses6CSumo1;
extern void* __vt__Q26Bosses5CSumo;
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void fn_801CF850(void*, int);

void __dt__Q26Bosses6CSumo1Fv(char* self, int flag) {
    *(void**)(self + 0x260) = &__vt__Q26Bosses6CSumo1;
    destroy_safe_actor_pointer(self + 0x654, 2);
    destroy_safe_actor_pointer(self + 0x648, 2);
    *(void**)(self + 0x260) = &__vt__Q26Bosses5CSumo;
    destroy_safe_actor_pointer(self + 0x5E4, 2);
    destroy_safe_actor_pointer(self + 0x580, 2);
    fn_801CF850(self, flag);
}
}
