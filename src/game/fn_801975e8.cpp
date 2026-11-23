extern "C" {
extern const float lbl_8027CEB0;
int fn_8019826C(void*);

void fn_801975E8(void* player, float step) {
    char pad[5];
    (void)pad;
    char* p = (char*)player;
    if (*(int*)(p + 0xd30) == 0 && fn_8019826C(p) != 0) {
        float z = lbl_8027CEB0;
        *(float*)(p + 0xae0) = *(float*)(p + 0xae0) + *(float*)(p + 0x518);
        *(float*)(p + 0xadc) = z;
    } else {
        float val = *(float*)(p + 0xadc) + step;
        *(float*)(p + 0xadc) = val;
        if (val > *(float*)(p + 0x514)) {
            float sub = *(float*)(p + 0xae0) - *(float*)(p + 0x51c);
            *(float*)(p + 0xae0) = sub;
            float z = lbl_8027CEB0;
            float clamped = z;
            if (sub >= z) clamped = sub;
            *(float*)(p + 0xae0) = clamped;
            *(float*)(p + 0xadc) = z;
        }
    }
}
}
