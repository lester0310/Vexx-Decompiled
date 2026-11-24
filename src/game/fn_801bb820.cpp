extern "C" {
extern float lbl_80282A9C;
extern const float lbl_80282AA0;
extern void* lbl_802A7C9C;

void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
void* __rf__17safe_ptrCFv(void* sp);
void fn_800CB864(void* actor, int a, int b, float hp);
void* Player__6CLevelCFi(void* level, int index);
void fn_801CE478(void* self, void* player);
void fn_801C88B8(void* self, void* a1, void* a2, void* a3);

static inline int HasFlag8(const char* p) {
    int f = 1;
    if ((*(const unsigned int*)(p + 0x34) & 8) == 0)
        f = 0;
    return f;
}

void fn_801BB820(char* self, char* a1, void* a2, void* a3) {
    volatile char pad[4];
    char* sp = self + 0x588;
    char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(sp);
    if (*(unsigned char*)(self + 0x595) != 0) {
        if (*(void**)(sp + 8) == a1) {
            unsigned int* p610 = (unsigned int*)(target + 0x610);
            if (p610[2] <= p610[1]) {
                char* ref = (char*)__rf__17safe_ptrCFv(sp);
                char* p200 = *(char**)(ref + 0x200);
                float curHp;
                if (p200 != 0) {
                    curHp = *(float*)(p200 + 4);
                } else {
                    curHp = lbl_80282A9C;
                }
                float newHp = curHp - lbl_80282AA0;
                char* t2 = (char*)__cl__Ct8safe_ptr1Z6CActor(self + 0x588);
                if (newHp == lbl_80282A9C) {
                    *(unsigned char*)(t2 + 0x3AD) = 1;
                } else {
                    typedef void (*VFn)(void*, int);
                    char* vt = *(char**)(t2 + 0x260);
                    ((VFn)*(void**)(vt + 0x264))(t2 + *(short*)(vt + 0x260), 24);
                }
                fn_800CB864(t2, 1, 1, newHp);
            }
        }
    } else if (HasFlag8(a1) != 0) {
        typedef void (*VFn4)(void*, int, void*, void*);
        char* vt = *(char**)(self + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 6, self, lbl_802A7C9C);
        void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        fn_801CE478(self, player);
    }
    fn_801C88B8(self, a1, a2, a3);
}
}
