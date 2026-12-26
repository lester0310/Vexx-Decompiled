// Vexx (GJXP51) - CWindShip: its time runs faster with a value of the joystick
// INFERRED: the file name, from the class.
// Range: 0x801E65D8 - 0x801E6718.
#include "game/creature_helper_types.hpp"

extern "C" {
void* Joystick__6CActorFv(CActor*);
float fn_800863AC(int joystick, int button);
extern const void* const __vt__9CWindShip[];  // CWindShip
extern int lbl_8031ECF0;
}

// 0x801E65D8
extern "C" void fn_801E65D8(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECF0 = 0;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802870F4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287120[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028713C[] = "Filename not saved in release builds.";
extern const float lbl_80287164 = 0.0f;
extern const char lbl_80287168[] = "Blocking on an async load for CRC=%x.\n";
}

// The time goes faster while the button is held.
void CWindShip::Update(float time) {
    int active = 0;
    if (m_joystick && JoystickIsActive())
        active = 1;
    if (active) {
        CJoystick* joystick = static_cast<CJoystick*>(Joystick__6CActorFv(this));
        float scale = fn_800863AC(joystick->m_number, 128);
        time *= scale + scale + 1.0f;
    }
    CActor::Update(time);
}

extern "C" {
CWindShip* Make__9CWindShipFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CWindShip* self = static_cast<CWindShip*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__9CWindShip);
    return self;
}

// 0x801E66EC
void fn_801E66EC() {
    fn_801E65D8(1, 65535);
}
}
