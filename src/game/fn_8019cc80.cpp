// Vexx (GJXP51) - Span Area 1: fn_8019cc80
// Address: 0x8019CC80 - 0x8019CCBC (size 0x3C)
// Symbol: fn_8019CC80 (fn_8019CC80)



extern "C" {
void HandlePassengerEmbarks__6CActorFP6CActor(void *actor, void *passenger);

void fn_8019CC80(void *actor, void *passenger) {
    if (passenger != 0 &&
        passenger == *(void **)((char *)actor + 0x26C))
        *(void **)((char *)actor + 0x26C) = 0;

    HandlePassengerEmbarks__6CActorFP6CActor(actor, passenger);
}
}
