extern "C" {
int fn_80183BD8(void* self);

int fn_801982B8(char* self) {
    int res = 0;
    if (*(void**)(self + 0xb10) != 0 && fn_80183BD8(self) != 0) {
        bool eq = *(int*)(self + 0x8ac) == 2;
        res = !eq;
    }
    return res;
}
}
