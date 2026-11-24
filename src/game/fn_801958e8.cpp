extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CDBC;
extern float lbl_8027CDC0;

void fn_80196F8C(void* actor, int a, float f1, float f2);
void fn_800D5944(void* actor, int arg);
void fn_801981A4(void* actor);
void fn_80197A34(void* actor);

void fn_801958E8(char* self) {
    float rate = lbl_802A7A3C;
    fn_80196F8C(self, 1, rate, rate);

    int r4 = *(int*)(self + 0xA38);
    *(float*)(self + 0xAF8) = lbl_8027CDBC;
    if (r4 != 0) {
        fn_800D5944(self, r4);
        int val = *(int*)(self + 0xA38);
        *(int*)(self + 0xA38) = 0;
        *(int*)(self + 0xA3C) = val;
    }

    fn_801981A4(self);

    *(int*)(self + 0xA40) = 0;
    *(float*)(self + 0xA44) = lbl_8027CDC0;
    fn_80197A34(self);
}
}
