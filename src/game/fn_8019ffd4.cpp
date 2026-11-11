// Vexx (GJXP51)
extern "C" {
void* __nw__FUi(unsigned int sz);
void* fn_801A0528(void* obj, void* a, void* b, void* c);

void* fn_8019FFD4(void* a, void* b, void* c) {
    void* mem = __nw__FUi(0x268);
    return fn_801A0528(mem, a, b, c);
}
}
