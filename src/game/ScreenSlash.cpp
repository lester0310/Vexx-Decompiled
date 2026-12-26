// Vexx (GJXP51) - CScreenSlash: an actor that is drawn late. It adds nothing else to CActor in this version.
// Range: 0x8015EE80 - 0x8015EFA4 (292 bytes, 6 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x802758A8-0x80275940. Class and function names are from the PS2 build.
#include "game/actor.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802758A8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802758D4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802758F0[] = "Filename not saved in release builds.";
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80275918[] = "Blocking on an async load for CRC=%x.\n";
}

class CScreenSlash : public CActor {
public:
    // INFERRED: the template. GCC would keep a separate copy of a plain inline constructor next to the method table, and retail has none. The PS2 build has the
    // ordinary constructor. A port should use that: CScreenSlash(const char* name, const char* className, const char* geometryFileName).
    template <class Name>
    CScreenSlash(Name name, Name className, Name geometryFileName) : CActor(name, className, geometryFileName) {}
    virtual void Update(float time);
    virtual void Render();
    virtual const matrix4& RenderMatrix(matrix4& matrix) const;
    virtual void Setup();
    virtual ~CScreenSlash();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

// 0x8015EE80 (56 bytes)
void CScreenSlash::Setup() {
    SetRenderOrder(113);
    CActor::Setup();
}

// 0x8015EEB8 (32 bytes)
void CScreenSlash::Update(float time) { CActor::Update(time); }

// 0x8015EED8 (32 bytes)
void CScreenSlash::Render() { CActor::Render(); }

// 0x8015EEF8 (32 bytes)
const matrix4& CScreenSlash::RenderMatrix(matrix4& matrix) const { return CActor::RenderMatrix(matrix); }

// 0x8015EF18 (48 bytes)
CScreenSlash::~CScreenSlash() {}

// 0x8015EF48 (92 bytes)
CActor* CScreenSlash::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CScreenSlash(name, className, geometryFileName);
}
