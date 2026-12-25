// Vexx (GJXP51) - Span Area 1: fn_8019cd28
// Address: 0x8019CD28 - 0x8019CDA0 (size 0x78)
// Symbol: fn_8019CD28 (fn_8019CD28)



extern "C" {
extern const float lbl_8027D6B0;
extern const float lbl_8027D6B4;
void HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(void *actor, void *other, void *argument);

void fn_8019CD28(void *actor, void *other, void *argument) {
    unsigned int otherFlags = *(unsigned int *)((char *)other + 0x34);
    int hasFlag;
    if ((otherFlags & 0x8) == 0) {
        hasFlag = 0;
    } else {
        hasFlag = 1;
    }
    if (hasFlag) {
        float difference = *(float *)((char *)actor + 0x4C) -
                           *(float *)((char *)other + 0x4C);
        if (difference < lbl_8027D6B0)
            difference = -difference;

        if (difference < lbl_8027D6B4) {
            unsigned int flags = *(unsigned int *)((char *)actor + 0x21C);
            *(unsigned int *)((char *)actor + 0x21C) = flags & ~0x8;
        }
    }

    HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(actor, other, argument);
}
}
