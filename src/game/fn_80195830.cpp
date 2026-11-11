
extern "C" {
extern const float lbl_8027CDB8;
void fn_800CBBA0(void*, float);

void fn_80195830(void* self) {
    char* p = *(char**)((char*)self + 0x144);
    bool b = (p != 0);
    if (b) {
        *(int*)(p + 0x24) = 1;
    }
    fn_800CBBA0(self, lbl_8027CDB8);
}
}
