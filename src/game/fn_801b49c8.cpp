extern "C" {
extern void* PLAYER_BROKE_FREE_CAUSE_NAME_2602;
void* Player__6CLevelCFi(void*, int);
int HandleMessage__6CActorFP6CActoriPCvPCv(void*, void*, int);

int HandleMessage__Q26Bosses6CSumo1FP6CActoriPCvPCv(void* thisPtr, void* arg2, int arg3) {
    char* p = (char*)thisPtr;
    if (arg3 == 8) {
        void* level = *(void**)(p + 0x58);
        char* player = (char*)Player__6CLevelCFi(level, 0);
        void* val = PLAYER_BROKE_FREE_CAUSE_NAME_2602;
        *(int*)(player + 0xA5C) = 0x7FFFFFFF;
        typedef int (*VFn4)(void*, int, void*, void*);
        char* vt = *(char**)(p + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(p + *(short*)(vt + 0x68), 6, thisPtr, val);

        char* vtable = *(char**)(p + 0x260);
        typedef int (*VFunc2)(void*);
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
        typedef int (*VFunc3)(void*, int);
        VFunc3 vfunc3 = *(VFunc3*)(vtable + 0x264);
        vfunc3(p + offset3, 0xD);
    } else {
        return HandleMessage__6CActorFP6CActoriPCvPCv(thisPtr, arg2, arg3);
    }
    return 0;
}
}
