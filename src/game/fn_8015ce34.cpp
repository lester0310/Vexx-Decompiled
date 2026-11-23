
extern "C" {
extern char lbl_802742DC;
extern const float lbl_802754D0;
extern const float lbl_802754D4;
extern const float lbl_802754D8;
extern char lbl_802B2FB0;
void fn_8015C578(void* self, void* arg);
void fn_80130264(void* self, float a, float b);

struct Struct5C {
    float x, y;
};

void* fn_8015CE34(char* self) {
    fn_8015C578(self, &lbl_802742DC);
    *(void**)(self + 0x4c) = &lbl_802B2FB0;
    Struct5C* s = (Struct5C*)(self + 0x5c);
    s->x = lbl_802754D0;
    s->y = lbl_802754D4;
    fn_80130264(self, s->x, s->y);
    *(float*)(self + 0x54) = s->x;
    *(float*)(self + 0x58) = lbl_802754D8;
    return self;
}
}
