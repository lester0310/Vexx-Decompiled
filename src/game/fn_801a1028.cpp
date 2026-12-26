// Vexx (GJXP51) - 0x801A1028 - 0x801A18CC (size 0x8A4)
// CTextMessageHandler::Update(float) (name suggested by the PS2 build)
//
// Owns .rodata 0x8027DE80-0x8027DEA0, so those constants must stay literals.

class CActor;
class CLevel;

struct CController {
    char unknown0[8];
    int m_port; // 8
};

struct CPadState {
    int m_held;
    char unknown4[80];
};

struct CPads {
    char unknown0[24];
    CPadState m_pads[4]; // 24
};

// A link to an actor that is cleared when the actor is destroyed.
struct CActorLink {
    CActorLink* m_previous;
    CActorLink* m_next;
    CActor* m_target;

    bool Exists() const {
        bool exists = true;
        if (!m_target) exists = false;
        return exists;
    }
};

extern "C" {
extern CPads lbl_8031FB30;
extern int lbl_80320858; // top of the message box
extern int lbl_8032085C; // left
extern int lbl_80320860; // bottom
extern int lbl_80320864; // right

void Update__6CActorFf(CActor*, float);
void DetachChild__6CActorFP6CActor(CActor*, CActor*);
void AddChild__6CActorFP6CActor(CActor*, CActor*);         // CActor::AddChild
void RemoveChild__6CActorFP6CActor(CActor*, CActor*);         // CActor::RemoveChild
int JoystickIsActive__6CActorCFv(CActor*);                   // CActor::JoystickIsActive
int InUseJoysticksAreActive__6CActorCFv(CActor*);
void ReleaseJoystick__6CActorFv(CActor*);                  // CActor::ReleaseJoystick
void RestoreJoystick__6CActorFv(CActor*);                  // CActor::RestoreJoystick
CActor* Player__6CLevelCFi(const CLevel*, int);
CActor* __rf__17safe_ptrCFv(const CActorLink*);
void* DialogBackground__17CDialogBackgroundFR6CLevel(CLevel*);                 // CDialogBackground::DialogBackground
void SlideOut__17CDialogBackgroundFv(void*);                    // CDialogBackground::SlideOut
float x_cos__Ff(float);
}

class CActor {
public:
    char unknown0[88];
    CLevel* m_level;            // 88
    char unknown5C[552 - 92];
    CController* m_controller;  // 552
    char unknown22C[608 - 556];
    // 608: virtual table
    virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5();
    virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10();
    virtual void slot11(); virtual void slot12();
    virtual void OnEvent(int code, CActor* sender, const void* data);  // 13
    virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19(); virtual void slot20();
    virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25();
    virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30();
    virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40();
    virtual void slot41(); virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45();
    virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49(); virtual void slot50();
    virtual void slot51(); virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
    virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59(); virtual void slot60();
    virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64(); virtual void slot65();
    virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69(); virtual void slot70();
    virtual void slot71(); virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
    virtual void slot76(); virtual void slot77(); virtual void slot78(); virtual void slot79(); virtual void slot80();
    virtual void slot81(); virtual void slot82(); virtual void slot83(); virtual void slot84(); virtual void slot85();
    virtual void slot86(); virtual void slot87(); virtual void slot88(); virtual void slot89(); virtual void slot90();
    virtual ~CActor();  // 91

    bool HasControl() { return m_controller != 0 && JoystickIsActive__6CActorCFv(this); }
    bool CanReleaseControl() { return m_controller != 0 && InUseJoysticksAreActive__6CActorCFv(this); }
    bool Held(int button) const { return (lbl_8031FB30.m_pads[m_controller->m_port].m_held & button) != 0; }
};

// Data of event 50: what the text message did.
struct CTextMessageEvent {
    int m_code;
    CTextMessageEvent(int code) : m_code(code) {}
};

class CVexxTextMessage : public CActor {
public:
    char unknown264[616 - 612];
    CActorLink m_listener;  // 616
    char unknown274[676 - 628];
    int m_done;             // 676
    int m_silent;           // 680
    char unknown2AC[716 - 684];
    float m_duration;       // 716
    char unknown2D0[728 - 720];
    int m_needsButton;      // 728
    int m_restoresJoystick; // 732
    char unknown2E0[740 - 736];
    int m_canBeSkipped;     // 740

    bool IsTimed() const { return m_needsButton == 0 || m_duration > 0.0f; }
};

