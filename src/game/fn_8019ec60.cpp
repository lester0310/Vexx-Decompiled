
extern "C" {
extern void* lbl_802B6CC0;
void* __nw__FUi(unsigned int);
void fn_801F06D0(void*, int);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void fn_801936B4(void*, void*);

void* fn_8019EC60(char* self, void* arg) {
    register char* s asm("r29") = self;
    register void* a asm("r28") = arg;
    char* actor = (char*)__nw__FUi(0x2F0);
    fn_801F06D0(actor, 1);
    void* level = *(void**)(s + 0x58);
    volatile char dummy = actor[0x2E9];
    
    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));

    char* vtable = *(char**)(actor + 0x260);
    short offset = *(short*)(vtable + 0x318);
    typedef void (*VFunc)(void*);
    VFunc vf = *(VFunc*)(vtable + 0x31C);
    vf(actor + offset);

    fn_801936B4(a, actor);
    return actor;
}
}
