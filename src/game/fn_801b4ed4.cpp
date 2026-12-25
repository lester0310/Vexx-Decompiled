// Vexx (GJXP51) - Span Area 1: fn_801b4ed4
// Address: 0x801B4ED4 - 0x801B4F4C (size 0x78)
// Symbol: AdvancePunchMode__Q26Bosses6CSumo1Ff (AdvancePunchMode__Q26Bosses6CSumo1Ff)

extern "C" {
void AdvancePunchMode__Q26Bosses6CSumo1Ff(char* self, float delta) {
    float value = *(float*)(self + 0x66C) + delta;
    *(float*)(self + 0x66C) = value;

    if (value > *(float*)(self + 0x670)) {
        char* physics = *(char**)(self + 0x144);
        bool hasPhysics = (physics != 0);
        if (hasPhysics) {
            *(int*)(physics + 0x24) = 0;
        }

        char* vtable = *(char**)(self + 0x260);
        short thisOffset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *(Callback*)(vtable + 0x264);
        callback(self + thisOffset, 28);
    }
}
}
