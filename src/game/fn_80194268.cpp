extern "C" {
int fn_80251790(void*, int);

void fn_80194268(void* actor) {
    char* self = (char*)actor;
    void* ptr = self + 0x530;
    if (!fn_80251790(ptr, 1)) {
        *(int*)(self + 0x570) = 1;
    }
    if (*(unsigned char*)(self + 0x6c) == 0) {
        return;
    }
    typedef void (*Callback)(void*, int);
    if (fn_80251790(ptr, 1) && *(int*)(self + 0x570) == 0) {
        char* vtbl = *(char**)(self + 0x260);
        short off = *(short*)(vtbl + 0x260);
        Callback cb = *(Callback*)(vtbl + 0x264);
        cb(self + off, 0xd6);
    } else {
        char* vtbl = *(char**)(self + 0x260);
        short off = *(short*)(vtbl + 0x260);
        Callback cb = *(Callback*)(vtbl + 0x264);
        cb(self + off, 0x3c);
    }
}
}

