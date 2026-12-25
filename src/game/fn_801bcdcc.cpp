// Vexx (GJXP51)
extern "C" {
extern void* __vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dt__17CBaseShadowWraithFv(void*, int);

void __dt__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv(char* self, int flag) {
    *(void**)(self + 0x260) = &__vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
    destroy_safe_actor_pointer(self + 0x598, 2);
    __dt__17CBaseShadowWraithFv(self, flag);
}
}
