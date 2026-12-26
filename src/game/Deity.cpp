// Deity, 0x800DDBA4 - 0x800DDCA0.
// INFERRED: the file name, from the class.
struct Level;
struct Actor { char field0[88]; Level* level; char field5C[516]; const void* methods; int field264; };
struct Deity : Actor { int state[1]; };
struct Parser;
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268764[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268790[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802687AC[] = "Filename not saved in release builds.";

Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __ct__16CLevelPropertiesFv(int*);
int ParseProperty__16CLevelPropertiesFR15CTextFileParser(int*, Parser*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
void SetRendered__6CActorFi(Actor*, int);
void SetDeity__6CLevelFP6CDeity(Level*, Deity*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Actor*, int);
extern const char __vt__6CDeity[], m_dynamic_cast_info__6CActor[];
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const void* lbl_802A6300 __attribute__((aligned(8))) = m_dynamic_cast_info__6CActor;  // the type information: the base class

// Name INFERRED (not recovered): describes what the code does.
const void* dynamic_cast_info__6CDeityCFv() { return &lbl_802A6300; }

Deity* __ct__6CDeityFPCcPCc(Deity* self, const char* name, const char* type) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, 0);
    self->methods = __vt__6CDeity;
    __ct__16CLevelPropertiesFv(self->state);
    SetRendered__6CActorFi(self, 0);
    return self;
}

int ParseProperty__6CDeityFR15CTextFileParser(Deity* self, Parser* parser) {
    int found = 0;
    if (ParseProperty__16CLevelPropertiesFR15CTextFileParser(self->state, parser) || ParseProperty__6CActorFR15CTextFileParser(self, parser)) found = 1;
    return found;
}

void HandleBeingAddedToLevel__6CDeityFv(Deity* self) {
    SetDeity__6CLevelFP6CDeity(self->level, self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

// A constant that no function here reads: it belongs to a function that the original linker removed.
extern const float lbl_802687D4[] = {0.0f};
// String of the inline functions that wait for a resource.
extern const char lbl_802687D8[] = "Blocking on an async load for CRC=%x.\n";
}
