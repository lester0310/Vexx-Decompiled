// Vexx (GJXP51) - Span Area 1: fn_8019b6e4
// Address: 0x8019B6E4 - 0x8019B77C (size 0x98)
// Symbol: Update__13CStateMachineFf (Update__13CStateMachineFf)

extern "C" {
void Update__6CActorFf(void *actor, float delta);
void SetState__13CStateMachineFPQ213CStateMachine6CState(void *actor, void *newRelatedObject);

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

void Update__13CStateMachineFf(void *actor, float delta) {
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
                SetState__13CStateMachineFPQ213CStateMachine6CState(actor, replacement);
        }
    }
}
}
