// Vexx (GJXP51) - Span Area 1: fn_801931fc
// Address: 0x801931FC - 0x80193270 (size 0x74)
// Symbol: DeleteWallClimbers__13CPlayerObjectFv (DeleteWallClimbers__13CPlayerObjectFv)

extern "C" {
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __builtin_delete(void*);

void DeleteWallClimbers__13CPlayerObjectFv(char* self) {
    char* obj1 = *(char**)(self + 0x9B4);
    if (obj1 != 0) {
        destroy_safe_actor_pointer(obj1 + 0x28, 2);
        __builtin_delete(obj1);
    }
    char* obj2 = *(char**)(self + 0x9B8);
    *(char**)(self + 0x9B4) = 0;
    if (obj2 != 0) {
        destroy_safe_actor_pointer(obj2 + 0x28, 2);
        __builtin_delete(obj2);
    }
    *(char**)(self + 0x9B8) = 0;
}
}
