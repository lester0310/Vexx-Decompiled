// Vexx (GJXP51) - CWindShip: its time runs faster with a value of the joystick
// INFERRED: the file name, from the class.
// Range: 0x801E65D8 - 0x801E6718.
#include "game/creature_helper_types.hpp"

extern "C" {
void* Joystick__6CActorFv(CActor*);
float JoystickButtonValue__13CInputManagerFiUi(int joystick, int button);
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802870F4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287120[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028713C[] = "Filename not saved in release builds.";
extern const float lbl_80287164 = 0.0f;
extern const char lbl_80287168[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" const void* const kTable[] __asm__("_vt.9CWindShip");  // the method table that the compiler makes in this file

// Nothing reads it. INFERRED: the name and the type
static struct CSmallOwner {
    CSmallOwner() : m_object(0) {}

    void* m_object;
} s_owner;

// The pragmas make this file the home of the inline functions of the class.
#pragma implementation
#pragma interface

class CWindShip : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);
    virtual ~CWindShip();  // the compiler made it, in another file
};

// The time goes faster while the button is held.
inline void CWindShip::Update(float time) {
    int active = 0;
    if (m_joystick && JoystickIsActive())
        active = 1;
    if (active) {
        CJoystick* joystick = static_cast<CJoystick*>(Joystick__6CActorFv(this));
        float scale = JoystickButtonValue__13CInputManagerFiUi(joystick->m_number, 128);
        time *= scale + scale + 1.0f;
    }
    CActor::Update(time);
}

// The constructor is written out: in the class it would leave a copy of itself here, which the original linker removed.
// Port: use `return new CWindShip(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) {}
inline CActor* CWindShip::Make(const char* name, const char* className, const char* geometryFileName) {
    CWindShip* self = static_cast<CWindShip*>(operator new(sizeof(CWindShip)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kTable);
    return self;
}
