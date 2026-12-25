// Vexx (GJXP51) - Span Area 1: fn_801b4944
// Address: 0x801B4944 - 0x801B49C8 (size 0x84)
// Symbol: fn_801B4944 (fn_801B4944)

extern "C" {
void Update__Q26Bosses5CSumoFf(void*);
void* Player__6CLevelCFi(void*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

struct VMethod {
    short delta;
    short dummy;
    int (*fn)(void*, int);
};

void fn_801B4944(void* self) {
    Update__Q26Bosses5CSumoFf(self);
    if (*(int*)((char*)self + 0x624) != 0) {
        char* vtable = *(char**)((char*)self + 0x260);
        int arg = 0;
        char* phys = *(char**)((char*)self + 0x144);
        VMethod* m = (VMethod*)(vtable + 0x6B0);
        short offset = m->delta;
        char* target = (char*)self + offset;
        if (phys != 0) {
            arg = *(int*)phys;
        }
        if (m->fn(target, arg) == 0) {
            void* level = *(void**)((char*)self + 0x58);
            void* player = Player__6CLevelCFi(level, 0);
            AddPublicSetting__6CActorFQ26CActor17PublicSettingType(player, 0x2000);
        }
    }
}
}
