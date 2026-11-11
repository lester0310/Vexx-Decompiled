// Vexx (GJXP51)
extern "C" {
void* __nw__FUi(unsigned int sz);
void* fn_8019EF88(void* obj);

void* fn_8019FFAC(void) {
    void* mem = __nw__FUi(0x410);
    return fn_8019EF88(mem);
}
}
