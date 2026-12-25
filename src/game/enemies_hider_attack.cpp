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
    return m_ModeTable__6CSliph;
}

// 0x801DF960 (12 bytes)
const void* ModeHierarchy__6CSliphCFv() {
    return m_ModeHierarchy__6CSliph;
}

// 0x801DF96C (32 bytes)
void EnterHide__6CSliphFR6CActor(int argument0) {
    EnterHideMode__6CSliphFv(argument0);
}

// 0x801DF98C (32 bytes)
void AdvanceHide__6CSliphFR6CActorf(int argument0, float number1) {
    AdvanceHideMode__6CSliphFf(argument0, number1);
}

// 0x801DF9AC (32 bytes)
void ExitHide__6CSliphFR6CActor(int argument0) {
    ExitHideMode__6CSliphFv(argument0);
}

// 0x801DF9CC (32 bytes)
void EnterPeek__6CSliphFR6CActor() {
    EnterPeekMode__6CSliphFv();
}

// 0x801DF9EC (32 bytes)
void AdvancePeek__6CSliphFR6CActorf(int argument0) {
    AdvancePeekMode__6CSliphFf(argument0);
}

// 0x801DFA0C (32 bytes)
void ExitPeek__6CSliphFR6CActor() {
    ExitPeekMode__6CSliphFv();
}

// 0x801DFA2C (32 bytes)
void EnterEnterHole__6CSliphFR6CActor() {
    EnterEnterHoleMode__6CSliphFv();
}

// 0x801DFA4C (32 bytes)
void AdvanceEnterHole__6CSliphFR6CActorf(int argument0) {
    AdvanceEnterHoleMode__6CSliphFf(argument0);
}

// 0x801DFA6C (32 bytes)
void ExitEnterHole__6CSliphFR6CActor() {
    ExitEnterHoleMode__6CSliphFv();
}

// 0x801DFA8C (32 bytes)
void EnterExitHole__6CSliphFR6CActor() {
    EnterExitHoleMode__6CSliphFv();
}

// 0x801DFAAC (32 bytes)
void AdvanceExitHole__6CSliphFR6CActorf(int argument0) {
    AdvanceExitHoleMode__6CSliphFf(argument0);
}

// 0x801DFACC (32 bytes)
void ExitExitHole__6CSliphFR6CActor() {
    ExitExitHoleMode__6CSliphFv();
}

// 0x801DFAEC (32 bytes)
void EnterThrow__6CSliphFR6CActor() {
    EnterThrowMode__6CSliphFv();
}

// 0x801DFB0C (32 bytes)
void AdvanceThrow__6CSliphFR6CActorf(int argument0) {
    AdvanceThrowMode__6CSliphFf(argument0);
}

// 0x801DFB2C (32 bytes)
void ExitThrow__6CSliphFR6CActor() {
    ExitThrowMode__6CSliphFv();
}

// 0x801DFB4C (32 bytes)
void EnterAttack1__6CSliphFR6CActor() {
    EnterAttack1Mode__6CSliphFv();
}

// 0x801DFB6C (32 bytes)
void AdvanceAttack1__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack1Mode__6CSliphFf(argument0);
}

// 0x801DFB8C (32 bytes)
void ExitAttack1__6CSliphFR6CActor() {
    ExitAttack1Mode__6CSliphFv();
}

// 0x801DFBAC (32 bytes)
void EnterAttack2__6CSliphFR6CActor() {
    EnterAttack2Mode__6CSliphFv();
}

// 0x801DFBCC (32 bytes)
void AdvanceAttack2__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack2Mode__6CSliphFf(argument0);
}

// 0x801DFBEC (32 bytes)
void ExitAttack2__6CSliphFR6CActor() {
    ExitAttack2Mode__6CSliphFv();
}

// 0x801DFC0C (32 bytes)
void EnterAttack3__6CSliphFR6CActor() {
    EnterAttack3Mode__6CSliphFv();
}

// 0x801DFC2C (32 bytes)
void AdvanceAttack3__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack3Mode__6CSliphFf(argument0);
}

// 0x801DFC4C (32 bytes)
void ExitAttack3__6CSliphFR6CActor() {
    ExitAttack3Mode__6CSliphFv();
}

// 0x801DFC6C (32 bytes)
void EnterAttack4__6CSliphFR6CActor() {
    EnterAttack4Mode__6CSliphFv();
}

// 0x801DFC8C (32 bytes)
void AdvanceAttack4__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack4Mode__6CSliphFf(argument0);
}

// 0x801DFCAC (32 bytes)
void ExitAttack4__6CSliphFR6CActor() {
    ExitAttack4Mode__6CSliphFv();
}

// 0x801DFCCC (32 bytes)
void EnterAttack5__6CSliphFR6CActor() {
    EnterAttack5Mode__6CSliphFv();
}

// 0x801DFCEC (32 bytes)
void AdvanceAttack5__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack5Mode__6CSliphFf(argument0);
}

// 0x801DFD0C (32 bytes)
void ExitAttack5__6CSliphFR6CActor() {
    ExitAttack5Mode__6CSliphFv();
}

// 0x801DFD2C (32 bytes)
void EnterAttack6__6CSliphFR6CActor() {
    EnterAttack6Mode__6CSliphFv();
}

// 0x801DFD4C (32 bytes)
void AdvanceAttack6__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack6Mode__6CSliphFf(argument0);
}

// 0x801DFD6C (32 bytes)
void ExitAttack6__6CSliphFR6CActor() {
    ExitAttack6Mode__6CSliphFv();
}

// 0x801DFD8C (32 bytes)
void EnterAttack7__6CSliphFR6CActor() {
    EnterAttack7Mode__6CSliphFv();
}

// 0x801DFDAC (32 bytes)
void AdvanceAttack7__6CSliphFR6CActorf(int argument0) {
    AdvanceAttack7Mode__6CSliphFf(argument0);
}

// 0x801DFDCC (32 bytes)
void ExitAttack7__6CSliphFR6CActor() {
    ExitAttack7Mode__6CSliphFv();
}

// 0x801DFDEC (48 bytes)
void __dt__6CSliphFv(HiderTable* self, int) {
    self->table = __vt__6CSliph;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}
}
