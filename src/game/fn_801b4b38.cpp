
extern "C" {
extern void* lbl_802A7BF0[];
extern const float lbl_80281EF4;

void* __rf__17safe_ptrCFv(void* sp);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
void ResetTargets__10CGeneralAiFv(void* self);
void SetCollides__6CActorFi(void* self, int collides);
void* Player__6CLevelCFi(void* level, int index);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int setting);

static inline bool HasSafePtr(const char* sp) {
    return *(const int*)(sp + 8) != 0;
}

void fn_801B4B38(char* self) {
    char* sp = self + 0x648;
    if (HasSafePtr(sp)) {
        char* target = (char*)__rf__17safe_ptrCFv(sp);
        struct VEntry {
            short delta;
            short pad;
            void (*fn)(void*, int, void*, void*);
        };
        VEntry* entry = (VEntry*)(*(char**)(target + 0x260) + 0x68);
        char* adj = target + entry->delta;
        void* arg2 = __cl__Ct8safe_ptr1Z6CActor(sp);
        entry->fn(adj, 6, arg2, lbl_802A7BF0[*(int*)(self + 0x5D4)]);
    }

    ResetTargets__10CGeneralAiFv(self);
    SetCollides__6CActorFi(self, 0);

    float z = lbl_80281EF4;
    *(float*)(self + 0x450) = z;
    *(float*)(self + 0x454) = z;
    *(int*)(self + 0x5D4) += 1;
    *(unsigned int*)(self + 0x224) |= 8;

    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(player, 0x2000);
}
}
