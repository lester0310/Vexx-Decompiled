extern "C" {
extern void* lbl_802B7030;
void* __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);

void* __ct__Q28MiniGame19CSubtractRingPickupFPCcPCcPCc(void* self, const char* a, const char* b, const char* c) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)((char*)self + 0x260) = &lbl_802B7030;
    return self;
}
}