// x_std::vector<CVexxTextMessage*>
struct CMessages {
    int m_allocator;
    CVexxTextMessage** m_first;
    CVexxTextMessage** m_last;
    CVexxTextMessage** m_capacity;

    CVexxTextMessage** begin() const { return m_first; }
    CVexxTextMessage** end() const { return m_last; }
    unsigned int size() const { return m_last - m_first; }
    bool empty() const { return !(m_last > m_first); }
    CVexxTextMessage* front() const { return *m_first; }
};

class CTextMessageHandler : public CActor {
public:
    char unknown264[616 - 612];
    int m_buttonReleased;        // 616
    float m_width;               // 620
    float m_height;              // 624
    char unknown274[636 - 628];
    CVexxTextMessage* m_message; // 636
    float m_startX;              // 640
    float m_startY;              // 644
    float m_endX;                // 648
    float m_endY;                // 652
    float m_slideInTime;         // 656
    float m_slideOutTime;        // 660
    float m_holdTime;            // 664
    float m_stateTime;           // 668
    int m_state;                 // 672
    float m_slide;               // 676
    float m_elapsed;             // 680
    float m_restoreTimer;        // 684
    int m_joystickNeedsRestored; // 688
};

class CGame {
public:
    int ScreenWidth() const;
    int ScreenHeight() const;
};

extern CGame* _g_JinxedGame;

extern "C" {
extern CMessages* m_Messages__19CTextMessageHandler;

void SetPosition__19CTextMessageHandlerFff(CTextMessageHandler*, float x, float y); // CTextMessageHandler::SetPosition
void SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(CTextMessageHandler*);                   // CTextMessageHandler::SetJoystickDoesNotNeedRestored
void SetJoystickNeedsRestored__19CTextMessageHandlerFv(CTextMessageHandler*);                   // CTextMessageHandler::SetJoystickNeedsRestored
void fn_80253484(CMessages*, CVexxTextMessage**);         // erase
CVexxTextMessage** fn_80253518(CVexxTextMessage** first, CVexxTextMessage** last, CVexxTextMessage* const& value); // find
}

// CTextMessageHandler::m_Messages, the queue of messages that wait to be shown
#define m_Messages m_Messages__19CTextMessageHandler

inline float CosineInterpolate(float from, float to, float t) {
    return from + (1.0f - x_cos__Ff(t * 3.14159265f)) * 0.5f * (to - from);
}

