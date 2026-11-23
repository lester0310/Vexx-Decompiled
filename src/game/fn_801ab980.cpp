extern "C" {
extern const float lbl_80280F64;
extern const float lbl_80280F68;
extern const float lbl_80280F6C;
extern const float lbl_80280F70;

void* fn_801ACA04(void*);

void fn_801AB980(char* self) {
    float f12 = *(float*)(self + 0x798);
    float f0;
    if (f12 > lbl_80280F64) {
        f0 = (f12 - lbl_80280F64) * lbl_80280F68;
    } else if (f12 < lbl_80280F6C) {
        f0 = (f12 + lbl_80280F64) * lbl_80280F68;
    } else {
        f0 = lbl_80280F70;
    }
    *(float*)(self + 0x798) = f0;

    f12 = *(float*)(self + 0x79C);
    if (f12 > lbl_80280F64) {
        f0 = (f12 - lbl_80280F64) * lbl_80280F68;
    } else if (f12 < lbl_80280F6C) {
        f0 = (f12 + lbl_80280F64) * lbl_80280F68;
    } else {
        f0 = lbl_80280F70;
    }
    *(float*)(self + 0x79C) = f0;

    int cond = 0;
    if (*(int*)(self + 0x6B8) <= 0 || (*(int*)(self + 0x5C4) & 0x20) == 0) {
        cond = 1;
    }

    if (cond != 0 && fn_801ACA04(self) != 0) {
        *(float*)((char*)fn_801ACA04(self) + 0x2EC) = *(float*)(self + 0x798);
        *(float*)((char*)fn_801ACA04(self) + 0x2F0) = *(float*)(self + 0x79C);
    }
}
}
