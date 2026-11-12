// NONMATCHING: 232/236 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: `game/fn_801af0f4` | 58/59 (size 232/236) | Class 4 block placement: retail tests `q`, branches to an out-of-l

extern "C" {
extern const float lbl_80281554;
extern const float lbl_80281554_alt __asm__("lbl_80281554");

float x_frand__Fff(float, float);
void* Player__6CLevelCFi(void*, int);
void fn_801CF914(void*, void*);

void fn_801AF0F4(char* self) {
    float value;
    if (*(float*)(self + 0x590) < lbl_80281554) {
        char* p = *(char**)(self + 0x588);
        char* q = *(char**)(p + 0x200);
        value = q != 0 ? *(float*)(q + 4) : lbl_80281554;

        int index = (int)value;
        index = (index - 1) % 3;
        float* ranges = (float*)(self + 0x5CC);
        float range = ranges[index];
        float r = x_frand__Fff(-range, range);
        float* bases = (float*)(self + 0x5C0);
        *(float*)(self + 0x590) = bases[index] + r;
        *(float*)(self + 0x598) = lbl_80281554_alt;

        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x3A0);
        void (*callback)(void*) = *(void (**)(void*))(vtable + 0x3A4);
        callback(self + offset);
    }

    void* level = *(void**)(self + 0x58);
    void* player = Player__6CLevelCFi(level, 0);
    fn_801CF914(self, player);
}
}
