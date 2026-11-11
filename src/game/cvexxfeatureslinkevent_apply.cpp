class CActor;

extern "C" {
extern void* _g_JinxedGame;
extern void* _g_Game;
extern const char lbl_802767B0[];

void* Player__11CJinxedGameCFv(void* self);
void NarrateLink__5CGameFP6CActorPCce(void* self, CActor* actor,
                                      const char* text, ...);
void BattleCamOn__13CPlayerObject(void* self);
void fn_80196A38(void*);
void fn_80198170(void*);
void fn_80198198(void*);
}

class CVexxFeaturesLinkEvent {
public:
    char pad[0x2c];
    int flags;
    void Apply(CActor* a, CActor* b, CActor* target) const;
};

void CVexxFeaturesLinkEvent::Apply(CActor* a, CActor* b, CActor* target) const {
    void* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_802767B0);
    if (player) {
        if (flags & 1) {
            BattleCamOn__13CPlayerObject(player);
        } else if (flags & 2) {
            fn_80196A38(player);
        }
        if (flags & 4) {
            fn_80198170(player);
        } else if (flags & 8) {
            fn_80198198(player);
        }
    }
}
