class CActor;

struct CPlayerObject {
    char pad[0xa5c];
    unsigned int field_a5c;
};

extern "C" {
extern void* _g_JinxedGame;
extern void* _g_Game;
extern const char lbl_80276780[];

void* Player__11CJinxedGameCFv(void* self);
void NarrateLink__5CGameFP6CActorPCce(void* self, CActor* actor,
                                      const char* text, ...);

struct EventData {
    char pad[0x2c];
    unsigned int field_2c;
    unsigned int field_30;
};

void Apply__24CVexxConstraintLinkEventCFP6CActorP6CActorP6CActor(EventData* self, CActor* a, CActor* b, CActor* target) {
    CPlayerObject* player =
        (CPlayerObject*)Player__11CJinxedGameCFv(_g_JinxedGame);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_80276780);
    if (player) {
        unsigned int cur = player->field_a5c;
        if (self->field_2c & 1) {
            cur = ~(self->field_30 >> 1) & 0x7fffffff;
        } else if (self->field_30 & 1) {
            cur = self->field_2c >> 1;
        } else {
            cur = (cur | (self->field_2c >> 1)) & ~(self->field_30 >> 1);
        }
        player->field_a5c = cur;
    }
}
}
