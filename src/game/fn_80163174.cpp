// Vexx (GJXP51) - Span Area 1: Apply__33CLinkEventToLockoutJinxAirControlCFP6CActorP6CActorP6CActor
// Address: 0x80163174 - 0x801631D0 (size 0x5C)
// Symbol: Apply__33CLinkEventToLockoutJinxAirControlCFP6CActorP6CActorP6CActor (Apply__33CLinkEventToLockoutJinxAirControlCFP6CActorP6CActorP6CActor)



class CActor;

extern "C" {
extern void* _g_JinxedGame;
extern void* _g_Game;
extern const char lbl_8027607C[];

void* Player__11CJinxedGameCFv(void* self);
void NarrateLink__5CGameFP6CActorPCce(void* self, CActor* actor,
                                      const char* text, ...);
void LockoutAirControl__13CPlayerObjectFf(void* player, float value);

struct EventData {
    char pad[0x2c];
    float field_2c;
};

void Apply__33CLinkEventToLockoutJinxAirControlCFP6CActorP6CActorP6CActor(EventData* self, CActor* a, CActor* b, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8027607C,
                                     self->field_2c);
    LockoutAirControl__13CPlayerObjectFf(Player__11CJinxedGameCFv(_g_JinxedGame), self->field_2c);
}
}
