// Vexx (GJXP51) - 0x801A18CC - 0x801A20C0 (size 0x7F4)
// CVexxTextMessage::Update(float) (name suggested by the PS2 build)
//
// Built with -mps-float. Owns .rodata 0x8027DEA0-0x8027DEC0, so those constants must stay literals.

struct CActor;

struct CController {
    char pad0[8];
    int m_port; // 8
};

struct CPadState {
    int m_pressed;
    char pad4[80];
};

struct CPads {
    char pad0[32];
    CPadState m_pads[4]; // 32
};

struct CActorTree {
    CActor* m_first; // 0
    int m_4;
    int m_count;     // 8
};

struct CLevel {
    char pad0[172];
    CActorTree* m_actors; // 172
};

struct CConstDeepIterator;

extern "C" {
extern CPads lbl_8031FB30;

void Update__6CActorFf(CActor*, float);
void __pp__Q210CActorTree18CConstDeepIteratorFv(CConstDeepIterator*);
int JoystickIsActive__6CActorCFv(CActor*);
}

struct CConstDeepIterator {
    CActor* m_actor;

    CConstDeepIterator(const CActorTree* tree) : m_actor(tree->m_count ? tree->m_first : 0) {}
    bool IsValid() const { return m_actor != 0; }
    CActor* operator->() const { return m_actor; }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
};

struct CActorBase {
    char pad0[88];
    CLevel* m_level;            // 88
    char pad5C[124 - 92];
    CActor* m_owner;            // 124
    char pad80[552 - 128];
    CController* m_controller;  // 552
    char pad22C[608 - 556];

    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void OnEvent(int code, CActor* sender, const void* data); // +104
};

struct CActor : CActorBase {
    int m_264;
    int m_268;          // 616
    char pad26C[628 - 620];
    float m_274;        // 628
    float m_278;        // 632
    char pad27C[680 - 636];
    float m_scrollStep; // 680

    bool HasControl() { return m_controller != 0 && JoystickIsActive__6CActorCFv(this); }
    bool Pressed(int button) const { return (lbl_8031FB30.m_pads[m_controller->m_port].m_pressed & button) != 0; }
};

struct CTextMessageEvent {
    int m_code;
};

struct CVexxTextMessage : CActorBase {
    char pad264[636 - 612];
    float m_age;            // 636
    float m_heldTime;       // 640
    int m_length;           // 644
    int m_shown;            // 648
    float m_charTime;       // 652
    int m_lineCount;        // 656
    int m_visibleLines;     // 660
    int m_topLine;          // 664
    float m_lineHeight;     // 668
    int m_2A0;
    int m_done;             // 676
    int m_2A8;
    int m_waiting;          // 684
    float m_promptScroll;   // 688
    float* m_charTimes;     // 692
    float m_clock;          // 696
    char* m_text;           // 700
    int m_scrolling;        // 704
    float m_scroll;         // 708
    int m_line;             // 712
    float m_duration;       // 716
    char pad2D0[728 - 720];
    int m_needsButton;      // 728
    int m_2DC;
    int m_fast;             // 736
    char pad2E4[748 - 740];
    int m_isMenu;           // 748
    char pad2F0[768 - 752];
    int m_choice;           // 768

    // Continues after a wait-for-button character.
    void ResumeText() {
        m_waiting = 0;
        m_shown++;
        m_promptScroll = 0.0f;
    }
    bool IsTimed() const { return m_needsButton == 0 || m_duration > 0.0f; }
};

