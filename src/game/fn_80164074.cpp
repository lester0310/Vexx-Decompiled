// Vexx (GJXP51)
extern "C" {
void* __nw__FUi(unsigned int sz);
void* fn_801640BC(void* obj, void* a, void* b, void* c);

void* fn_80164074(void* a, void* b, void* c) {
    void* mem = __nw__FUi(0x268);
    return fn_801640BC(mem, a, b, c);
}
}
