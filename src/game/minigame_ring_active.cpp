extern "C" {
extern void* __vt__Q28MiniGame19CSubtractRingPickup;
void __dt__6CActorFv(void*);

void __dt__Q28MiniGame19CSubtractRingPickupFv(void* self) {
    *(void**)((char*)self + 0x260) = &__vt__Q28MiniGame19CSubtractRingPickup;
    __dt__6CActorFv(self);
}
}
