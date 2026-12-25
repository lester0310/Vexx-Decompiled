extern "C" {
struct Arr { float v[3]; };
extern const float lbl_80281554;

float x_frand__Fff(float, float);
void* Player__6CLevelCFi(void*, int);
void SetTargets__10CGeneralAiFP6CActor(void*, void*);

void EnterAttackMode__Q26Bosses10CMummyBallFv(char* self) {
    float value;
    float tmp;
    if (*(float*)(self + 0x590) < lbl_80281554) {
        char* p = *(char**)(self + 0x588);
        char* q = *(char**)(p + 0x200);
        if (q != 0) { tmp = *(float*)(q + 4); value = tmp; } else { value = lbl_80281554; }

        int index = (int)value;
        index -= 1;
        index %= 3;
        float range = ((Arr*)(self + 0x5CC))->v[index];
        float r = x_frand__Fff(-range, range);
        *(float*)(self + 0x590) = ((Arr*)(self + 0x5C0))->v[index] + r;
        tmp = lbl_80281554;
        *(float*)(self + 0x598) = tmp;

        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x3A0);
        void (*callback)(void*) = *(void (**)(void*))(vtable + 0x3A4);
        callback(self + offset);
    }

    void* level = *(void**)(self + 0x58);
    void* player = Player__6CLevelCFi(level, 0);
    SetTargets__10CGeneralAiFP6CActor(self, player);
}
}
