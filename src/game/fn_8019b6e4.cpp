// Vexx (GJXP51) - Span Area 1: fn_8019b6e4
// Address: 0x8019B6E4 - 0x8019B77C (size 0x98)
// Symbol: fn_8019B6E4 (fn_8019B6E4)

extern "C" {
void Update__6CActorFf(void *actor, float delta);
void fn_8019B8A0(void *actor, void *newRelatedObject);

struct ActorUpdateGateVTableEntry {
    short thisAdjustment;
    short padding;
    int (*callback)(void *object);
};

struct RelatedObjectUpdateVTableEntry {
    short thisAdjustment;
    short padding;
    void *(*callback)(void *object, void *actor, float delta);
};

void fn_8019B6E4(void *actor, float delta) {
    volatile int dummy[2];
    Update__6CActorFf(actor, delta);

    if (*(void **)((char *)actor + 0x26C) != 0) {
        void *actorVTable = *(void **)((char *)actor + 0x260);
        ActorUpdateGateVTableEntry *gate =
            (ActorUpdateGateVTableEntry *)((char *)actorVTable + 0x310);

        if (gate->callback((char *)actor + gate->thisAdjustment) != 0) {
            void *relatedObject = *(void **)((char *)actor + 0x26C);
            void *relatedVTable = *(void **)relatedObject;
            RelatedObjectUpdateVTableEntry *update =
                (RelatedObjectUpdateVTableEntry *)((char *)relatedVTable +
                                                   0x18);
            void *replacement = update->callback(
                (char *)relatedObject + update->thisAdjustment, actor, delta);

            if (replacement != 0)
                fn_8019B8A0(actor, replacement);
        }
    }
}
}
