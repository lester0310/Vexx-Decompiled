// Vexx (GJXP51) - Ghost: damage and modes; creation of the lunging enemies
// Range: 0x801E25F4 - 0x801E3218 (3108 bytes, 46 functions)
// Built with -mps-float. Owns .rodata 0x80286604-0x80286638, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
void HandleCollisionToActor__9CCreatureFR6CActorR10CCollisionR18CCollisionResponse(Creature*, DamageInfo*, int, int);
// 0x801E25F4 (40 bytes)
void fn_801E25F4(int initialize, unsigned short priority) {
    if (priority == 0xFFFF && initialize != 0)
        lbl_8031ECC8 = 0;
}

// 0x801E261C (12 bytes)
const char* ModeTable__6CGhostCFv() {
    return m_ModeTable__6CGhost;
}

// 0x801E2628 (12 bytes)
const char* ModeHierarchy__6CGhostCFv() {
    return m_ModeHierarchy__6CGhost;
}

// 0x801E2634 (52 bytes)
void EnterFadeAway__6CGhostFR6CActor(Creature* self) {
    self->V212();
}

// 0x801E2668 (52 bytes)
void AdvanceFadeAway__6CGhostFR6CActorf(Creature* self) {
    self->V213();
}

// 0x801E269C (52 bytes)
void ExitFadeAway__6CGhostFR6CActor(Creature* self) {
    self->V214();
}

// 0x801E26D0 (72 bytes)
void Setup__6CGhostFv(Creature* self) {
    Setup__9CCreatureFv(self);
    self->byte944 = 1;
    self->fixedSpeeds = 1;
    SetAlpha__6CActorFf(self, 0.0f);
}

// 0x801E2718 (96 bytes)
void Update__6CGhostFf(Creature* self, float time) {
    MoveTowardsTarget__9CCreatureFf(self, time);
    self->V122(time);
    Update__9CCreatureFf(self, time);
}

// 0x801E2778 (164 bytes)
void HandleCollisionToActor__6CGhostFR6CActorR10CCollisionR18CCollisionResponse(Ghost* self, DamageInfo* damage, int argument2, int argument3) {
    bool stuns = true;
    if (!(damage->kinds & 2))
        stuns = false;
    if (stuns && self->ModeId() != 19) {
        self->stunned = 1;
        self->V76(19);
    }
    HandleCollisionToActor__9CCreatureFR6CActorR10CCollisionR18CCollisionResponse(self, damage, argument2, argument3);
}

// 0x801E281C (160 bytes)
void HandleCollisionWithPlayer__6CGhostFR6CActorRC10CCollision(Creature* self, Attacker* player) {
    if (player->bounceKind == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    } else if (self->V99()) {
        BounceAndDamage__9CCreatureFR6CActor(self, player);
        self->V76(19);
    }
}

// 0x801E28BC (124 bytes)
bool BounceAndDamagePlayerOnCollision__6CGhostCFv(Creature* self) {
    return IsDangerous(self);
}

// 0x801E2938 (116 bytes)
void HandleAttackFromPlayer__6CGhostFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int kind, int value, float* damage) {
    if (!self->V99())
        *damage = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, kind, value, damage);
}

// 0x801E29AC (4 bytes)
void HandleBeingHurt__6CGhostFv() {
}

// 0x801E29B0 (4 bytes)
void EnterModeAfterCollisionWithPlayer__6CGhostFR6CActor() {
}

// 0x801E29B4 (4 bytes)
void DetectAndTargetPlayer__6CGhostFv() {
}

// 0x801E29B8 (28 bytes)
void TurnOnCollisionWithPlayer__6CGhostFv(Creature* self) {
    self->settings548 &= ~8;
    self->collisionMask |= 10;
}

// 0x801E29D4 (32 bytes)
void TurnOffCollisionWithPlayer__6CGhostFf(Creature* self) {
    self->collisionMask &= ~8;
    self->collisionMask &= ~2;
    self->settings548 |= 8;
}

// 0x801E29F4 (68 bytes)
void EnterAlertMode__6CGhostFv(Creature* self) {
    self->V13(6, self, FADEIN_CAUSE_NAME__21_unnamed_Whisper_cpp_);
}

// 0x801E2A38 (176 bytes)
void AdvanceAlertMode__6CGhostFf(Creature* self) {
    const float visible = 0.15f;
    fn_801D3518(&self->target1368, Player(self));
    fn_801D3518(&self->target, 0);
    if (Alpha__6CActorCFv(self) > visible && (self->settings548 & 8))
        self->V116();
    if (self->animationDone)
        self->V132();
}

// 0x801E2AE8 (4 bytes)
void ExitAttackMode__6CGhostFv() {
}

