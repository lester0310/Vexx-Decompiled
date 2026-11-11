// Vexx (GJXP51)
extern "C" {
void fn_8017E934();
void fn_8017A820(void*, int);

void fn_801943E0(char* self) {
    if (*(int*)(self + 0xa34) != 0) {
        fn_8017E934();
        fn_8017A820(self, 1);
    }
}
}
