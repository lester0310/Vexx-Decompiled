struct ModeEntry {
    int id;
    int pad[3];
    float* pSpeed;
};

extern "C" {
extern ModeEntry lbl_8031D470[194];
extern void* _g_JinxedGame;
int VexxPowerIsOn__11CJinxedGameCFv(void* game);

static inline ModeEntry* FindModeEntry(int id) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].id == id) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}

float CurrentRateOfDeceleration__13CPlayerObjectCFv(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int curId = pMode ? *pMode : 0;
    float speed = *FindModeEntry(curId)->pSpeed;

    pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    int m = 0;
    if (!isNull)
        m = *pMode;

    switch (m) {
    case 47:
    case 48:
    case 49:
        speed = *(float*)(self + 0x3FC);
        break;
    case 33:
    case 34:
    case 35:
        speed = *(float*)(self + 0x4B4);
        break;
    case 30:
        if (*(int*)(self + 0x8AC) == 2) {
            speed = *(float*)(self + 0x49C);
        } else {
            int prevId = 0;
            if (!isNull)
                prevId = pMode[1];
            speed = *FindModeEntry(prevId)->pSpeed;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 36:
        if (*(int*)(self + 0x8AC) == 2) {
            speed = *(float*)(self + 0x49C);
        }
        if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) != 0) {
            speed *= *(float*)(self + 0x4C8);
        }
        break;
    }
    return speed;
}
}
