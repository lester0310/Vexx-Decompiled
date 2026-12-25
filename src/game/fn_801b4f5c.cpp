
extern "C" {
void ResetTargets__10CGeneralAiFv(void*);

void fn_801B4F5C(void* self) {
    ResetTargets__10CGeneralAiFv(self);
    char* p = *(char**)((char*)self + 0x144);
    bool b = (p != 0);
    if (b) {
        *(int*)(p + 0x24) = 1;
    }
}
}
