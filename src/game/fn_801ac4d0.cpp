// NONMATCHING: 172/176 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: ## fn_801ac4d0 — BLOCKED (class 3)

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_80280FF0;
extern const float lbl_80280FF4;

void fn_801154F4(void*);
void fn_80011B20(void*, int);
void fn_80124704(void*, void*, float, float);

void fn_801AC4D0(void* selfv) {
    char* self = (char*)selfv;
    fn_801154F4(self);
    int v = *(int*)(self + 0x430);
    if (v == 0) {
        fn_80011B20(0, 0);
        char* game = (char*)_g_JinxedGame;
        if (*(int*)(game + 0x118) != 0) {
            unsigned char c[4];
            c[3] = 0xff;
            c[0] = 0xff;
            c[2] = 0;
            c[1] = 0;
            unsigned int color = *(unsigned int*)c;
            unsigned int vec[3];
            vec[0] = *(unsigned int*)(self + 0x54c);
            vec[1] = *(unsigned int*)(self + 0x550);
            vec[2] = *(unsigned int*)(self + 0x554);
            fn_80124704(vec, &color, lbl_80280FF0, lbl_80280FF4);
        }
    }
}
}
