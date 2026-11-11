// Vexx (GJXP51) - Span Area 1: fn_8019cbc8
// Address: 0x8019CBC8 - 0x8019CC80 (size 0xB8)
// Symbol: fn_8019CBC8 (fn_8019CBC8)



extern "C" {
int fn_8019E9F4(void *object);
void HandlePassengerDisembarks__6CActorFP6CActor(void *actor,
                                                 void *passenger);
void fn_8019ED04(void *object, void *entry, unsigned int amount);

void fn_8019CBC8(void *actor, void *passenger) {
    void *state = *(void **)((char *)*(void **)((char *)actor + 0x58) + 0x3AC);

    if (fn_8019E9F4(state) != 0) {
        if (*(unsigned int *)((char *)actor + 0x278) == 0)
            HandlePassengerDisembarks__6CActorFP6CActor(actor, passenger);
        return;
    }

    if (*(void **)((char *)actor + 0x26C) != 0)
        return;

    HandlePassengerDisembarks__6CActorFP6CActor(actor, passenger);
    if (passenger == 0)
        return;
    int b = 1;
    if ((*(unsigned int *)((char *)passenger + 0x34) & 0x8) == 0)
        b = 0;
    if (b == 0 || *(unsigned int *)((char *)actor + 0x278) == 0)
        return;

    fn_8019ED04(state, passenger, 1);
}
}
