// Vexx (GJXP51) - Span Area 1: fn_80196F8C
// Address: 0x80196F8C - 0x80197030 (size 0xA4)
// Symbol: fn_80196F8C (fn_80196F8C)

extern "C" {
void fn_800C2D8C(void *self);

void fn_80196F8C(void *self, int enabled, float first, float second) {
    void *container;
    void *vector;

    fn_800C2D8C(self);

    if (enabled != 0) {
        container = *(void **)((char *)self + 0x20C);
        vector = container != 0 ? *(void **)((char *)container + 0x8) : 0;
        *(float *)((char *)vector + 0x8) = first;

        container = *(void **)((char *)self + 0x20C);
        vector = container != 0 ? *(void **)((char *)container + 0x8) : 0;
        *(float *)((char *)vector + 0xC) = second;

        container = *(void **)((char *)self + 0x20C);
        vector = container != 0 ? *(void **)((char *)container + 0x8) : 0;
        *(float *)((char *)vector + 0x10) = first;
    }
}
}
