extern "C" {
int fn_800D01BC(void*);

static inline int get_val(char* q, bool is_null) {
    int v = 0;
    if (!is_null) v = *(int*)q;
    return v;
}

int fn_80181ECC(char* self) {
    char* sub = *(char**)(self + 0x144);
    int val = 0;
    int v4;
    bool is_null = (sub == 0);
    if (!is_null) val = *(int*)sub;
    if (val == 2) goto check_flag;
    if (get_val(sub, is_null) == 3) goto check_flag;
    if (get_val(sub, is_null) == 4) goto check_flag;
    v4 = 0;
    if (!is_null) v4 = *(int*)sub;
    if (v4 == 5) {
check_flag:
        int bit_set = 1;
        if ((*(unsigned int*)(self + 0x44) & 0x00040000) == 0)
            bit_set = 0;
        if (bit_set == 0) {
            goto ret_one;
        }
    }
    return fn_800D01BC(self);
ret_one:
    return 1;
}
}