// 0x801E2AEC (144 bytes)
void AdvanceFadeAwayMode__6CGhostFf(Creature* self) {
    if (Alpha__6CActorCFv(self) < 0.4f) {
        self->V117(0.0f);
        if (Alpha__6CActorCFv(self) < 0.001f)
            self->V76(2);
    }
}

// 0x801E2B7C (148 bytes)
void ExitFadeAwayMode__6CGhostFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    self->value1308 = self->attackTime.Pick();
}

// 0x801E2C10 (120 bytes)
void EnterDieMode__6CGhostFv(Creature* self) {
    self->V13(6, self, FADEOUT_STUNNED_CAUSE_NAME__21_unnamed_Whisper_cpp_);
    self->V117(0.0f);
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801E2C88 (68 bytes)
void AdvanceDieMode__6CGhostFf(Creature* self) {
    if (self->animationDone)
        self->V55();
}

// 0x801E2CCC (12 bytes)
const char* ModeTable__8CWhisperCFv() {
    return m_ModeTable__8CWhisper;
}

// 0x801E2CD8 (12 bytes)
const char* ModeHierarchy__8CWhisperCFv() {
    return m_ModeHierarchy__8CWhisper;
}

// 0x801E2CE4 (48 bytes)
void __dt__8CWhisperFv(CreatureTable* self) {
    self->table = __vt__6CGhost;
    __dt__9CCreatureFv(self);
}

// 0x801E2D14 (100 bytes)
LungerTable* Make__8CWhisperFPCcPCcPCc(int type, int name, int file) {
    LungerTable* enemy = static_cast<LungerTable*>(operator new(1408));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->word1400 = 0;
    enemy->table = __vt__8CWhisper;
    return enemy;
}

// 0x801E2D78 (104 bytes)
int ParseProperty__8CWhisperFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__8CWhisper) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E2DE0 (116 bytes)
void fn_801E2DE0(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801E2E54 (56 bytes)
void DoAttack__8CWhisperFv(Creature* self) {
    self->V76(5);
}

// 0x801E2E8C (104 bytes)
void AdvanceAttackMode__8CWhisperFf(Creature* self) {
    if (self->animationDone || !(Player(self)->flags & 0x40000))
        self->V76(19);
}

// 0x801E2EF4 (12 bytes)
const char* ModeTable__8CSnickerCFv() {
    return m_ModeTable__8CSnicker;
}

// 0x801E2F00 (12 bytes)
const char* ModeHierarchy__8CSnickerCFv() {
    return m_ModeHierarchy__8CSnicker;
}

// 0x801E2F0C (32 bytes)
void EnterSwoopAttack__8CSnickerFR6CActor(Creature* self) {
    EnterSwoopAttackMode__8CSnickerFv(self);
}

// 0x801E2F2C (32 bytes)
void AdvanceSwoopAttack__8CSnickerFR6CActorf(Creature* self) {
    AdvanceSwoopAttackMode__8CSnickerFf(self);
}

// 0x801E2F4C (32 bytes)
void ExitSwoopAttack__8CSnickerFR6CActor(Creature* self) {
    ExitSwoopAttackMode__8CSnickerFv(self);
}

// 0x801E2F6C (48 bytes)
void __dt__8CSnickerFv(CreatureTable* self) {
    self->table = __vt__6CGhost;
    __dt__9CCreatureFv(self);
}

// 0x801E2F9C (104 bytes)
LungerTable* Make__8CSnickerFPCcPCcPCc(int type, int name, int file) {
    LungerTable* enemy = static_cast<LungerTable*>(operator new(1416));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->word1400 = 0;
    enemy->lunging = 0;
    enemy->table = __vt__8CSnicker;
    return enemy;
}

// 0x801E3004 (104 bytes)
int ParseProperty__8CSnickerFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__8CSnicker) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E306C (56 bytes)
void DoAttack__8CSnickerFv(Creature* self) {
    self->V76(20);
}

// 0x801E30A4 (64 bytes)
void EnterSwoopAttackMode__8CSnickerFv(Creature* self) {
    SetTargets__10CGeneralAiFP6CActor(self, Player(self));
}

// 0x801E30E4 (72 bytes)
void AdvanceSwoopAttackMode__8CSnickerFf(Creature* self) {
    if (self->animationDone)
        self->V76(5);
}

// 0x801E312C (4 bytes)
void ExitSwoopAttackMode__8CSnickerFv(Creature*) {
}

// 0x801E3130 (188 bytes)
void EnterAttackMode__8CSnickerFv(Lunger* self) {
    self->StartCountdown(self->range728.Pick());
    self->lunging = 0;
}

// 0x801E31EC (44 bytes)
void fn_801E31EC() {
    fn_801E25F4(1, 0xFFFF);
}
}
