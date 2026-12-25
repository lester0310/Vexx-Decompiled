// Vexx (GJXP51) - Span Area 1: fn_801b4018
// Address: 0x801B4018 - 0x801B4090 (size 0x78)
// Symbol: AdvanceStunnedMode__Q26Bosses5CSumoFf (AdvanceStunnedMode__Q26Bosses5CSumoFf)

extern "C" {
void UseStep__6CActorFi(void*, int);
void* __rf__17safe_ptrCFv(void*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, void*);

void AdvanceStunnedMode__Q26Bosses5CSumoFf(void* self) {
    UseStep__6CActorFi(self, 0);

    if (*(int*)((char*)self + 0x518) != 0) {
        *(int*)((char*)self + 0x638) = 1;
        void* dest = (char*)self + 0x558;
        void* sp_target = __rf__17safe_ptrCFv((char*)self + 0x580);
        Set__Q210CGeneralAi7CTargetFRC7vector3(dest, (char*)sp_target + 0x48);

        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0xD);
    }
}
}
