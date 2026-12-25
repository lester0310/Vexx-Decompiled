extern "C" {
void Begin__6CActorFv(void*);
int GetClosestNode__8CNavDataCFRC7vector3(void*, void*);
void fn_802526CC(void*, void*, const int*);
void Begin__11CBaseVexxAIFv(void* self);
}

void Begin__11CBaseVexxAIFv(void* self) {
    Begin__6CActorFv(self);
    void* r9 = *(void**)((char*)self + 0x58);
    void* r3 = *(void**)((char*)r9 + 0x104);
    if (r3 != 0) {
        char* r4 = *(char**)((char*)self + 0x268) + 0x48;
        *(int*)((char*)self + 0x2cc) = GetClosestNode__8CNavDataCFRC7vector3(r3, r4);
        int temp = -1;
        fn_802526CC((char*)self + 0x2d4, (char*)self + 0x2e4, &temp);
    }
}