extern "C" void Update__19CTextMessageHandlerFf(CTextMessageHandler* self, float elapsed) {
    self->m_elapsed = elapsed;
    if (self->m_joystickNeedsRestored) {
        self->m_restoreTimer -= elapsed;
        if (self->m_restoreTimer <= 0.0f) {
            RestoreJoystick__6CActorFv(Player__6CLevelCFi(self->m_level, 0));
            SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(self);
        }
    }
    if (self->HasControl() && self->m_message && !self->m_message->IsTimed()) {
        if (self->Held(0x1000)) {
            if (self->m_buttonReleased) elapsed *= 20.0f;
        } else {
            self->m_buttonReleased = 1;
        }
    }
    Update__6CActorFf(self, elapsed);

    if (m_Messages) {
        if (!self->m_message) {
            if (!m_Messages->empty()) {
                self->m_message = m_Messages->front();
                self->m_buttonReleased = 1;
                AddChild__6CActorFP6CActor(self, self->m_message);
                if (self->m_message->m_needsButton && self->m_level && Player__6CLevelCFi(self->m_level, 0)
                    && Player__6CLevelCFi(self->m_level, 0)->CanReleaseControl()) {
                    if (Player__6CLevelCFi(self->m_level, 0)->HasControl()) {
                        self->m_message->m_restoresJoystick = 1;
                    }
                    ReleaseJoystick__6CActorFv(Player__6CLevelCFi(self->m_level, 0));
                    SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(self);
                }
                fn_80253484(m_Messages, m_Messages->begin());
            }
        } else {
            if (self->m_message->m_canBeSkipped && m_Messages->size() > 1) {
                self->m_message->m_done = 1;
            }
            if (self->m_message->m_done) {
                if (self->m_message->m_listener.Exists() && !self->m_message->m_silent) {
                    CTextMessageEvent event(0);
                    __rf__17safe_ptrCFv(&self->m_message->m_listener)->OnEvent(50, 0, &event);
                }
                if (self->m_message->m_needsButton && self->m_message->m_restoresJoystick && self->m_level
                    && Player__6CLevelCFi(self->m_level, 0)) {
                    SetJoystickNeedsRestored__19CTextMessageHandlerFv(self);
                }
                DetachChild__6CActorFP6CActor(self, self->m_message);
                RemoveChild__6CActorFP6CActor(self, self->m_message);
                delete self->m_message;
                CVexxTextMessage** found = fn_80253518(m_Messages->begin(), m_Messages->end(), self->m_message);
                if (found != m_Messages->end()) {
                    fn_80253484(m_Messages, found);
                }
                self->m_message = 0;
                if (!m_Messages->empty()) {
                    self->m_message = m_Messages->front();
                    self->m_buttonReleased = 1;
                    while (self->m_message && self->m_message->m_canBeSkipped && m_Messages->size() > 1) {
                        fn_80253484(m_Messages, m_Messages->begin());
                        if (m_Messages->empty()) {
                            self->m_message = 0;
                        } else {
                            self->m_message = m_Messages->front();
                        }
                    }
                    if (self->m_message) {
                        AddChild__6CActorFP6CActor(self, self->m_message);
                        fn_80253484(m_Messages, m_Messages->begin());
                        if (self->m_level && Player__6CLevelCFi(self->m_level, 0) && self->m_message->m_needsButton
                            && Player__6CLevelCFi(self->m_level, 0)->CanReleaseControl()) {
                            if (Player__6CLevelCFi(self->m_level, 0)->HasControl()) {
                                self->m_message->m_restoresJoystick = 1;
                            }
                            ReleaseJoystick__6CActorFv(Player__6CLevelCFi(self->m_level, 0));
                            SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(self);
                        }
                    }
                }
                if (!self->m_message) {
                    self->m_message = 0;
                    self->m_state = 3;
                    SlideOut__17CDialogBackgroundFv(DialogBackground__17CDialogBackgroundFR6CLevel(self->m_level));
                }
            }
        }
    }

    self->m_stateTime += elapsed;
    switch (self->m_state) {
    case 0:
        if (self->m_message) {
            self->m_state = 1;
            self->m_slide = 0.0f;
            self->m_stateTime = 0.0f;
        }
        break;
    case 1:
        if (self->m_stateTime >= self->m_slideInTime) {
            self->m_state = 2;
            self->m_slide = 1.0f;
            self->m_stateTime = 0.0f;
        } else {
            self->m_slide = self->m_stateTime / self->m_slideInTime;
        }
        break;
    case 2:
        if (self->m_message) {
            self->m_stateTime = 0.0f;
        } else if (self->m_stateTime >= self->m_holdTime) {
            self->m_state = 3;
            self->m_slide = 1.0f;
            self->m_stateTime = 0.0f;
        }
        break;
    case 3:
        if (self->m_message) {
            self->m_state = 1;
            self->m_stateTime = self->m_slide * self->m_slideInTime;
        } else if (self->m_stateTime >= self->m_slideOutTime) {
            self->m_state = 0;
            self->m_slide = 0.0f;
            self->m_stateTime = 0.0f;
        } else {
            self->m_slide = 1.0f - self->m_stateTime / self->m_slideOutTime;
        }
        break;
    }

    if (self->m_state) {
        float slideX = CosineInterpolate(self->m_startX, self->m_endX, self->m_slide);
        float slideY = CosineInterpolate(self->m_startY, self->m_endY, self->m_slide);
        float x = _g_JinxedGame->ScreenWidth() * slideX;
        float y = _g_JinxedGame->ScreenHeight() * slideY;
        SetPosition__19CTextMessageHandlerFff(self, x, y);
        float bottom = y + self->m_height - 1.0f;
        float right = x + self->m_width - 1.0f;
        lbl_80320858 = (int)y;
        lbl_80320860 = (int)bottom;
        lbl_8032085C = (int)x;
        lbl_80320864 = (int)right;
        if (lbl_80320860 < 0) lbl_80320860 = 0;
        if (lbl_80320864 < 0) lbl_80320864 = 0;
        if (lbl_80320858 > _g_JinxedGame->ScreenHeight() - 1) lbl_80320858 = _g_JinxedGame->ScreenHeight() - 1;
        if (lbl_8032085C > _g_JinxedGame->ScreenWidth() - 1) lbl_8032085C = _g_JinxedGame->ScreenWidth() - 1;
    }
}
