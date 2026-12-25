extern const char lbl_802743A4[];
extern const char lbl_802743E0[];
extern const char lbl_80274420[];

extern "C" {
void* __nw__FUi(unsigned int);
void* __ct__13CScreenSpriteFi(void*, int);

static inline void VCall20(void* obj, int arg1, const char* str) {
    char* vtable = *(char**)((char*)obj + 0x4C);
    short offset = *(short*)(vtable + 0x20);
    typedef void (*Func)(void*, int, const char*);
    Func func = *(Func*)(vtable + 0x24);
    func((char*)obj + offset, arg1, str);
}

static inline void VCall08(void* obj, int arg1) {
    char* vtable = *(char**)((char*)obj + 0x4C);
    short offset = *(short*)(vtable + 0x08);
    typedef void (*Func)(void*, int);
    Func func = *(Func*)(vtable + 0x0C);
    func((char*)obj + offset, arg1);
}

void LoadTextures__12CHealthMeterFv(void* self) {
    char* p = (char*)self;
    VCall20(self, 0, lbl_802743A4);
    *(int*)(p + 0x10) = 0;

    void* mem1 = __nw__FUi(0x50);
    void* obj1 = __ct__13CScreenSpriteFi(mem1, 1);
    void* old1 = *(void**)(p + 0x98);
    if (old1 != 0) {
        VCall08(old1, 3);
    }
    *(void**)(p + 0x98) = obj1;
    *(int*)((char*)obj1 + 0x14) = 4;
    VCall20(*(void**)(p + 0x98), 0, lbl_802743E0);
    *(int*)(*(char**)(p + 0x98) + 0x10) = 0;

    void* mem2 = __nw__FUi(0x50);
    void* obj2 = __ct__13CScreenSpriteFi(mem2, 1);
    void* old2 = *(void**)(p + 0x2D8);
    if (old2 != 0) {
        VCall08(old2, 3);
    }
    *(void**)(p + 0x2D8) = obj2;
    *(int*)((char*)obj2 + 0x14) = 4;
    VCall20(*(void**)(p + 0x2D8), 0, lbl_80274420);
    *(int*)(*(char**)(p + 0x2D8) + 0x10) = 0;
}
}
