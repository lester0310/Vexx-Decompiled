extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80276580[];
extern const char lbl_8027658C[];
extern const char lbl_802765B8[];
extern const float lbl_802765E4; // 0.0001f
extern const float lbl_802765E8; // 0.0f

void* Player__6CLevelCFi(void* level, int index);
void NarrateLink__5CGameFP6CActorPCce(void* game, void* actor, const char* msg, ...);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
const float& fn_0x8022DBB4(const float& a, const float& b);
void PauseDrowningTimer__13CPlayerObjectFi(void* player, int enable);
void LogWarning__5CGameFPCce(void* game, const char* msg, ...);
void SetDrowningTimer__13CPlayerObjectFf(void* player, float val);

static inline int HasFlag8(const char* p) {
    int v = 1;
    if ((*(const unsigned int*)(p + 0x34) & 8) == 0)
        v = 0;
    return v;
}

void Apply__19CVexxTimerLinkEventCFP6CActorP6CActorP6CActor(char* self, void* a1, void* a2, char* target) {
    (void)a1;
    (void)a2;
    void* game = _g_JinxedGame;
    char* player = (char*)Player__6CLevelCFi(*(void**)(target + 0x58), 0);
    NarrateLink__5CGameFP6CActorPCce(game, player, lbl_80276580);
    if (player == 0 || HasFlag8(player) == 0)
        return;

    struct Locals { float a, b, curVal; float pad[2]; } loc;
    
    switch (*(int*)(self + 0x2C)) {
    case 0:
        loc.curVal = *(float*)(player + 0x834);
        break;
    case 1:
        loc.curVal = *(float*)(player + 0x830);
        break;
    default:
        loc.curVal = lbl_802765E8;
        break;
    }

    float res = loc.curVal;
    switch (*(int*)(self + 0x30)) {
    case 0:
        res = *(float*)(self + 0x34);
        break;
    case 1:
        res = lbl_802765E8;
        break;
    case 2:
        res += *(float*)(self + 0x34);
        break;
    case 3:
        loc.a = res - *(float*)(self + 0x34);
        loc.b = lbl_802765E4;
        res = max__H1Zf_5x_stdRCX01T1_RCX01(loc.a, loc.b);
        break;
    case 4:
        res = max__H1Zf_5x_stdRCX01T1_RCX01(loc.curVal, *(float*)(self + 0x34));
        break;
    case 5:
        res = fn_0x8022DBB4(loc.curVal, *(float*)(self + 0x34));
        break;
    case 6:
        if (*(int*)(self + 0x2C) == 1) {
            PauseDrowningTimer__13CPlayerObjectFi(player, 1);
        } else {
            LogWarning__5CGameFPCce(game, lbl_8027658C);
        }
        break;
    case 7:
        if (*(int*)(self + 0x2C) == 1) {
            PauseDrowningTimer__13CPlayerObjectFi(player, 0);
        } else {
            LogWarning__5CGameFPCce(game, lbl_802765B8);
        }
        break;
    }

    switch (*(int*)(self + 0x2C)) {
    case 0:
        *(float*)(player + 0x834) = res;
        break;
    case 1:
        SetDrowningTimer__13CPlayerObjectFf(player, res);
        break;
    }
}
}
