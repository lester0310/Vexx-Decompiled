extern "C" {
extern const float lbl_80275898;

void fn_8024FB8C(void*, void*, void*);

void fn_8015EDB0(char* self, int arg) {
    int count = *(int*)(self + 0xC8);
    if (count <= 2) {
        int offset = count * 8;
        char* p = self + (offset + 0xB0);
        fn_8024FB8C(self + 0xB0, p, p + 8);
        int new_count = *(int*)(self + 0xC8) + 1;
        *(int*)(self + 0xB0) = arg;
        *(float*)(self + 0xB4) = lbl_80275898;
        *(int*)(self + 0xC8) = new_count;
    } else {
        *(int*)(self + 0xB0) += arg;
    }
}
}
