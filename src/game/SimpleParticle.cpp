// Vexx (GJXP51) - CSimpleParticle: constructor and destructor
// Range: 0x800A5860 - 0x800A589C (60 bytes, 2 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80265B38-0x80265BD0.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80265B38[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80265B64[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80265B80[] = "Filename not saved in release builds.";
// The same for the functions that wait for a resource
extern const char lbl_80265BA8[] = "Blocking on an async load for CRC=%x.\n";

class CSimpleParticle {
public:
    CSimpleParticle();
    ~CSimpleParticle();

    int unknown0[2];
    unsigned int m_flag0 : 1;  // 8
    unsigned int m_flag1 : 1;
    unsigned int m_flags : 30;
};

CSimpleParticle::CSimpleParticle() { m_flag1 = 0; }

CSimpleParticle::~CSimpleParticle() {}
