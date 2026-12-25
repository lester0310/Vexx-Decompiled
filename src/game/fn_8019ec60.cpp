struct ActorStorage { char data[0x2F0]; };

extern "C" {
extern void* __vt__Q28MiniGame13CRumbleGameAI;
void __ct__Q28MiniGame17CJinxedMiniGameAIFUi(void*, int);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void fn_801936B4(void*, void*);

void* fn_8019EC60(char* self, void* arg) {
    char* s = self;
    void* a = arg;
    char* actor = reinterpret_cast<char*>(new ActorStorage);
    __ct__Q28MiniGame17CJinxedMiniGameAIFUi(actor, 1);
    void* level = *(void**)(s + 0x58);
    volatile char dummy = actor[0x2E9];
    
    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &__vt__Q28MiniGame13CRumbleGameAI, (void*)0));

    char* vtable = *(char**)(actor + 0x260);
    short offset = *(short*)(vtable + 0x318);
    typedef void (*VFunc)(void*);
    VFunc vf = *(VFunc*)(vtable + 0x31C);
    vf(actor + offset);

    fn_801936B4(a, actor);
    return actor;
}
}
