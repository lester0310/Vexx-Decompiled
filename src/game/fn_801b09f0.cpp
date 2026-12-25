// Vexx (GJXP51) - Span Area 1: fn_801b09f0
// Address: 0x801B09F0 - 0x801B0A98 (size 0xA8)
// Symbol: HandleCollisionWithPlayer__Q26Bosses10CMummyBallFR6CActorRC10CCollision

extern "C" {
extern const float lbl_80281630;

void BounceAndDamage__9CCreatureFR6CActor(void* self);
void TransformBackIntoMummy__Q26Bosses10CMummyBallFv(void* self);

void HandleCollisionWithPlayer__Q26Bosses10CMummyBallFR6CActorRC10CCollision(void* self)
{
    int state = 0;
    void* owner = *(void**)((char*)self + 324);
    if (owner != 0) {
        state = *(int*)owner;
    }
    if (state == 0) {
        return;
    }
    if (*(int*)((char*)self + 1436) != 0) {
        return;
    }

    BounceAndDamage__9CCreatureFR6CActor(self);
    *(int*)((char*)self + 1436) = 1;

    state = 0;
    owner = *(void**)((char*)self + 324);
    if (owner != 0) {
        state = *(int*)owner;
    }
    if (state != 19) {
        TransformBackIntoMummy__Q26Bosses10CMummyBallFv(self);
        return;
    }

    char* descriptor = *(char**)((char*)self + 608);
    short thisOffset = *(short*)(descriptor + 936);
    typedef void (*Callback)(void*, float);
    Callback callback = *(Callback*)(descriptor + 940);
    callback((char*)self + thisOffset, lbl_80281630);
}
}
