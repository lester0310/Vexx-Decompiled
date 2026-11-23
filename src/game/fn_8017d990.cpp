
extern "C" {
extern const float lbl_8027A70C;
int fn_80179810(char*, char*, float*);

int fn_8017D990(char* self, char* arg1, char* arg2) {
    char* p31 = self;
    char* p30 = arg2;
    float f = *(float*)(p31 + 1088) * lbl_8027A70C;
    float f_buf = f;
    int r28 = 0;
    int r29 = 0;
    if (fn_80179810(p31, arg1 + 36, &f_buf) != 0) {
        char* r9 = *(char**)(p31 + 324);
        int isNull = (r9 == 0);
        char* r11 = r9;
        int r10 = 0;
        if (!isNull) {
            r10 = *(int*)r11;
        }
        if (r10 != 6) {
            int r0 = 0;
            if (!isNull) {
                r0 = *(int*)r9;
            }
            if (r0 != 25) {
                int r0_flags = *(int*)(p30 + 56);
                int r9_flag = (r0_flags & 4) != 0;
                if (r9_flag != 0) {
                    int r9_zero = (*(int*)(p31 + 648) != 0);
                    if (r9_zero == 0) {
                        r29 = 1;
                    }
                }
            }
        }
    }
    if (r29 != 0) {
        r28 = 1;
    }
    return r28;
}
}
