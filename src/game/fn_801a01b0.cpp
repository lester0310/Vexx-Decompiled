// Vexx (GJXP51) - Span Area 1: fn_801a01b0
// Address: 0x801A01B0 - 0x801A0220 (size 0x70)
// Symbol: NotifyOfPlayerCollision__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectP6CActor (NotifyOfPlayerCollision__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectP6CActor)



extern "C" {
void NotifyOfPlayerCollision__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectP6CActor(void* a, void* b, void* c);
int fn_8019E9F4(void* a);
void HandleRingCollision__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectP6CActor(void* a, void* b, void* c);

struct CActor {
    char pad[0x34];
    unsigned int flags;

    bool HasFlag() const {
        return (flags & 0x200) != 0;
    }
};

void NotifyOfPlayerCollision__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectP6CActor(void* self, void* b, CActor* c) {
    NotifyOfPlayerCollision__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectP6CActor(self, b, c);
    int check = 1;
    if (!(c->flags & 0x200)) {
        check = 0;
    }
    if (check && fn_8019E9F4(self) == 0) {
        HandleRingCollision__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectP6CActor(self, b, c);
    }
}
}
