// Vexx (GJXP51)
extern "C" {
char* fn_80197AB0(void*);

void fn_80196A38(char* self) {
    *(int*)(self + 0x890) = 0;
    char* obj = fn_80197AB0(self);
    char* vtable = *(char**)(obj + 0x260);
    short delta = *(short*)(vtable + 0x358);
    typedef void (*VFn)(void*);
    VFn fn = *(VFn*)(vtable + 0x35c);
    fn(obj + delta);
}
}
