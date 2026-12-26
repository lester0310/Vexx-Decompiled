// Vexx (GJXP51) - CGameControllers: which controllers are connected, used, disabled and allowed to rumble
// INFERRED: the file name, from the class.
// Range: 0x80044618 - 0x80044A4C. Owns .rodata 0x80259A10-0x80259A5C, so the constants must stay literals.
#include "game/x_vector.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const float lbl_8025999C = 0.0f;
extern const char lbl_802599A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802599CC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802599E8[] = "Filename not saved in release builds.";
}

// One entry of the joystick table, filled in by the platform code.
struct JoystickState {
    int connected;                  // 0
    int unknown4[5];
    int held;                       // 24
    int unknown28[14];
};

class CPs2Joystick {
public:
    enum Number { kCount = 8 };
    int unknown0;
    int index;                      // 4
    void Select(int number) { index = number; }
    static int Mask(int number) { return 1 << number; }
};

class CCamera;
struct CGame {
    int unknown0[2];
    x_std::vector<CCamera*> levels; // 8
};

extern "C" {
extern JoystickState m_joystick__13CInputManager[];
extern CGame* _g_Game;
int Flags__6CLevelCFv(CCamera*);
void RumbleStop__13CInputManagerFi(int number);       // KillRumble
void RumblePause__13CInputManagerFi(int number);       // PauseRumble
void RumbleResume__13CInputManagerFi(int number);       // ResumeRumble
}

static inline float Clamp(float value, float low, float high) {
    if (value <= low)
        return low;
    if (value >= high)
        return high;
    return value;
}

class CGameControllers {
public:
    int connected;                  // 0
    int used;                       // 4
    int disabled;                   // 8
    int rumbleDisabled;             // 12
    float rumbleIntensity;          // 16
    float idleTime;                 // 20: seconds without input
    float activity;                 // 24: 1 until the controllers are idle for two seconds, then down to 0

    bool IsUsed(int number) const {
        bool result = true;
        if (!(used & CPs2Joystick::Mask(number)))
            result = false;
        return result;
    }
    void EnableAllRumbles();
    void DisableAllRumbles();
};

extern "C" {
// CGameControllers::Update
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void Update__16CGameControllersFf(CGameControllers* self, float elapsed) {
    int otherInput = 0;
    int usedInput = 0;
    self->connected = 0;
    self->idleTime += elapsed;
    for (int i = 0; i < CPs2Joystick::kCount; i++) {
        if (m_joystick__13CInputManager[i].connected) {
            CPs2Joystick joystick;
            self->connected |= CPs2Joystick::Mask(i);
            joystick.Select(i);
            if (m_joystick__13CInputManager[i].held) {
                if (self->IsUsed(i))
                    usedInput = 1;
                else
                    otherInput = 1;
            }
        }
    }
    if (usedInput || (otherInput && (int)_g_Game->levels.size() > 0 && (Flags__6CLevelCFv(_g_Game->levels[_g_Game->levels.size() - 1]) & 2)))
        self->idleTime = 0.0f;
    if (self->idleTime < 2.0f)
        self->activity = 1.0f;
    else if (self->idleTime > 5.0f)
        self->activity = 0.0f;
    else
        self->activity = (5.0f - self->idleTime) / 3.0f;
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80259A24[] = "Blocking on an async load for CRC=%x.\n";

// CGameControllers::CGameControllers
CGameControllers* __ct__16CGameControllersFv(CGameControllers* self) {
    self->connected = 0;
    self->used = 0;
    self->disabled = 0;
    self->rumbleDisabled = 0;
    self->rumbleIntensity = 1.0f;
    self->idleTime = 0.0f;
    self->activity = 1.0f;
    return self;
}

// CGameControllers::NumberOfConnectedControllers
int NumberOfConnectedControllers__16CGameControllersCFv(const CGameControllers* self) {
    int count = 0;
    for (unsigned int bits = self->connected; bits; bits >>= 1)
        if (bits & 1)
            count++;
    return count;
}

// CGameControllers::SetUsed
// Name INFERRED (not recovered): describes what the code does.
void SetUsed__16CGameControllersFii(CGameControllers* self, int number, int use) {
    if (use)
        self->used |= 1 << number;
    else
        self->used &= ~(1 << number);
}

// CGameControllers::SetAllNotUsed
void SetAllNotUsed__16CGameControllersFv(CGameControllers* self) { self->used = 0; }

// CGameControllers::SetAllUsed
void SetAllUsed__16CGameControllersFv(CGameControllers* self) { self->used = 0x7FFFFFFF; }

// CGameControllers::Disable
// Name INFERRED (not recovered): describes what the code does.
void Disable__16CGameControllersFii(CGameControllers* self, int number, int disable) {
    if (disable)
        self->disabled |= 1 << number;
    else
        self->disabled &= ~(1 << number);
}

// CGameControllers::Enable
// Name INFERRED (not recovered): describes what the code does.
void Enable__16CGameControllersFii(CGameControllers* self, int number, int enable) {
    if (enable)
        self->disabled &= ~(1 << number);
    else
        self->disabled |= 1 << number;
}

// CGameControllers::EnableAll
void EnableAll__16CGameControllersFv(CGameControllers* self) { self->disabled = 0; }

// CGameControllers::DisableAll
void DisableAll__16CGameControllersFv(CGameControllers* self) { self->disabled = 0x7FFFFFFF; }
}

void CGameControllers::EnableAllRumbles() { rumbleDisabled = 0; }

void CGameControllers::DisableAllRumbles() { rumbleDisabled = 0x7FFFFFFF; }

extern "C" {
// CGameControllers::PauseAllRumbles
void PauseAllRumbles__16CGameControllersFv(CGameControllers*) {
    for (int i = 0; i < CPs2Joystick::kCount; i++)
        if (m_joystick__13CInputManager[i].connected)
            RumblePause__13CInputManagerFi(i);
}

// CGameControllers::ResumeAllRumbles
void ResumeAllRumbles__16CGameControllersFv(CGameControllers*) {
    for (int i = 0; i < CPs2Joystick::kCount; i++)
        if (m_joystick__13CInputManager[i].connected)
            RumbleResume__13CInputManagerFi(i);
}

// CGameControllers::KillAllRumbles
void KillAllRumbles__16CGameControllersFv(CGameControllers*) {
    for (int i = 0; i < CPs2Joystick::kCount; i++)
        if (m_joystick__13CInputManager[i].connected)
            RumbleStop__13CInputManagerFi(i);
}

// CGameControllers::FindController: the first controller in use
int FindController__16CGameControllersFUi(const CGameControllers* self) {
    int result = CPs2Joystick::kCount;
    int found = 0;
    for (int i = 0; !found && i < CPs2Joystick::kCount; i++) {
        if (self->used & CPs2Joystick::Mask(i)) {
            found = 1;
            result = i;
        }
    }
    return result;
}

// CGameControllers::SetRumbleIntensity
void SetRumbleIntensity__16CGameControllersFf(CGameControllers* self, float intensity) {
    self->rumbleIntensity = Clamp(intensity, 0.0f, 1.0f);
}
}
