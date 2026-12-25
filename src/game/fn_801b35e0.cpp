extern "C" {
void Reset__6CActorFv(void*);
void Reset__Q26Bosses5CSumoFv(void* self);
}

void Reset__Q26Bosses5CSumoFv(void* self) {
    char* vtbl = *(char**)((char*)self + 0x260);
    short delta1 = *(short*)(vtbl + 0x6a0);
    void (*fn1)(void*) = *(void (**)(void*))(vtbl + 0x6a4);
    fn1((char*)self + delta1);

    Reset__6CActorFv(self);

    vtbl = *(char**)((char*)self + 0x260);
    short delta2 = *(short*)(vtbl + 0x260);
    void (*fn2)(void*, int) = *(void (**)(void*, int))(vtbl + 0x264);
    fn2((char*)self + delta2, 1);
}