extern "C" {
void SetPosition__16CVexxTextMessageFff(CVexxTextMessage*, float, float);
int InputButtonCanRespond__16CVexxTextMessageFi(CVexxTextMessage*, int);

void Update__16CVexxTextMessageFf(CVexxTextMessage* self, float elapsed) {
    Update__6CActorFf((CActor*)self, elapsed);
    CActor* owner = self->m_owner;
    if (self->m_waiting || (self->m_shown == self->m_length && !self->IsTimed() && !self->m_isMenu)) {
        float step = owner->m_scrollStep;
        self->m_promptScroll += step;
    }
    if (self->m_topLine + self->m_visibleLines < self->m_lineCount
        && (self->m_scrolling || self->m_line > self->m_topLine + self->m_visibleLines)) {
        int top = self->m_topLine;
        self->m_scroll += elapsed * 120.0f;
        self->m_topLine = (int)(self->m_scroll / self->m_lineHeight);
        if (self->m_topLine - top > 1) {
            self->m_topLine = top + 1;
            self->m_scroll = self->m_topLine * self->m_lineHeight;
        }
        if (!self->m_scrolling && self->m_scroll > self->m_topLine * self->m_lineHeight) {
            self->m_scroll = self->m_topLine * self->m_lineHeight;
        }
        if (self->m_line < self->m_topLine + self->m_visibleLines - 1) {
            self->m_scrolling = 0;
            self->m_scroll = self->m_topLine * self->m_lineHeight;
        }
    }
    SetPosition__16CVexxTextMessageFff(self, owner->m_274, owner->m_278);
    self->m_age += elapsed;
    self->m_clock += elapsed;
    if (self->m_age > 0.5f && self->m_shown < self->m_length) {
        int running = 1;
        if (self->m_text[self->m_shown] == 7) {
            self->m_waiting = 1;
            if (owner->HasControl() && owner->Pressed(0x1000)) {
                self->ResumeText();
                owner->m_268 = 0;
                CTextMessageEvent event;
                event.m_code = 2;
                for (CConstDeepIterator it(self->m_level->m_actors); it.IsValid(); ++it) {
                    it->OnEvent(50, 0, &event);
                }
            }
            running = 0;
        } else {
            float t = self->m_charTime;
            if (self->m_fast) {
                self->m_charTime = t + elapsed * 4.0f;
            } else {
                self->m_charTime = t + elapsed;
            }
        }
        while (self->m_charTime >= 0.05f && running && self->m_shown < self->m_length) {
            self->m_charTime -= 0.05f;
            if (self->m_shown < self->m_length && self->m_text[self->m_shown] == 10) {
                if (self->m_line < self->m_topLine + self->m_visibleLines - 1) {
                    if (running) {
                        self->m_shown++;
                        self->m_line++;
                    }
                } else {
                    self->m_scrolling = 1;
                    running = 0;
                }
            }
            if (running) {
                int shown = self->m_shown;
                if (self->m_text[shown] != 7) {
                    self->m_charTimes[shown] = self->m_clock;
                    self->m_shown++;
                }
                if (self->m_shown < self->m_length && self->m_text[self->m_shown] == 7) {
                    CTextMessageEvent event;
                    event.m_code = 1;
                    for (CConstDeepIterator it(self->m_level->m_actors); it.IsValid(); ++it) {
                        it->OnEvent(50, 0, &event);
                    }
                    running = 0;
                }
            }
        }
    }
    if (self->m_shown == self->m_length && owner->HasControl()) {
        if (self->m_isMenu) {
            if (owner->Pressed(0x2000) && InputButtonCanRespond__16CVexxTextMessageFi(self, 4)) {
                self->m_choice = 4;
            }
            if (owner->Pressed(0x1000) && InputButtonCanRespond__16CVexxTextMessageFi(self, 3)) {
                self->m_choice = 3;
            }
            if (owner->Pressed(0x800) && InputButtonCanRespond__16CVexxTextMessageFi(self, 2)) {
                self->m_choice = 2;
            }
            if (owner->Pressed(0x400) && InputButtonCanRespond__16CVexxTextMessageFi(self, 1)) {
                self->m_choice = 1;
            }
            if (self->m_choice) {
                self->m_done = 1;
                CTextMessageEvent event;
                event.m_code = 3;
                switch (self->m_choice) {
                case 1:
                    event.m_code = 3;
                    break;
                case 2:
                    event.m_code = 4;
                    break;
                case 3:
                    event.m_code = 5;
                    break;
                case 4:
                    event.m_code = 6;
                    break;
                }
                for (CConstDeepIterator it(self->m_level->m_actors); it.IsValid(); ++it) {
                    it->OnEvent(50, 0, &event);
                }
            }
        } else if (!self->IsTimed()) {
            if (owner->Pressed(0x1000)) {
                self->m_done = 1;
            }
        } else {
            self->m_heldTime += elapsed;
            if (self->m_heldTime >= self->m_duration) {
                self->m_done = 1;
            }
        }
    }
}
}
