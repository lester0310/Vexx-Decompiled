
extern "C" {
void fn_801CF960(void*);

void fn_801B4F5C(void* self) {
    fn_801CF960(self);
    char* p = *(char**)((char*)self + 0x144);
    bool b = (p != 0);
    if (b) {
        *(int*)(p + 0x24) = 1;
    }
}
}
