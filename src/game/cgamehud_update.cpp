class CHUD {
public:
    void Update();
};

extern "C" {
void DismissCounters__8CGameHUDFv(void*, int);
void* Player__6CLevelCFi(void*, int);
void Show__12CHealthMeterFi(void*, int);
}

struct Sub280 {
    char pad[0x50];
    int state;
};

class CGameHUD : public CHUD {
public:
    void Update();

    char pad_04[0x54];
    void* m_level; // 0x58
    char pad_5c[0x280 - 0x5c];
    Sub280* m_sub280; // 0x280
    char pad_284[0x290 - 0x284];
    void* m_sub290; // 0x290
};

void CGameHUD::Update() {
    CHUD::Update();
    bool cond = false;
    if (m_sub280 != 0) {
        bool temp = (m_sub280->state != 3);
        if (temp) {
            cond = true;
        }
    }
    if (cond) {
        DismissCounters__8CGameHUDFv(this, 0);
    } else {
        if (Player__6CLevelCFi(m_level, 0) != 0) {
            Show__12CHealthMeterFi(m_sub290, 0);
        }
    }
}
