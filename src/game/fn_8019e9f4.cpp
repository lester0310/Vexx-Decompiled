
extern "C" {
extern const float lbl_8027D920;
extern const float lbl_8027D924;

int fn_8019E9F4(void* self) {
    char* actor = (char*)self;
    int cond = 0;
    if (*(float*)(actor + 0x298) > lbl_8027D920) {
        cond = 1;
    } else {
        char* r9 = *(char**)(actor + 0x358);
        char* r3 = *(char**)(r9 + 0x200);
        int r0 = 0;
        if (r3 == 0) r0 = 1;
        else if (*(float*)(r3 + 4) <= lbl_8027D924) r0 = 1;
        if (r0 != 0) cond = 1;
    }
    return cond;
}
}
