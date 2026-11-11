// Vexx (GJXP51)
extern "C" {
void* fn_80197AB0(void*);
void fn_801ACA4C(void*);

void fn_80195694(char* self) {
    *(int*)(self + 0x840) = 1;
    int* ptr = *(int**)(self + 0x144);
    int type = ptr ? *ptr : 0;
    if (type == 0x7c) {
        fn_801ACA4C(fn_80197AB0(self));
    }
}
}
