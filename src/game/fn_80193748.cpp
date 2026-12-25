// 0x80193748 (0x90 bytes)

extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CCEC;
extern const float lbl_8027CCF0;
void SetStepping__13CPlayerObjectFiff(void* self, int enabled, float first, float second);
int PlayAnyModeAnimationFrom__6CActorFi(void* self, int animation);
void SetTwitchAnimTimer__13CPlayerObjectFv(void* self);
void ZeroPitchAndRoll__13CPlayerObjectFv(void* self);

struct State {
    char unknown0[2616];
    int current;                            // 2616: animation
    int previous;                           // 2620
    int unknown2624;
    float unknown2628;
    char unknown2632[176];
    float unknown2808;
};

void IdleSetup__13CPlayerObjectFR6CActor(State* self) {
    SetStepping__13CPlayerObjectFiff(self, 1, lbl_802A7A3C, lbl_802A7A3C);
    self->unknown2808 = lbl_8027CCEC;
    if (self->current) {
        PlayAnyModeAnimationFrom__6CActorFi(self, self->current);
        self->previous = self->current;
        self->current = 0;
    }
    SetTwitchAnimTimer__13CPlayerObjectFv(self);
    self->unknown2624 = 0;
    self->unknown2628 = lbl_8027CCF0;
    ZeroPitchAndRoll__13CPlayerObjectFv(self);
}
}
