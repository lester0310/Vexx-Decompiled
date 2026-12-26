extern "C" {
extern void* __vt__23CMiniGameCameraBehavior;
extern void* __vt__15CCameraBehavior;

void fn_802546E0(void* member, int flags);
void __dt__6CActorFv(void* actor, int flags);

void __dt__23CMiniGameCameraBehaviorFv(char* self, int flags) {
    *(void**)(self + 0x260) = &__vt__23CMiniGameCameraBehavior;
    fn_802546E0(self + 0x2f8, 0);
    *(void**)(self + 0x260) = &__vt__15CCameraBehavior;
    __dt__6CActorFv(self, flags);
}
}
