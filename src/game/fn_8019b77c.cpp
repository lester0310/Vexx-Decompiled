// Vexx (GJXP51) - Span Area 1: fn_8019b77c
// Address: 0x8019B77C - 0x8019B7D4 (size 0x58)
// Symbol: End__13CStateMachineFv (End__13CStateMachineFv)

extern "C" {
void End__6CActorFv(void *actor);

struct ActorEndCallbackVTableEntry {
    short thisAdjustment;
    short padding;
    void (*callback)(void *object, void *actor);
};

void End__13CStateMachineFv(void *actor) {
    void *relatedObject = *(void **)((char *)actor + 0x26C);

    if (relatedObject != 0) {
        void *vtable = *(void **)relatedObject;
        ActorEndCallbackVTableEntry *entry =
            (ActorEndCallbackVTableEntry *)((char *)vtable + 0x20);
        entry->callback((char *)relatedObject + entry->thisAdjustment, actor);
    }

    End__6CActorFv(actor);
}
}
