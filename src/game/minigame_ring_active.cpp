extern "C" {
extern void* lbl_802B7030;
void __dt__6CActorFv(void*);

void __dt__Q28MiniGame19CSubtractRingPickupFv(void* self) {
    *(void**)((char*)self + 0x260) = &lbl_802B7030;
    __dt__6CActorFv(self);
}
}
