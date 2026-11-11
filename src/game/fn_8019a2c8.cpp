// Vexx (GJXP51)
extern "C" {
void* __nw__FUi(unsigned int sz);
void* fn_8019A310(void* obj, void* a, void* b, void* c);

void* fn_8019A2C8(void* a, void* b, void* c) {
    void* mem = __nw__FUi(0x268);
    return fn_8019A310(mem, a, b, c);
}
}
