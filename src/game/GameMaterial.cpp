// Vexx (GJXP51) - CGameMaterial: a material with a noise value
// Range: 0x80163EFC - 0x80163FAC (176 bytes, 2 functions). The file name is from the PS2 build.
// Owns .rodata 0x80276BB0-0x80276C80, so the constants must stay literals.

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80276BB0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80276BDC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80276BF8[] = "";
extern const char lbl_80276BFC[] = "Filename not saved in release builds.";
}

struct CProperty {
    const char* m_name;
    int m_type;
    int m_offset;
    const float* m_scale;
};
extern "C" {
extern const CProperty MemberProperties__13CGameMaterial[] = {
    {"Noise", 13, 48, 0},
    {0, 0, 0, 0},
};

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80276C4C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80276C74 = 0.0f;  // of the separate copy of Initialize, which the original linker removed
}

class CMaterial {
public:
    CMaterial(const char* name);
    virtual ~CMaterial();

protected:
    char unknown0[44];
    // 44: the method table
};
// The method table is linked from the retail data section: the destructor is declared first and no file defines it.
class CGameMaterial : public CMaterial {
public:
    CGameMaterial(const char* name);
    virtual ~CGameMaterial();

    // INFERRED: retail loads the constant as it does for an expanded function
    void Initialize() { m_noise = 0.0f; }

    float m_noise;  // 48
};

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* object, const CProperty* properties);
int ParseProperty__9CMaterialFR15CTextFileParser(void*, void*);
}

// 0x80163EFC (72 bytes)
CGameMaterial::CGameMaterial(const char* name) : CMaterial(name) {
    Initialize();
}

extern "C" {
extern const float lbl_80276C7C = 0.0f;  // no code reads it

// 0x80163F44 (104 bytes)
int ParseProperty__13CGameMaterialFR15CTextFileParser(CGameMaterial* self, void* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__13CGameMaterial))
        parsed = 1;
    else if (ParseProperty__9CMaterialFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}
}
