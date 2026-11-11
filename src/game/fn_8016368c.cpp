class CActor;
class CPlayerObject {
public:
    char pad[0xa5c];
    unsigned int field_a5c;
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
extern const char lbl_80276780[];

struct EventData {
    char pad[0x2c];
    unsigned int field_2c;
    unsigned int field_30;
};

void fn_8016368C(EventData* self, CActor* a, CActor* b, CActor* target) {
    CPlayerObject* player = _g_JinxedGame->Player();
    _g_Game->NarrateLink(target, lbl_80276780);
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

