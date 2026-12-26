// Vexx (GJXP51) - the calls of the particle system for swooshes
// Range: 0x800A589C - 0x800A58DC (64 bytes, 2 functions). INFERRED: the file name. Nothing in the retail game names this file.
// Owns .rodata 0x80265BD0-0x80265C18.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80265BD0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80265BFC[] = "OS HALTED in DebugHalt()\n";

class CActor;
class CSwoosh;
struct vector3;

class CSwooshSystem {
public:
    CSwoosh* NewSwoosh(const char* name, vector3* position, float* angles, vector3* velocity, float time, CActor* actor);
    void ObDied(CSwoosh* swoosh);
};

CSwoosh* SwooshNew(CSwooshSystem* system, const char* name, vector3* position, float* angles, vector3* velocity, float time, CActor* actor) {
    return system->NewSwoosh(name, position, angles, velocity, time, actor);
}

void SwooshWeDied(CSwooshSystem* system, CSwoosh* swoosh) { system->ObDied(swoosh); }
