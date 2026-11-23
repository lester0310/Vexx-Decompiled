extern "C" {
extern void* lbl_802A7C20;
void* Player__6CLevelCFi(void*, int);
int fn_800D3F30(void*);

int fn_801B49C8(void* thisPtr, void* arg2, int arg3) {
    char* p = (char*)thisPtr;
    if (arg3 == 8) {
        void* level = *(void**)(p + 0x58);
        char* player = (char*)Player__6CLevelCFi(level, 0);
        void* val = lbl_802A7C20;
        *(int*)(player + 0xA5C) = 0x7FFFFFFF;

        struct VMethod1 {
            short delta;
            short dummy;
            void (*fn)(void*, int, void*, void*);
        };
        char* vtable = *(char**)(p + 0x260);
        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
        short offset1 = m1->delta;
        char* target1 = p + offset1;
        m1->fn(target1, 6, p, val);

        vtable = *(char**)(p + 0x260);
        typedef void (*VFunc2)(void*);
        VFunc2 vfunc2 = *(VFunc2*)(vtable + 0x3A4);
        short offset2 = *(short*)(vtable + 0x3A0);
        vfunc2(p + offset2);

        char* target = *(char**)(p + 0x144);
        *(int*)(p + 0x640) = 0;
        *(int*)(p + 0x638) = 0;
        *(int*)(p + 0x634) = 0;
        bool hasTarget = target != 0;
        if (hasTarget) {
            *(int*)(target + 0x24) = 0;
        }

        vtable = *(char**)(p + 0x260);
        short offset3 = *(short*)(vtable + 0x260);
        typedef void (*VFunc3)(void*, int);
        VFunc3 vfunc3 = *(VFunc3*)(vtable + 0x264);
        vfunc3(p + offset3, 0xD);
    } else {
        return fn_800D3F30(thisPtr);
    }
    return 0;
}
}
