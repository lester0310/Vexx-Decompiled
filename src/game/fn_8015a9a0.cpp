// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B2878;
void ReleaseHud__9CHudProxyFv(void*);
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dt__6CActorFv(void*, int);

void __dt__9CHudProxyFv(char* self, int flag) {
    *(void**)(self + 0x260) = &lbl_802B2878;
    ReleaseHud__9CHudProxyFv(self);
    destroy_safe_actor_pointer(self + 0x268, 2);
    __dt__6CActorFv(self, flag);
}
}
