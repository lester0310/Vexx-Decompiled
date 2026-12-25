extern "C" {
void Setup__6CActorFv(void*);
void* DialogBackground__17CDialogBackgroundFR6CLevel(void*);
}

class CDialogBackground {
public:
    void SlideIn();
};

class CVexxTextMessage {
public:
    char pad[0x58];
    void* m_level;
    char pad_5c[0x73 - 0x5c];
    unsigned char m_state_73;

    void Setup();
};

void CVexxTextMessage::Setup() {
    Setup__6CActorFv(this);
    CDialogBackground* bg = (CDialogBackground*)DialogBackground__17CDialogBackgroundFR6CLevel(m_level);
    bg->SlideIn();
    m_state_73 = 2;
}
