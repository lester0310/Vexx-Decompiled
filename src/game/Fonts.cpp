// Vexx (GJXP51) - CFonts: the fonts that are loaded. The number of a font is its place in the list; 0 stands for no font
// INFERRED: the file name, from the class.
// Range: 0x80124384 - 0x80124704 (896 bytes, 5 functions). Built with -mps-float. Owns .rodata 0x8026E954-0x8026E9E8.
#include "game/text_file_parser.hpp"
#include "game/library_vector.hpp"

class CFont {
public:
    CFont(const char* fileName);
    const char* Name() const { return m_name; }

    const char* m_name;  // 0: an x_std::string
    int unknown4[6];
    // 28: the method table
    virtual ~CFont();
};
LIBRARY_VECTOR(CFontVector, CFont*, "Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__", "Q25x_std18allocator_P5CFont_", "P5CFont");

class CFonts {
public:
    CFonts();
    ~CFonts();
    int Add(const char* fileName);
    void AddListedFonts(const char* fileName);
    int FindFontId(const char* fileName) const;

    CFontVector m_fonts;
};

class CDebugIF;
class CGame {
public:
    static void NormalizePath(x_std::string& path);
    const char* DataFileName(const char* name) const;

    char unknown0[260];
    // 260: the method table
#define SLOTS(a, b, c, d, e) virtual void Slot##a(); virtual void Slot##b(); virtual void Slot##c(); virtual void Slot##d(); virtual void Slot##e();
    SLOTS(1, 2, 3, 4, 5) SLOTS(6, 7, 8, 9, 10) SLOTS(11, 12, 13, 14, 15) SLOTS(16, 17, 18, 19, 20) SLOTS(21, 22, 23, 24, 25)
    SLOTS(26, 27, 28, 29, 30) SLOTS(31, 32, 33, 34, 35)
#undef SLOTS
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual const char* ReplacementFont(const char* fileName, char* path) const;  // 39: for another language
};
extern "C" {
extern CGame* _g_Game;
extern CDebugIF lbl_80309C00;
void Print__7CDebugIFiPCce(CDebugIF*, int, const char*, ...);
void ReportSeriousError__5CGameFPCce(CGame*, const char*, ...);
void pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(CFontVector*);
}

// 0x80124384 (256 bytes)
// Loads the font, if it is not there already. Returns its number.
int CFonts::Add(const char* fileName) {
    int id = 0;
    if (fileName != 0 && fileName[0] != 0) {
        char buffer[260];
        x_std::string path = _g_Game->ReplacementFont(fileName, buffer);
        CGame::NormalizePath(path);
        id = FindFontId(path.data);
        if (id == 0) {
            id = m_fonts.size();
            CFont* font = new CFont(path.data);
            m_fonts.push_back(font);
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Loaded font: %s\n", path.data);
        }
    }
    return id;
}

// 0x80124484 (248 bytes)
// Loads every font that the text file names.
void CFonts::AddListedFonts(const char* fileName) {
    CPlainTextFileParser parser(_g_Game->DataFileName(fileName));
    if (!parser.HasFile()) {
        ReportSeriousError__5CGameFPCce(_g_Game, "Unable to load text fonts from '%s'", fileName);
    } else {
        x_std::string name;
        while (parser.GetNext(&name) != 0) {
            Add(name.data);
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Added font: %s\n", name.data);
        }
    }
}

// 0x8012457C (72 bytes)
CFonts::CFonts() { m_fonts.push_back(0); }

// 0x801245C4 (144 bytes)
CFonts::~CFonts() {
    while (m_fonts.end() > m_fonts.begin()) {
        delete m_fonts.back();
        pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(&m_fonts);
    }
}

// 0x80124654 (176 bytes)
int CFonts::FindFontId(const char* fileName) const {
    int id = 0;
    if (fileName != 0 && fileName[0] != 0) {
        int i = 1;
        while (id == 0 && i < m_fonts.size()) {
            if (x_stricmp(m_fonts[i]->Name(), fileName) == 0) id = i;
            i++;
        }
    }
    return id;
}

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_8026E99C[] = "";
extern const char lbl_8026E9A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E9CC[] = "OS HALTED in DebugHalt()\n";
}
