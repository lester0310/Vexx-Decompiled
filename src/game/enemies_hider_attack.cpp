// Vexx (GJXP51) - Enemy that hides: neck, attack and names
// Range: 0x801DE9A4 - 0x801DFE1C (5240 bytes, 45 functions)
// Built with -mps-float. Owns .rodata 0x80285FF0-0x8028605C and .bss 0x8031EC9C-0x8031ECA4, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DE9A4 (536 bytes)
void HandleHey__6CSliphFR6CActorP6CActorPCcf(Creature* self, Creature* sender, Creature* other, const char* message, float value) {
    if (message) {
        Creature* player = Player(self);
        if (!x_strcmp__FPCcT0(message, lbl_802A7E04)) {
            BeginDangling__13CPlayerObjectFP6CActori(player, self, 0);
        } else if (!x_strcmp__FPCcT0(message, lbl_802A7E08)) {
            player->V54(player, 9, 0, 0);
            self->settings548 &= ~8;
            ChangeAngles(player).x = 0.0f;
            ChangeAngles(player).z = 0.0f;
            ChangeAngles(player).y = CurrentAngles(self).y;
            BounceAndDamage__9CCreatureFR6CActor(self, reinterpret_cast<Attacker*>(Player(self)));
        }
    }
    HandleHey__6CActorFR6CActorP6CActorPCcf(self, sender, other, message, value);
}

// 0x801DEBBC (2432 bytes)
// Bone callback: remembers where the head is, and turns the neck to the place where the player was seen.
const Matrix4* HeadTrackCallBack__6CSliphFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4* m1, const Matrix4* m2, const Vec3& unused, int bone, void* actor) {
    Hider* self = static_cast<Hider*>(actor);
    if (Player(self)->IsDead())
        return m2;

    Matrix4 world = Pose(self)->objectToWorld;
    world = world * *m1;
    world.Translate(Pose(self)->objectToWorld.TransformNoTranslate(Vec3(0.0f, Pose(self)->height, 0.0f)));
    Vec3 position = world.GetTranslation();
    if (bone == 12) {
        self->headPosition = position;
        return m2;
    }
    LookPitch& look = self->pitch;

    Matrix4 parent;
    Pose(self)->skeleton->GetBoneMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    Vec3 target = self->aim;
    target -= position;

    Vec3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float targetPitch = -Pitch(target);
    pitch = Clamp(-x_ModAngle2__Ff(targetPitch - pitch), look.lowest, look.highest);

    float offset = 0.0f;
    switch (self->ModeId()) {
        case 5:
            offset = 0.0f;
            break;
        case 23:
            offset = -1.0471976f;
            break;
        case 24:
            offset = -1.3089969f;
            break;
        case 25:
            offset = -1.0471976f;
            break;
        case 26:
            offset = 1.0471976f;
            break;
        case 27:
            offset = 1.5707964f;
            break;
        case 28:
            offset = 3.1415927f;
            break;
        case 29:
            offset = 2.3561945f;
            break;
    }
    const float turnRate = 0.1f;
    look.current += turnRate * x_MinAngleDiff__Fff(pitch + offset, look.current);

    Matrix4 local;
    Pose(self)->skeleton->GetBoneMatrix(bone, local);
    local.ClearTranslation();
    self->head = parent;
    self->head = self->head * local;
    self->head.RotateY(look.current);
    return &self->head;
}

// 0x801DF53C (288 bytes)
void DetectAndTargetPlayer__6CSliphFv(Creature* self) {
    if (ModeNumber(self) != 5 && ModeNumber(self) != 23 && ModeNumber(self) != 24 && ModeNumber(self) != 25
        && ModeNumber(self) != 26 && ModeNumber(self) != 27 && ModeNumber(self) != 28 && ModeNumber(self) != 29 && ModeNumber(self) != 30 && PreviousMode(self) != 30) {
        self->scale908 = 1.0f;
        DetectAndTargetPlayer__9CCreatureFv(self);
    } else {
        self->scale908 = 0.0f;
    }
}

// 0x801DF65C (384 bytes)
int DoAttack__6CSliphFv(Hider* self) {
    static float near = Square(7.25f);
    if (FlatDistanceSquared(self, Player(self)) < near && distance(fn_800D5650(self, Player(self))) < 0.2617994f) {
        Vec3 path = Player(self)->Position();
        path -= self->headPosition;
        Collision collision;
        if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, 2, self->headPosition, path, 0.0f))
            return self->V76(5);
    }
    return 0;
}

// 0x801DF7DC (336 bytes)
// Picks the attack that reaches as far as the target.
void AdvanceAttackMode__6CSliphFf(Hider* self, float time) {
    if (self->ModeTime() > 0.2f) {
        float square = flatDistanceSquared(self->Position(), self->aim);
        int mode;
        if (square < Square(1.5f))
            mode = 23;
        else if (square < Square(2.5f))
            mode = 24;
        else if (square < Square(3.5f))
            mode = 25;
        else if (square < Square(4.5f))
            mode = 26;
        else if (square < Square(5.5))
            mode = 27;
        else if (square < Square(lbl_80286058))
            mode = 28;
        else
            mode = 29;
        self->V76(mode);
    }
    AdvanceAttackMode__9CCreatureFf(self, time);
}

