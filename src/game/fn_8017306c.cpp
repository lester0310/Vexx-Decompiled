extern "C" {
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);

static inline void CallVirtual260(void* self, int arg) {
    char* vtable = *(char**)((char*)self + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Func)(void*, int);
    Func func = *(Func*)(vtable + 0x264);
    func((char*)self + offset, arg);
}

void LosePowerupAdvance__13CPlayerObjectFR6CActorf(void* self) {
    char* p = (char*)self;
    int arg = 1;
    if (*(int*)(p + 0x8AC) == 0) {
        CallVirtual260(self, 1);
        return;
    }

    int r9;
    switch (*(int*)(p + 0x8AC)) {
    case 1:
        r9 = 0xCE;
        break;
    case 2:
        r9 = 0xD0;
        break;
    case 3:
        r9 = 0xCF;
        break;
    default:
        r9 = 0x81;
        break;
    }

    if (*(int*)(p + 0xA3C) != r9) {
        *(int*)(p + 0xA3C) = r9;
        PlayAnyModeAnimationFrom__6CActorFi(self, r9);
    }

    if (*(int*)(p + 0xA34) != 0 || *(int*)(p + 0x84C) == 0) {
        if (*(int*)(p + 0x8AC) == 1 && *(int*)(p + 0x84C) == 0) {
            int sub = 0;
            void* p144 = *(void**)(p + 0x144);
            if (p144 != 0) {
                sub = *(int*)((char*)p144 + 4);
            }
            arg = (sub == 0x23) ? 0x1E : 0x6E;
        }
        CallVirtual260(self, arg);
    }
}
}
