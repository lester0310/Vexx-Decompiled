// Vexx (GJXP51) - Span Area 1: cvexxcountdownlinkevent_starttimer
// Address: 0x80162398 - 0x801624F8 (size 0x160)
// Symbol: CVexxCountdownLinkEvent::StartTimer (StartTimer)

extern "C" {
extern const float lbl_8027673C; // 1.0f
extern const float lbl_80276740; // -1.0f
extern const char lbl_80274150[]; // "$\Data\Textures\OnscreenGraphics\TimerBar"
extern const char DefaultTimerSound__13ResourceNames[];

extern int lbl_8031D0B0;
extern char lbl_8031D094[];

void __ct__10CSoundInfoFv(void*);
void Parse__10CSoundInfoFPCc(void* self, const char* str);
void* __nw__FUi(unsigned int size);
void* __ct__17CCountdownDisplayFfPCcP6CActorfPCcPC10CSoundInfo(void* mem, float duration, const char* name, void* actor, float direction, const char* texture, void* soundInfo);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);

void* StartTimer__23CVexxCountdownLinkEventFP6CLevelP6CActor(char* self, void* level, void* actor) {
    float timeVal;
    if (*(int*)(self + 0x2C) == 0)
        timeVal = lbl_8027673C;
    else
        timeVal = lbl_80276740;

    const char* str = *(const char**)(self + 0x50);
    if (lbl_8031D0B0 == 0) {
        __ct__10CSoundInfoFv(&lbl_8031D094);
        lbl_8031D0B0 = 1;
    }

    if (*str == '\0') {
        str = lbl_80274150;
    }

    char* soundInfo = self + 0x54;
    if (*(short*)(soundInfo + 0x10) < 0) {
        Parse__10CSoundInfoFPCc(&lbl_8031D094, DefaultTimerSound__13ResourceNames);
        soundInfo = lbl_8031D094;
    }

    void* mem = __nw__FUi(0x2E8);
    char* newActor = (char*)__ct__17CCountdownDisplayFfPCcP6CActorfPCcPC10CSoundInfo(mem, *(float*)(self + 0x38), *(const char**)(self + 0x3C), actor, timeVal, str, soundInfo);

    int* options = (int*)(newActor + 0x27C);
    options[0] = *(int*)(self + 0x40);
    options[1] = *(int*)(self + 0x44);
    options[2] = *(int*)(self + 0x34) & 1;
    options[3] = (*(unsigned int*)(self + 0x34) >> 1) & 1;

    while (options[0] + options[1] > 3 && options[1] > 0) {
        --options[1];
    }

    SpawnActor__6CLevelFP6CActorP6CActor(level, newActor, 0);
    return newActor;
}
}
