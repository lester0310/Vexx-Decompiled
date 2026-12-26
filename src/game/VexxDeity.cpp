// Vexx (GJXP51) - CVexxDeity: the actor that rules a level in this game
// Range: 0x80159BE0 - 0x80159E28 (584 bytes, 4 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80274F1C-0x80274FD8.

struct Color {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    // INFERRED: the opaque value is -1, not 255.
    void Set(int newB0, int newB1, int newB2, int newB3) {
        b3 = newB3;
        b0 = newB0;
        b1 = newB1;
        b2 = newB2;
    }
    void SetFromU32(unsigned int raw) {
        b3 = raw >> 24;
        b2 = (raw & 0x00FF0000) >> 16;
        b1 = (raw & 0x0000FF00) >> 8;
        b0 = raw;
    }
};

struct CVexxDeity {
    char unknown0[608];
    const void* m_table;  // 608: the method table
    char unknown612[124];
    Color m_color;        // 736: "gdfi" in the level files
};

struct CHostInfo {
    int unknown0[4];
    int m_signal;         // 16
};
struct CGame {
    int unknown0[38];
    CHostInfo* m_host;    // 152
    int unknown156[5];
    void* m_histories;    // 176
};

class CTextFileParser {
public:
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1) SLOTS(2) SLOTS(3)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45)
#undef SLOTS
#undef SLOT
    virtual int GetHex(const char* name, unsigned int* value);  // 46. INFERRED: the name
};

struct CProperty {
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

extern "C" {
// The strings and the property list are at the end of the file.
extern const CProperty m_MemberProperties__10CVexxDeity[];
extern const char lbl_80274FA0[];  // "gdfi": a colour
extern const char lbl_80274FA8[];  // "version": the cause that writes the kind of the video signal into the history
extern const char FrontEndHistory__13ResourceNames[];
extern CGame* _g_Game;
extern const void* lbl_802A6300;           // of CDeity
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const void* m_dynamic_cast_info__10CVexxDeity __attribute__((aligned(8))) = &lbl_802A6300;  // the type information: the base class
extern const char __vt__10CVexxDeity[];

int x_stricmp__FPCcT0(const char*, const char*);
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int VideoSignal__9CHostInfoCFv(const CHostInfo*);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, int, int, int, int, int, int);
void HandleCause__6CActorFsP6CActorPCv(void*, int, void*, const char*);
void __ct__6CDeityFPCcPCc(CVexxDeity* self);

// 0x80159BE0 (284 bytes)
// Name INFERRED (not recovered): describes what the code does.
void HandleCause__10CVexxDeityFsP6CActorPCv(void* self, int cause, void* sender, const char* text) {
    if (cause == 6) {
        if (text != 0 && x_stricmp__FPCcT0(text, lbl_80274FA8) == 0) {
            int item = FindHistoryItem__10CHistoriesCFPCcUs(_g_Game->m_histories, FrontEndHistory__13ResourceNames, 9);
            if (VideoSignal__9CHostInfoCFv(_g_Game->m_host) == 0) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 0, 0, 0, 1, 0);
            } else if (_g_Game->m_host->m_signal == 4) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 2, 0, 0, 1, 0);
            } else {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 1, 0, 0, 1, 0);
            }
        }
        HandleCause__6CActorFsP6CActorPCv(self, cause, sender, text);
    } else {
        HandleCause__6CActorFsP6CActorPCv(self, cause, sender, text);
    }
}

// 0x80159CFC (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
void* dynamic_cast_info__10CVexxDeityCFv() { return &m_dynamic_cast_info__10CVexxDeity; }

// 0x80159D08 (88 bytes)
CVexxDeity* __ct__10CVexxDeityFPCcPCc(CVexxDeity* self) {
    __ct__6CDeityFPCcPCc(self);
    self->m_table = __vt__10CVexxDeity;
    self->m_color.Set(0, 0, 0, -1);
    return self;
}

int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* self, const CProperty* properties);
int ParseProperty__6CDeityFR15CTextFileParser(CVexxDeity* self, CTextFileParser& parser);

// 0x80159D60 (200 bytes)
int ParseProperty__10CVexxDeityFR15CTextFileParser(CVexxDeity* self, CTextFileParser& parser) {
    int handled = 0;
    unsigned int raw;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, self, m_MemberProperties__10CVexxDeity) != 0) {
        handled = 1;
    } else if (parser.GetHex(lbl_80274FA0, &raw) != 0) {
        Color color;
        color.SetFromU32(raw);
        self->m_color = color;
        handled = 1;
    } else if (ParseProperty__6CDeityFR15CTextFileParser(self, parser) != 0) {
        handled = 1;
    }
    return handled;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80274F1C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80274F48[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80274F64[] = "Filename not saved in release builds.";
extern const char lbl_80274F8C[] = "";

extern const CProperty m_MemberProperties__10CVexxDeity[] = {{0, 0, 0, 0}};
extern const char lbl_80274FA0[] = "gdfi";
extern const char lbl_80274FA8[] = "version";
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80274FB0[] = "Blocking on an async load for CRC=%x.\n";
}
