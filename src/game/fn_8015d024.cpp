extern "C" {
extern const char lbl_80274340[];
extern const float lbl_802754E8;
extern const float lbl_802754EC;
extern const float lbl_802754F0;
extern void* lbl_802B2EF0;

void fn_8015C578(void*, const char*);
void fn_80130264(void*, float, float);

void fn_8015D024(char* self) {
    fn_8015C578(self, lbl_80274340);
    *(float*)(self + 0x5C) = lbl_802754E8;
    void* lab = &lbl_802B2EF0;
    *(float*)(self + 0x60) = lbl_802754EC;
    *(void**)(self + 0x4C) = lab;
    fn_80130264(self, *(float*)(self + 0x5C), *(float*)(self + 0x60));
    *(float*)(self + 0x54) = *(float*)(self + 0x5C);
    *(float*)(self + 0x58) = lbl_802754F0;
}
}
