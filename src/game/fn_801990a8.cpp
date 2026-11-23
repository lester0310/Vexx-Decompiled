extern "C" {
extern const float lbl_802A7AB0;

int fn_801EEE18(void*);
int fn_8018F064(void*);
void fn_801EF740(void*);
void fn_8016A638(void*);
void fn_8016A490(void*, float);

void fn_801990A8(char* self, float arg) {
    char stack_pad[6];
    (void)stack_pad;
    char* sub = self + 0xf68;
    if (fn_801EEE18(sub) == 0 && fn_8018F064(self) == 0) {
        float val = lbl_802A7AB0;
        *(float*)(self + 0x35b4) = val;
        *(float*)(self + 0x36c0) = val;
        fn_801EF740(sub);
        fn_8016A638(self);
        fn_8016A490(self, arg);
    }
}
}
