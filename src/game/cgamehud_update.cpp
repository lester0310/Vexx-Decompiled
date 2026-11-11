class CHUD {
public:
    void Update();
};

extern "C" {
void fn_8015A730(void*, int);
void* Player__6CLevelCFi(void*, int);
void fn_8015C4F4(void*, int);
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
        fn_8015A730(this, 0);
    } else {
        if (Player__6CLevelCFi(m_level, 0) != 0) {
            fn_8015C4F4(m_sub290, 0);
        }
    }
}
