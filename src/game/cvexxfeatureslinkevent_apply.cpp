class CActor;
class CPlayerObject {
public:
    void BattleCamOn();
};

class CJinxedGame {
public:
    CPlayerObject* Player() const;
};

class CGame {
public:
    void NarrateLink(CActor*, const char*, ...);
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
extern CGame* _g_Game;
extern const char lbl_802767B0[];

void fn_80196A38(CPlayerObject*);
void fn_80198170(CPlayerObject*);
void fn_80198198(CPlayerObject*);
}

class CVexxFeaturesLinkEvent {
public:
    char pad[0x2c];
    int flags;
    void Apply(CActor* a, CActor* b, CActor* target) const;
};

void CVexxFeaturesLinkEvent::Apply(CActor* a, CActor* b, CActor* target) const {
    CPlayerObject* player = _g_JinxedGame->Player();
    _g_Game->NarrateLink(target, lbl_802767B0);
    if (player) {
        if (flags & 1) {
            player->BattleCamOn();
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
