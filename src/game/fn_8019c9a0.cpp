// Vexx (GJXP51) - Span Area 1: fn_8019c9a0
// Address: 0x8019C9A0 - 0x8019C9F8 (size 0x58)
// Symbol: fn_8019C9A0 (fn_8019C9A0)



extern "C" {
void *__nw__FUi(unsigned int size);
void *fn_8019C3C8(void *storage, void *level);
void *fn_8019D450(void *object);

void *fn_8019C9A0(void *object) {
    void *storage = __nw__FUi(0x14);
    void *data = fn_8019C3C8(storage,
                             *(void **)((char *)object + 0x58));
    *(void **)((char *)object + 0x384) = data;

    void *inner = *(void **)((char *)data + 8);
    void *record = *(void **)inner;
    *(float *)((char *)object + 0x380) =
        *(float *)((char *)record + 0x4C);

    return fn_8019D450(object);
}
}
