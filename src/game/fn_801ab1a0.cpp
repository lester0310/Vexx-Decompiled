// Vexx (GJXP51)
extern "C" {
void* __nw__FUi(unsigned int sz);
void* fn_801AB1E8(void* obj, void* a, void* b, void* c);

void* fn_801AB1A0(void* a, void* b, void* c) {
    void* mem = __nw__FUi(0x290);
    return fn_801AB1E8(mem, a, b, c);
}
}
