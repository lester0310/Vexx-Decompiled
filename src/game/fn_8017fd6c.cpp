extern "C" {
int fn_80178218(void*);

int fn_8017FD6C(char* self) {
    int r30 = *(int*)(self + 0x83c);
    if (r30 == 0x6c && *(int*)(self + 0x84c) == 0) {
        bool r29 = false;
        if (fn_80178218(self) != 0) {
            r29 = true;
        } else {
            char* sub = *(char**)(self + 0x144);
            int found = 0;
            int v = 0;
            char* s = sub;
            bool is_null = (sub == 0);
            if (!is_null) {
                v = *(int*)s;
            }
            if (v == 0x3f) {
                found = 1;
            } else {
                int v2 = 0;
                if (!is_null) {
                    v2 = *(int*)sub;
                }
                if (v2 == 0x40) {
                    found = 1;
                }
            }
            if (found != 0) {
                r29 = true;
            }
        }
        if (!r29) {
            r30 = 0xbd;
        }
    }
    return r30;
}
}
