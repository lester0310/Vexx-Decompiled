extern "C" {
extern const float lbl_8027A654; // 3.0f
extern const float lbl_8027A658; // 0.0f

int GroundClearanceToGlide__13CPlayerObjectFv(void*);
void fn_801979FC(void*);

void Fall__13CPlayerObjectFi(char* self, int arg1)
{
    int* p144 = *(int**)(self + 0x144);
    int mode = 0;
    if (p144 != 0) {
        mode = *p144;
    }

    if (mode == 0x1e) {
        return;
    }

    int b = 0;
    if (*(int*)(self + 0x8ac) == 1 && GroundClearanceToGlide__13CPlayerObjectFv(self) != 0) {
        b = 1;
    }

    if (arg1 == 0) {
        float f13 = lbl_8027A654;
        const float* pf0 = &lbl_8027A658;
        char* level = *(char**)(self + 0x58);
        *(float*)(self + 0xb00) = f13;
        *(float*)(self + 0xafc) = *pf0;
        *(int*)(self + 0xb04) = *(int*)(level + 0x188);
    }

    if (b != 0) {
        fn_801979FC(self);
        return;
    }

    int nextMode = 0x1e;
    bool d30 = *(int*)(self + 0xd30) != 0;
    if (d30) {
        nextMode = 0xb;
    } else if (mode == 0x1f) {
        nextMode = 0x20;
    }

    char* vtab = *(char**)(self + 0x260);
    short offset = *(short*)(vtab + 0x260);
    void (*fn)(void*, int) = *(void (**)(void*, int))(vtab + 0x264);
    fn(self + offset, nextMode);
}
}
