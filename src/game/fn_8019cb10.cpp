// Vexx (GJXP51) - Span Area 1: fn_8019cb10
// Address: 0x8019CB10 - 0x8019CBC8 (size 0xB8)
// Symbol: fn_8019CB10 (fn_8019CB10)

extern "C" {
extern const float lbl_8027D6A8;
extern const float lbl_8027D6AC;

void HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(void *actor, void *other, void *argument);

struct ActorCallbackVTableEntry {
    short thisAdjustment;
    short padding;
    void (*callback)(void *object, void *other);
};

void fn_8019CB10(void *actor, void *other, void *argument) {
    unsigned int otherFlags = *(unsigned int *)((char *)other + 0x34);

    int hasFlag = 1;
    if (!(otherFlags & 0x8))
        hasFlag = 0;

    if (hasFlag) {
        float verticalDifference = *(float *)((char *)actor + 0x4C) -
                                   *(float *)((char *)other + 0x4C);

        if (verticalDifference < lbl_8027D6A8)
            verticalDifference = -verticalDifference;

        if (verticalDifference < lbl_8027D6AC) {
            void *vtable = *(void **)((char *)actor + 0x260);
            ActorCallbackVTableEntry *entry =
                (ActorCallbackVTableEntry *)((char *)vtable + 0xC0);

            *(unsigned int *)((char *)actor + 0x278) = 0;
            entry->callback((char *)actor + entry->thisAdjustment, other);
            *(unsigned int *)((char *)actor + 0x278) = 1;
        }
    }

    HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(actor, other, argument);
}
}
