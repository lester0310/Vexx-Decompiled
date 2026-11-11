extern "C" {
void fn_800D6328(void*, int);
void fn_800D62F0(void*, int);
void fn_801993F8(void* self);
}

void fn_801993F8(void* self) {
    if (*(int*)((char*)self + 0x384c) != 0) {
        fn_800D6328(self, 0x33);
        fn_800D6328(self, 0x2f);
    } else {
        fn_800D62F0(self, 0x33);
        fn_800D62F0(self, 0x2f);
    }
}
