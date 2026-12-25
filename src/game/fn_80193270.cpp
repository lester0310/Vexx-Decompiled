// Vexx (GJXP51) - Span Area 1: Begin__13CPlayerObjectFv
// Address: 0x80193270 - 0x801932A4 (size 0x34)
// Symbol: Begin__13CPlayerObjectFv (Begin__13CPlayerObjectFv)

extern "C" {
void Begin__6CActorFv(void *actor);
void SnapToNearbyGround__13CPlayerObjectFv(void *actor);

void Begin__13CPlayerObjectFv(void *actor) {
    Begin__6CActorFv(actor);
    SnapToNearbyGround__13CPlayerObjectFv(actor);
}
}