// 0x801DF92C (40 bytes)
void fn_801DF92C(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ECA8 = 0;
}

// 0x801DF954 (12 bytes)
const void* ModeTable__6CSliphCFv() {
    return lbl_80285DD4;
}

// 0x801DF960 (12 bytes)
const void* ModeHierarchy__6CSliphCFv() {
    return lbl_80285D6C;
}

// 0x801DF96C (32 bytes)
void fn_801DF96C(int argument0) {
    EnterHideMode__6CSliphFv(argument0);
}

// 0x801DF98C (32 bytes)
void fn_801DF98C(int argument0, float number1) {
    AdvanceHideMode__6CSliphFf(argument0, number1);
}

// 0x801DF9AC (32 bytes)
void fn_801DF9AC(int argument0) {
    ExitHideMode__6CSliphFv(argument0);
}

// 0x801DF9CC (32 bytes)
void fn_801DF9CC() {
    EnterPeekMode__6CSliphFv();
}

// 0x801DF9EC (32 bytes)
void fn_801DF9EC(int argument0) {
    AdvancePeekMode__6CSliphFf(argument0);
}

// 0x801DFA0C (32 bytes)
void fn_801DFA0C() {
    ExitPeekMode__6CSliphFv();
}

// 0x801DFA2C (32 bytes)
void fn_801DFA2C() {
    EnterEnterHoleMode__6CSliphFv();
}

// 0x801DFA4C (32 bytes)
void fn_801DFA4C(int argument0) {
    AdvanceEnterHoleMode__6CSliphFf(argument0);
}

// 0x801DFA6C (32 bytes)
void fn_801DFA6C() {
    ExitEnterHoleMode__6CSliphFv();
}

// 0x801DFA8C (32 bytes)
void fn_801DFA8C() {
    EnterExitHoleMode__6CSliphFv();
}

// 0x801DFAAC (32 bytes)
void fn_801DFAAC(int argument0) {
    AdvanceExitHoleMode__6CSliphFf(argument0);
}

// 0x801DFACC (32 bytes)
void fn_801DFACC() {
    ExitExitHoleMode__6CSliphFv();
}

// 0x801DFAEC (32 bytes)
void fn_801DFAEC() {
    fn_801E084C();
}

// 0x801DFB0C (32 bytes)
void fn_801DFB0C(int argument0) {
    fn_801E0850(argument0);
}

// 0x801DFB2C (32 bytes)
void fn_801DFB2C() {
    fn_801E0914();
}

// 0x801DFB4C (32 bytes)
void fn_801DFB4C() {
    fn_801E053C();
}

// 0x801DFB6C (32 bytes)
void fn_801DFB6C(int argument0) {
    fn_801E0540(argument0);
}

// 0x801DFB8C (32 bytes)
void fn_801DFB8C() {
    fn_801E05A8();
}

// 0x801DFBAC (32 bytes)
void fn_801DFBAC() {
    fn_801E05AC();
}

// 0x801DFBCC (32 bytes)
void fn_801DFBCC(int argument0) {
    fn_801E05B0(argument0);
}

// 0x801DFBEC (32 bytes)
void fn_801DFBEC() {
    fn_801E0618();
}

// 0x801DFC0C (32 bytes)
void fn_801DFC0C() {
    fn_801E061C();
}

// 0x801DFC2C (32 bytes)
void fn_801DFC2C(int argument0) {
    fn_801E0620(argument0);
}

// 0x801DFC4C (32 bytes)
void fn_801DFC4C() {
    fn_801E0688();
}

// 0x801DFC6C (32 bytes)
void fn_801DFC6C() {
    fn_801E068C();
}

// 0x801DFC8C (32 bytes)
void fn_801DFC8C(int argument0) {
    fn_801E0690(argument0);
}

// 0x801DFCAC (32 bytes)
void fn_801DFCAC() {
    fn_801E06F8();
}

// 0x801DFCCC (32 bytes)
void fn_801DFCCC() {
    fn_801E06FC();
}

// 0x801DFCEC (32 bytes)
void fn_801DFCEC(int argument0) {
    fn_801E0700(argument0);
}

// 0x801DFD0C (32 bytes)
void fn_801DFD0C() {
    fn_801E0768();
}

// 0x801DFD2C (32 bytes)
void fn_801DFD2C() {
    fn_801E076C();
}

// 0x801DFD4C (32 bytes)
void fn_801DFD4C(int argument0) {
    fn_801E0770(argument0);
}

// 0x801DFD6C (32 bytes)
void fn_801DFD6C() {
    fn_801E07D8();
}

// 0x801DFD8C (32 bytes)
void fn_801DFD8C() {
    fn_801E07DC();
}

// 0x801DFDAC (32 bytes)
void fn_801DFDAC(int argument0) {
    fn_801E07E0(argument0);
}

// 0x801DFDCC (32 bytes)
void fn_801DFDCC() {
    fn_801E0848();
}

// 0x801DFDEC (48 bytes)
void __dt__6CSliphFv(HiderTable* self, int) {
    self->table = lbl_802CB410;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}
}
