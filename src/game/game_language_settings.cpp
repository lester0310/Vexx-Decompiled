// Vexx (GJXP51) - game_language_settings
// Address: 0x80123B10 - 0x80124038, 6 functions.

extern "C" {
extern void fn_80231544(void*);
extern const float lbl_8026E67C;
extern const float lbl_8026E680;
extern const float lbl_8026E684;
extern const float lbl_8026E688;
extern const float lbl_8026E68C;
extern const float lbl_8026E690;
extern const float lbl_8026E694;
extern const float lbl_8026E698;

// 0x80123B10 (256 bytes): fn_80123B10 — initialize default fields and call
// fn_80231544 on subobject at self+0x44.
void* fn_80123B10(void* self) {
    float one = lbl_8026E67C;
    float k1000 = lbl_8026E680;
    int* ip = (int*)self;
    float* fp = (float*)self;
    fp[15] = k1000;
    ip[0] = 1;
    ip[1] = 1;
    ip[2] = 1;
    ip[3] = 1;
    ip[4] = 1;
    ip[5] = 1;
    ip[6] = 1;
    ip[7] = 1;
    ip[8] = 1;
    ip[9] = 0;
    ip[10] = 0;
    ip[11] = 0;
    ip[12] = 0;
    ip[13] = 0;
    fp[14] = one;
    fp[16] = one;
    float* sub = fp + 17;
    sub[0] = one;
    sub[1] = one;
    sub[2] = one;
    fn_80231544(sub);
    ip[20] = 0;
    fp[21] = lbl_8026E684;
    fp[22] = lbl_8026E688;
    fp[23] = lbl_8026E68C;
    fp[24] = lbl_8026E690;
    fp[25] = lbl_8026E694;
    fp[26] = lbl_8026E690;
    fp[27] = lbl_8026E694;
    fp[28] = lbl_8026E698;
    fp[29] = one;
    return self;
}
extern const float lbl_8026E6E4;
extern const float lbl_8026E6E8;
extern const float lbl_8026E6EC;
extern const float lbl_8026E6F0;
extern const float lbl_8026E6F4;
extern const float lbl_8026E6F8;
extern const float lbl_8026E6FC;
extern const float lbl_8026E700;
extern char lbl_8030A828[];
extern char lbl_8030A850[];
extern char lbl_8030A884[];
extern char lbl_8030A8A0[];
extern char lbl_8030A8B0[];
extern char lbl_8030A8BC[];
extern char lbl_8030A908[];
extern char lbl_8030A930[];
extern char lbl_8030A938[];
extern char lbl_8030A96C[];
extern char lbl_8030A974[];
extern int lbl_8030A980;
extern char lbl_8030A984[];
extern char lbl_8030A998[];
extern char lbl_8030A9B4[];
extern char lbl_8030A9D4[];
extern char lbl_8030A9E8[];
extern int lbl_8030AA00;
extern char lbl_8030AA04[];
extern char lbl_8030AA38[];
extern char lbl_8030AAB0[];
extern void fn_80123F84(void*);
extern void fn_80123FA0(void*);
extern int fn_80123FC0(void*);

// 0x80123C10 (884 bytes): fn_80123C10 — static initializer for global config/debug objects.
void fn_80123C10(int init_p, int prio) {
    if (prio != 0xFFFF || init_p == 0) {
        return;
    }
    *(int*)(lbl_8030A828 + 0x00) = 0;
    *(int*)(lbl_8030A828 + 0x04) = 0;
    *(int*)(lbl_8030A828 + 0x08) = 1;
    *(int*)(lbl_8030A828 + 0x0c) = 1;
    *(int*)(lbl_8030A828 + 0x10) = 1;
    *(int*)(lbl_8030A828 + 0x14) = 0;
    *(int*)(lbl_8030A828 + 0x18) = 0;
    *(int*)(lbl_8030A828 + 0x1c) = 0;
    *(int*)(lbl_8030A828 + 0x20) = 0;
    *(float*)(lbl_8030A828 + 0x24) = lbl_8026E6E4;

    *(int*)(lbl_8030A850 + 0x00) = 0;
    *(int*)(lbl_8030A850 + 0x04) = 0;
    *(int*)(lbl_8030A850 + 0x08) = 1;
    *(int*)(lbl_8030A850 + 0x0c) = 1;
    *(int*)(lbl_8030A850 + 0x18) = 0;
    *(int*)(lbl_8030A850 + 0x1c) = 0;
    *(int*)(lbl_8030A850 + 0x20) = 0;
    *(int*)(lbl_8030A850 + 0x10) = 1;
    *(int*)(lbl_8030A850 + 0x24) = 0;
    *(int*)(lbl_8030A850 + 0x28) = 0;
    *(int*)(lbl_8030A850 + 0x14) = 0;
    *(float*)(lbl_8030A850 + 0x2c) = lbl_8026E6E8;
    *(float*)(lbl_8030A850 + 0x30) = lbl_8026E6E4;

    *(int*)(lbl_8030A884 + 0x00) = 0;
    *(int*)(lbl_8030A884 + 0x04) = 0;
    *(int*)(lbl_8030A884 + 0x08) = 0;
    *(int*)(lbl_8030A884 + 0x0c) = 0;
    *(int*)(lbl_8030A884 + 0x10) = 0;
    *(int*)(lbl_8030A884 + 0x14) = 10;
    *(float*)(lbl_8030A884 + 0x18) = lbl_8026E6EC;

    *(float*)(lbl_8030A8A0 + 0x00) = lbl_8026E6F0;
    *(float*)(lbl_8030A8A0 + 0x04) = lbl_8026E6F0;
    *(float*)(lbl_8030A8A0 + 0x08) = lbl_8026E6F0;

    *(int*)(lbl_8030A8B0 + 0x00) = 0;
    *(float*)(lbl_8030A8B0 + 0x04) = lbl_8026E6F0;
    *(int*)(lbl_8030A8B0 + 0x08) = 0;

    *(int*)(lbl_8030A8BC + 0x00) = 1;
    *(int*)(lbl_8030A8BC + 0x04) = 1;
    *(int*)(lbl_8030A8BC + 0x08) = 1;
    *(int*)(lbl_8030A8BC + 0x0c) = 1;
    *(int*)(lbl_8030A8BC + 0x10) = 1;
    *(int*)(lbl_8030A8BC + 0x14) = 1;
    *(int*)(lbl_8030A8BC + 0x18) = 0;
    *(int*)(lbl_8030A8BC + 0x1c) = 0;
    *(int*)(lbl_8030A8BC + 0x20) = 1;
    *(int*)(lbl_8030A8BC + 0x24) = 1;
    *(int*)(lbl_8030A8BC + 0x28) = 1;
    *(int*)(lbl_8030A8BC + 0x2c) = 0;
    *(float*)(lbl_8030A8BC + 0x30) = lbl_8026E6F0;
    *(float*)(lbl_8030A8BC + 0x34) = lbl_8026E6F4;
    *(int*)(lbl_8030A8BC + 0x38) = 0;
    *(float*)(lbl_8030A8BC + 0x3c) = lbl_8026E6F8;
    *(int*)(lbl_8030A8BC + 0x40) = 1;
    *(int*)(lbl_8030A8BC + 0x44) = 0;
    *(int*)(lbl_8030A8BC + 0x48) = 0;

    *(int*)(lbl_8030A908 + 0x00) = 0;
    *(int*)(lbl_8030A908 + 0x14) = 0;
    *(int*)(lbl_8030A908 + 0x18) = 0;
    *(int*)(lbl_8030A908 + 0x04) = 0;
    *(int*)(lbl_8030A908 + 0x08) = 0;
    *(int*)(lbl_8030A908 + 0x0c) = 0;
    *(float*)(lbl_8030A908 + 0x1c) = lbl_8026E6E8;
    *(int*)(lbl_8030A908 + 0x10) = 1;
    *(int*)(lbl_8030A908 + 0x24) = 0;
    *(int*)(lbl_8030A908 + 0x20) = 0;

    *(int*)(lbl_8030A930 + 0x00) = 0;
    *(int*)(lbl_8030A930 + 0x04) = 0;

    *(int*)(lbl_8030A938 + 0x00) = 0;
    *(int*)(lbl_8030A938 + 0x04) = 0;
    *(int*)(lbl_8030A938 + 0x08) = 0;
    *(int*)(lbl_8030A938 + 0x0c) = 0;
    *(int*)(lbl_8030A938 + 0x10) = 0;
    *(int*)(lbl_8030A938 + 0x14) = 0;
    *(int*)(lbl_8030A938 + 0x18) = 0;
    *(int*)(lbl_8030A938 + 0x1c) = 0;
    *(int*)(lbl_8030A938 + 0x20) = 0;
    *(float*)(lbl_8030A938 + 0x24) = lbl_8026E6FC;
    *(float*)(lbl_8030A938 + 0x28) = lbl_8026E6FC;
    *(int*)(lbl_8030A938 + 0x2c) = 0;
    *(int*)(lbl_8030A938 + 0x30) = 0;

    *(int*)(lbl_8030A96C + 0x00) = 0;
    *(int*)(lbl_8030A96C + 0x04) = 0;

    *(int*)(lbl_8030A974 + 0x00) = 0;
    *(int*)(lbl_8030A974 + 0x04) = 1;
    *(float*)(lbl_8030A974 + 0x08) = lbl_8026E700;

    lbl_8030A980 = 0;

    *(int*)(lbl_8030A984 + 0x00) = 0;
    *(int*)(lbl_8030A984 + 0x04) = 4;
    *(int*)(lbl_8030A984 + 0x08) = 32;
    *(int*)(lbl_8030A984 + 0x0c) = 1;
    *(int*)(lbl_8030A984 + 0x10) = 0;

    *(int*)(lbl_8030A998 + 0x00) = 0;
    *(int*)(lbl_8030A998 + 0x04) = 0;
    *(float*)(lbl_8030A998 + 0x08) = lbl_8026E6EC;
    *(int*)(lbl_8030A998 + 0x0c) = 0;
    *(int*)(lbl_8030A998 + 0x10) = 0;
    *(int*)(lbl_8030A998 + 0x14) = 0;
    *(int*)(lbl_8030A998 + 0x18) = 0;

    *(int*)(lbl_8030A9B4 + 0x00) = 0;
    *(int*)(lbl_8030A9B4 + 0x04) = 0;
    *(int*)(lbl_8030A9B4 + 0x08) = 0;
    {
        char* col = lbl_8030A9B4 + 0x0c;
        col[2] = (char)-0x56;
        col[3] = (char)-1;
        col[0] = (char)-0x6a;
        col[1] = (char)-0x24;
    }
    *(int*)(lbl_8030A9B4 + 0x10) = 0;
    *(int*)(lbl_8030A9B4 + 0x14) = 0;
    *(int*)(lbl_8030A9B4 + 0x18) = 0;
    *(int*)(lbl_8030A9B4 + 0x1c) = 0;

    fn_80123F84(lbl_8030A9D4);
    fn_80123FA0(lbl_8030A9E8);

    lbl_8030AA00 = 0;

    *(int*)(lbl_8030AA04 + 0x00) = 0;
    *(int*)(lbl_8030AA04 + 0x04) = 0;
    *(int*)(lbl_8030AA04 + 0x08) = 0;
    *(int*)(lbl_8030AA04 + 0x0c) = 0;
    *(int*)(lbl_8030AA04 + 0x10) = -1;
    *(int*)(lbl_8030AA04 + 0x14) = -1;
    *(int*)(lbl_8030AA04 + 0x18) = 0;
    *(float*)(lbl_8030AA04 + 0x1c) = lbl_8026E6F0;
    *(float*)(lbl_8030AA04 + 0x20) = lbl_8026E6E8;
    *(float*)(lbl_8030AA04 + 0x24) = lbl_8026E6E8;
    *(int*)(lbl_8030AA04 + 0x28) = -1;
    *(int*)(lbl_8030AA04 + 0x2c) = -1;
    *(int*)(lbl_8030AA04 + 0x30) = 1;

    fn_80123B10(lbl_8030AA38);

    *(int*)(lbl_8030AAB0 + 0x00) = 0;
    *(int*)(lbl_8030AAB0 + 0x04) = 1;
    *(int*)(lbl_8030AAB0 + 0x08) = 0;
    fn_80123FC0(lbl_8030AAB0);
}

// 0x80123F84 (28 bytes): fn_80123F84
void fn_80123F84(void* self) {
    volatile int* f = (volatile int*)self;
    f[4] = 0;
    f[0] = 0;
    f[1] = 0;
    f[2] = 0;
    f[3] = 0;
}

// 0x80123FA0 (32 bytes): fn_80123FA0
void fn_80123FA0(void* self) {
    volatile int* field0 = (volatile int*)self;
    field0[5] = 0;
    field0[0] = 0;
    field0[1] = 0;
    field0[2] = 0;
    field0[3] = 0;
    field0[4] = 0;
}
extern void* lbl_802A64C0[];

// 0x80123FC0 (76 bytes): fn_80123FC0 — type setter: for an index in [0, 7]
// that differs from the current value (self[2]), store the new index and point
// self[0] at the matching lbl_802A64C0 table entry; returns 1 on change.
int fn_80123FC0(void* self) {
    unsigned int idx = ((unsigned int*)self)[1];
    int result = 0;
    if (idx <= 7u) {
        result = 1;
        if (idx == ((unsigned int*)self)[2]) {
            result = 0;
        }
        if (result != 0) {
            ((unsigned int*)self)[2] = idx;
            ((void**)self)[0] = lbl_802A64C0[idx];
        }
    }
    return result;
}

// 0x8012400C (44 bytes): fn_8012400C — wrapper: fn_80123C10(1, 0xFFFF).
void fn_8012400C() {
    fn_80123C10(1, 0xFFFF);
}
}
