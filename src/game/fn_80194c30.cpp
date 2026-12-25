// Vexx (GJXP51) - Span Area 1: fn_80194c30
// Address: 0x80194C30 - 0x80194C80 (size 0x50)
// Symbol: WallGrabAdvance__13CPlayerObjectFR6CActorf (WallGrabAdvance__13CPlayerObjectFR6CActorf)



extern "C" {
extern const float lbl_8027CD80;
void Fall__13CPlayerObjectFi(void *self, int enabled);

void WallGrabAdvance__13CPlayerObjectFR6CActorf(void *self) {
    void *physics = *(void **)((char *)self + 0x144);
    float physicsValue = physics != 0
        ? *(float *)((char *)physics + 0x10)
        : lbl_8027CD80;
    float actorValue = *(float *)((char *)self + 0x2E4);

    if (physicsValue >= actorValue)
        Fall__13CPlayerObjectFi(self, 1);
}
}
