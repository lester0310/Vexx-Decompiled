
extern "C" {
extern const float lbl_8027D928;
extern const float lbl_8027D92C;

int fn_8019EA50(void* self) {
    char* actor = (char*)self;
    int ret = 0;
    int cond = 0;
    if (*(float*)(actor + 0x298) > lbl_8027D928) {
        cond = 1;
    } else {
        char* r9 = *(char**)(actor + 0x358);
        char* r11 = *(char**)(r9 + 0x200);
        int r0 = 0;
        if (r11 == 0) r0 = 1;
        else if (*(float*)(r11 + 4) <= lbl_8027D92C) r0 = 1;
        if (r0 != 0) cond = 1;
    }
    if (cond != 0) {
        if (*(int*)(actor + 0x2a4) <= 2) ret = 1;
    }
    return ret;
}
}
