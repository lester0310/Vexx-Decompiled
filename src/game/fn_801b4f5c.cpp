
extern "C" {
void ResetTargets__10CGeneralAiFv(void*);

void EnterTossMode__Q26Bosses6CSumo1Fv(void* self) {
    ResetTargets__10CGeneralAiFv(self);
    char* p = *(char**)((char*)self + 0x144);
    bool b = (p != 0);
    if (b) {
        *(int*)(p + 0x24) = 1;
    }
}
}
