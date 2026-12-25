// Vexx (GJXP51)
extern "C" {
extern void* lbl_802C0038;
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dt__17CBaseShadowWraithFv(void*, int);

void __dt__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv(char* self, int flag) {
    *(void**)(self + 0x260) = &lbl_802C0038;
    destroy_safe_actor_pointer(self + 0x598, 2);
    __dt__17CBaseShadowWraithFv(self, flag);
}
}
