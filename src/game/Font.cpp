// CFont (0x800B17F8-0x800B2C2C): text on the screen. Print calls store the text and an entry each; Render draws the entries of a level.
// Method names and argument types are from the PS2 release; field names are guesses.
struct uvrect { float left, top, right, bottom; };
struct glyphsize { float width, height; };

struct vector2 {
    float x, y;
    vector2() {}
    void Set(float newX, float newY) { x = newX; y = newY; }
};

struct vector3 {
    float x, y, z;
    vector3() {}
    void Set(float newX, float newY, float newZ) { x = newX; y = newY; z = newZ; }
};

struct color {
    unsigned char r, g, b, a;
    color() {}
};

#include "game/level.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_80266CA0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266CCC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266CE8[] = "Filename not saved in release builds.";
extern const char lbl_80266D10[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80266D38[] = "Debug";
extern const char lbl_80266D40[] = "Neil";
extern const char lbl_80266D48[] = "Jay";
extern const char lbl_80266D4C[] = "Jonny";
extern const char lbl_80266D54[] = "Jim";
extern const char lbl_80266D58[] = "Matt";
extern const char lbl_80266D60[] = "John";
extern const char lbl_80266D68[] = "Jon";
extern const char lbl_80266D6C[] = "Chuck";
extern const char lbl_80266D74[] = "Steve";
extern const char lbl_80266D7C[] = "Rich";
extern const char lbl_80266D84[] = "Dave";
extern const char lbl_80266D8C[] = "Bruce";
extern const char lbl_80266D94[] = "JeffB";
extern const char lbl_80266D9C[] = "JeffP";
extern const char lbl_80266DA4[] = "Brand";
extern const char lbl_80266DAC[] = "Dguzman";
extern const char lbl_80266DB4[] = "Kris";
extern const char lbl_80266DBC[] = "Darrin";
extern const char lbl_80266DC4[] = "z:\\Jason";
extern const char lbl_80266DD0[] = "HDan";
extern const char lbl_80266DD8[] = "Kevin";
extern const char lbl_80266DE0[] = "Load";
extern const char lbl_80266DE8[] = "Links";
extern const char lbl_80266DF0[] = "Narrative";
extern const float lbl_80266DFC = 0.0f;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80266E00[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266E2C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266E48[] = "Filename not saved in release builds.";
}

namespace x_std {
class string {
public:
    char* data;

    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");

    string() : data(m_EmptyData) {}
    ~string() {
        if (data != m_EmptyData)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    void reserve(unsigned int size) __asm__("reserve__Q25x_std6stringFUi");
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    string& append(const char* text, unsigned int length) __asm__("append__Q25x_std6stringFPCcUi");
};
}

class view {
public:
    // 440 bytes, aligned to 8: retail puts s_view at 0x80309C20 and leaves 4 bytes free before it.
    long long field0[55];

    view() __asm__("__ct__4viewFv");
    ~view();
    void SetZLimits(float nearest, float farthest) __asm__("SetZLimits__4viewff");
    void SetViewport(int left, int top, int right, int bottom) __asm__("SetViewport__4viewiiii");
    void GetViewport(int& left, int& top, int& right, int& bottom) const __asm__("GetViewport__C4viewRiN31");
    void Apply() __asm__("ENG_SetActiveView__FRC4view");
};

class Iff {
public:
    char field0[1060];

    Iff(const char* name) __asm__("__ct__3IffFPCc");
    ~Iff();
    int seekForm(const char* name, int report) __asm__("seekForm__3IffFPCci");
    int seekChunk(const char* name, int report) __asm__("seekChunk__3IffFPCci");
    void exitForm() __asm__("exitForm__3IffPointer");
    void exitChunk() __asm__("exitChunk__3IffFv");
    int chunkLength() __asm__("chunkLength__3IffFv");
    int readMisc(void* to, int size) __asm__("readMisc__3IffFPvi");
    int readString(char* to, int count) __asm__("readString__3IffFPci");
};

class CFogManagerFields {
public:
    char field0[68];
};
class CFogManager : public CFogManagerFields {
public:
    virtual void Virtual8();
    virtual void Virtual16();
    virtual void Deactivate();  // INFERRED name
};

class CMaterialManagerFields {
public:
    char field0[12620];
};
class CMaterialManager : public CMaterialManagerFields {
public:
    virtual void Virtual8();
    virtual void Virtual16();
    virtual void Virtual24();
    virtual void Virtual32();
    virtual void Virtual40();
    virtual void Virtual48();
    virtual void Virtual56();
    virtual void Virtual64();
    virtual void Virtual72();
    virtual void Use(int material, int, int, float);  // INFERRED name
    void DeleteMaterial(int material);
    int Load(const char* name, int, int) __asm__("LoadImageFile__16CMaterialManagerFPCcPiPi");
};

class CGame {
public:
    const char* DataFileName(const char* name) __asm__("DataFileName__5CGameCFPCc");
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");
};

class CDebugIF {
public:
    static void Print(void* self, int level, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

class CFont;

// CPrintParameters::flags: the parameters that are given; the others get the values of the font.
enum { kColor = 1, kLength = 2, kScale = 4, kViewport = 8, kView = 16, kLevel = 32, kLower = 64, kAll = 47 };

struct CPrintParameters {
    int flags;
    float x;
    float y;
    int length;
    color upper;            // 16
    float scaleX;           // 20
    float scaleY;
    int top;                // 28: part of the screen
    int bottom;
    int left;
    int right;
    const view* source;     // 44: x and y are relative to its viewport
    const CLevel* level;    // 48
    color lower;            // 52
    int hasLower;           // 56

    CPrintParameters() {}
    CPrintParameters(float newX, float newY, int newLength, float newScaleX, float newScaleY, int newLeft, int newTop, int newRight,
                     int newBottom, const color& newUpper, const color* newLower) {
        flags = kAll;
        x = newX;
        y = newY;
        length = newLength;
        scaleX = newScaleX;
        scaleY = newScaleY;
        top = newTop;
        bottom = newBottom;
        left = newLeft;
        right = newRight;
        upper = newUpper;
        source = 0;
        level = 0;
        if (newLower) {
            hasLower = 1;
            lower = *newLower;
        } else {
            hasLower = 0;
            lower = newUpper;
        }
    }
    // The same with a level, for text in a view. INFERRED
    CPrintParameters(float newX, float newY, int newLength, float newScaleX, float newScaleY, int newLeft, int newTop, int newRight,
                     int newBottom, const CLevel* newLevel, color newUpper, const color* newLower) {
        flags = kAll;
        x = newX;
        y = newY;
        length = newLength;
        scaleX = newScaleX;
        scaleY = newScaleY;
        top = newTop;
        bottom = newBottom;
        left = newLeft;
        right = newRight;
        upper = newUpper;
        source = 0;
        level = newLevel;
        if (newLower) {
            hasLower = 1;
            lower = *newLower;
        } else {
            hasLower = 0;
            lower = newUpper;
        }
    }
};

// One printed text.
struct CEntry {
    const CFont* font;
    float x;
    float y;
    int start;              // 12: in the text of all entries
    color upper;            // 16
    color lower;            // 20
    float scaleX;           // 24
    float scaleY;
    int top;                // 32
    int bottom;
    int left;
    int right;
    const CLevel* level;    // 48
    int field52;
};

struct CEntryAllocator {
    CEntryAllocator() {}
};
class CEntryVector {
public:
    int allocator;
    CEntry* first;
    CEntry* last;
    CEntry* limit;

    CEntryVector(const CEntryAllocator& allocator = CEntryAllocator()) __asm__("__ct__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FRCQ25x_std26allocator_Q25CFont6CEntry_");
    ~CEntryVector();
    void resize(unsigned int count, const CEntry& value = CEntry()) __asm__("resize__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FUiQ25CFont6CEntry");
    unsigned int size() const { return last - first; }
    CEntry& operator[](int index) { return first[index]; }
};

// The method table is in another place in retail, so the class itself is only an interface here.
#pragma implementation
#pragma interface

class CFont {
public:
    x_std::string name;
    int material;       // 4
    unsigned int count; // 8: of characters
    uvrect* uvs;
    glyphsize* sizes;
    color upper;        // 20
    color lower;        // 24

    static void Install();
    static void Remove();
    static void Render(const CLevel* level, int clear);
    CFont(const char* name);
    virtual ~CFont();
    void Initialize();
    void Destroy();
    static void BufferPrint(const CFont* font, const char* text, const CPrintParameters& parameters);
    void ActualPrint(const CEntry& entry, int length) const;
    void Load(const char* name);
    void PrintString(float x, float y, const char* text, float scaleX, float scaleY, int left, int top, int right, int bottom) const;
    void PrintString(float x, float y, const char* text, color upper, float scaleX, float scaleY, int left, int top, int right, int bottom,
                     const color* lower) const;
    void PrintString(const view& source, float x, float y, const char* text, float scaleX, float scaleY, int left, int top, int right,
                     int bottom, const color* upper, const color* lower) const;
    void PrintString(const char* text, const CPrintParameters& parameters) const;
    float Width(const char* text) const;
    void GetSize(const char* text, float& width, float& height) const;
    float Width(const char* text, int length) const;

    static x_std::string* m_stringBuffer;  // text of all entries
    static CEntryVector* m_entryList;  // entries
    static int m_stringBufferOffset;  // length of the text
    static int m_entryListOffset;  // number of entries
};

#pragma implementation
#pragma interface

extern "C" {
void ENG_GetResolution__FRiRi(int& width, int& height);
void DRAW_SetMode__FUi(unsigned int mode);  // DRAW_SetMode
void DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(int count, const vector3* positions, const color* colors, const vector2* uvs, int, int);
unsigned int x_strlen__FPCc(const char* text);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

extern CFogManager* _g_pFogManager;
extern CMaterialManager* _g_pMaterialManager;
extern CGame* _g_Game;
extern char lbl_80309C01[];           // object for debug messages
}

x_std::string* CFont::m_stringBuffer;
CEntryVector* CFont::m_entryList;
int CFont::m_stringBufferOffset;
int CFont::m_entryListOffset;
static view s_view;

void CFont::Install() {
    m_stringBuffer = new x_std::string;
    m_stringBuffer->reserve(2048);
    m_stringBufferOffset = 0;
    m_entryList = new CEntryVector;
    m_entryList->resize(192);
    m_entryListOffset = 0;
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    s_view.SetZLimits(0.5f, 10000.0f);
    s_view.SetViewport(0, 0, width, height);
}

inline void CFont::Remove() {
    delete m_stringBuffer;
    m_stringBuffer = 0;
    m_stringBufferOffset = 0;
    delete m_entryList;
    m_entryList = 0;
    m_entryListOffset = 0;
}

void CFont::Render(const CLevel* level, int clear) {
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    int material = -1;
    if (m_entryListOffset > 0) {
        if (_g_pFogManager)
            _g_pFogManager->Deactivate();
        s_view.Apply();
        DRAW_SetMode__FUi(0x05353333);
        for (int i = 0; i < m_entryListOffset; i++) {
            const CEntry& entry = (*m_entryList)[i];
            const CEntry& next = (*m_entryList)[i + 1];
            if (entry.font && entry.level == level) {
                if (entry.font->material != material) {
                    material = entry.font->material;
                    _g_pMaterialManager->Use(material, 0, 0, 0.0f);
                }
                entry.font->ActualPrint(entry, next.start - entry.start);
            }
        }
        DRAW_SetMode__FUi(0x05335335);
        s_view.SetViewport(0, 0, width, height);
        s_view.Apply();
    }
    if (clear) {
        *m_stringBuffer = "";
        m_stringBufferOffset = 0;
        m_entryListOffset = 0;
    }
}

inline CFont::CFont(const char* name) {
    Initialize();
    Load(name);
}

inline CFont::~CFont() { Destroy(); }

void CFont::Initialize() {
    material = -1;
    count = 0;
    uvs = 0;
    sizes = 0;
    int white = -1;
    upper.r = white;
    upper.g = white;
    upper.b = white;
    upper.a = white;
    lower.r = white;
    lower.g = white;
    lower.b = white;
    lower.a = white;
}

inline void CFont::Destroy() {
    _g_pMaterialManager->DeleteMaterial(material);
    material = -1;
    delete[] uvs;
    delete[] sizes;
    Initialize();
}

void CFont::BufferPrint(const CFont* font, const char* text, const CPrintParameters& parameters) {
    if (font && text && *text && parameters.length > 0) {
        if (m_entryListOffset + 1 >= m_entryList->size())
            m_entryList->resize(m_entryList->size() + 192);
        CEntry& entry = (*m_entryList)[m_entryListOffset];
        entry.font = font;
        entry.x = parameters.x;
        entry.y = parameters.y;
        entry.start = m_stringBufferOffset;
        entry.upper = parameters.upper;
        entry.scaleX = parameters.scaleX;
        entry.scaleY = parameters.scaleY;
        entry.left = parameters.left;
        entry.top = parameters.top;
        entry.right = parameters.right;
        entry.bottom = parameters.bottom;
        entry.level = parameters.level;
        entry.lower = parameters.lower;
        if ((parameters.flags & kView) && parameters.source) {
            int left, top, right, bottom;
            parameters.source->GetViewport(left, top, right, bottom);
            entry.x += left;
            entry.y += top;
        }
        m_entryListOffset++;
        m_stringBuffer->append(text, parameters.length);
        m_stringBufferOffset += parameters.length;
        (*m_entryList)[m_entryListOffset].start = m_stringBufferOffset;
    }
}

void CFont::ActualPrint(const CEntry& entry, int length) const {
    enum { kQuads = 64, kVertices = kQuads * 6 };
    int left = entry.left;
    int top = entry.top;
    int right = entry.right;
    int bottom = entry.bottom;
    if (left || top || right || bottom) {
        s_view.SetViewport(left, top, right, bottom);
        s_view.Apply();
        DRAW_SetMode__FUi(0x05353333);
    } else {
        ENG_GetResolution__FRiRi(right, bottom);
        left = 0;
        s_view.SetViewport(0, 0, right, bottom);
        s_view.Apply();
        DRAW_SetMode__FUi(0x05553333);
    }
    float start = entry.x;
    float x = start;
    float y = entry.y;
    const char* text = m_stringBuffer->data + entry.start;
    color upper = entry.upper;
    color lower = entry.lower;
    if (entry.level) {
        float opacity = entry.level->m_opacity;
        if (opacity != 1.0f) {
            upper.a = static_cast<int>(upper.a * opacity);
            lower.a = static_cast<int>(lower.a * opacity);
        }
    }
    vector3 positions[kVertices];
    vector2 uv[kVertices];
    color colors[kVertices];
    int done = 0;
    while (length > 0) {
        const unsigned char* from = reinterpret_cast<const unsigned char*>(text) + done;
        int part = length > kQuads ? kQuads : length;
        int next = done + part;
        length -= part;
        int vertex = 0;
        int quads = 0;
        for (int i = 0; i < part; i++, from++) {
            int letter = *from;
            if (letter > static_cast<int>(count)) {
                _g_Game->LogWarning("Unprintable character 'x%02x'", letter);
                letter = '?';
            }
            if (letter != '\n') {
                float areaLeft = uvs[letter].left;
                float areaTop = uvs[letter].top;
                float areaRight = uvs[letter].right;
                float areaBottom = uvs[letter].bottom;
                float width = sizes[letter].width * entry.scaleX;
                float height = sizes[letter].height * entry.scaleY;
                int hidden = 0;
                if (x > right || x + width < left || y > bottom || y + height < top)
                    hidden = 1;
                float nextX = x + width;
                if (!hidden) {
                    float nextY = y + height;
                    positions[vertex].x = x;
                    positions[vertex].y = y;
                    positions[vertex].z = 1.0f;
                    uv[vertex].x = areaLeft;
                    uv[vertex].y = areaTop;
                    colors[vertex] = upper;
                    positions[vertex + 1].x = nextX;
                    positions[vertex + 1].y = y;
                    positions[vertex + 1].z = 1.0f;
                    uv[vertex + 1].x = areaRight;
                    uv[vertex + 1].y = areaTop;
                    colors[vertex + 1] = upper;
                    positions[vertex + 2].x = nextX;
                    positions[vertex + 2].y = nextY;
                    positions[vertex + 2].z = 1.0f;
                    uv[vertex + 2].x = areaRight;
                    uv[vertex + 2].y = areaBottom;
                    colors[vertex + 2] = lower;
                    positions[vertex + 3].x = x;
                    positions[vertex + 3].y = y;
                    positions[vertex + 3].z = 1.0f;
                    uv[vertex + 3].x = areaLeft;
                    uv[vertex + 3].y = areaTop;
                    colors[vertex + 3] = upper;
                    positions[vertex + 4].x = nextX;
                    positions[vertex + 4].y = nextY;
                    positions[vertex + 4].z = 1.0f;
                    uv[vertex + 4].x = areaRight;
                    uv[vertex + 4].y = areaBottom;
                    colors[vertex + 4] = lower;
                    positions[vertex + 5].x = x;
                    positions[vertex + 5].y = nextY;
                    positions[vertex + 5].z = 1.0f;
                    uv[vertex + 5].x = areaLeft;
                    uv[vertex + 5].y = areaBottom;
                    colors[vertex + 5] = lower;
                    vertex += 6;
                    quads++;
                }
                x = nextX;
            } else {
                x = start;
                y += sizes['A'].height * entry.scaleY;
            }
        }
        if (quads > 0)
            DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(quads * 6, positions, colors, uv, 0, 1);
        done = next;
    }
}

void CFont::Load(const char* fileName) {
    _g_pMaterialManager->DeleteMaterial(material);
    material = -1;
    delete[] uvs;
    delete[] sizes;
    Initialize();
    name = fileName;
    Iff* file = new Iff(_g_Game->DataFileName(fileName));
    file->seekForm("Font", 1);
    file->seekChunk("WDHT", 1);
    count = file->chunkLength() / sizeof(glyphsize);
    sizes = new glyphsize[count];
    file->readMisc(sizes, count * sizeof(glyphsize));
    file->exitChunk();
    file->seekChunk("UV", 1);
    if (file->chunkLength() != count * sizeof(uvrect))
        CDebugIF::Print(lbl_80309C01, -2, "Font::load chunkLength != sizeof(uv) (%d != %d)", file->chunkLength(), 4);
    uvs = new uvrect[count];
    file->readMisc(uvs, count * sizeof(uvrect));
    file->exitChunk();
    file->seekChunk("Txtr", 1);
    char texture[512];
    file->readString(texture, file->chunkLength());
    file->exitChunk();
    material = _g_pMaterialManager->Load(_g_Game->DataFileName(texture), 0, 0);
    file->exitForm();
    delete file;
}

inline void CFont::PrintString(float x, float y, const char* text, float scaleX, float scaleY, int left, int top, int right,
                               int bottom) const {
    BufferPrint(this, text, CPrintParameters(x, y, x_strlen__FPCc(text), scaleX, scaleY, left, top, right, bottom, upper, &lower));
}

inline void CFont::PrintString(float x, float y, const char* text, color newUpper, float scaleX, float scaleY, int left, int top, int right,
                               int bottom, const color* newLower) const {
    BufferPrint(this, text, CPrintParameters(x, y, x_strlen__FPCc(text), scaleX, scaleY, left, top, right, bottom, newUpper, newLower));
}

inline void CFont::PrintString(const view& source, float x, float y, const char* text, float scaleX, float scaleY, int left, int top,
                               int right, int bottom, const color* newUpper, const color* newLower) const {
    int viewLeft, viewTop, viewRight, viewBottom;
    source.GetViewport(viewLeft, viewTop, viewRight, viewBottom);
    x += viewLeft;
    y += viewTop;
    int length = x_strlen__FPCc(text);
    BufferPrint(this, text, CPrintParameters(x, y, length, scaleX, scaleY, left, top, right, bottom, 0, *(newUpper ? newUpper : &upper), newLower ? newLower : &lower));
}

// Constant of a function that the original linker removed; nothing reads it.
extern const float lbl_80266F04 = 0.0f;

void CFont::PrintString(const char* text, const CPrintParameters& parameters) const {
    bool noColor = !(parameters.flags & kColor);
    bool noLower = !(parameters.flags & kLower);
    bool noLength = !(parameters.flags & kLength);
    bool noScale = !(parameters.flags & kScale);
    bool noViewport = !(parameters.flags & kViewport);
    bool noView = !(parameters.flags & kView);
    bool noLevel = !(parameters.flags & kLevel);
    CPrintParameters all;
    all.flags = kAll;
    all.flags |= noView ? parameters.flags & kView : 0;
    all.x = parameters.x;
    all.y = parameters.y;
    all.upper = noColor ? upper : parameters.upper;
    all.lower = noLower ? all.upper : parameters.lower;
    if (noLength)
        all.length = x_strlen__FPCc(text);
    else
        all.length = parameters.length;
    if (noScale) {
        all.scaleY = all.scaleX = 1.0f;
    } else {
        all.scaleX = parameters.scaleX;
        all.scaleY = parameters.scaleY;
    }
    if (noViewport) {
        all.top = 0;
        all.bottom = 0;
        all.left = 0;
        all.right = 0;
    } else {
        all.top = parameters.top;
        all.bottom = parameters.bottom;
        all.left = parameters.left;
        all.right = parameters.right;
    }
    all.source = noView ? 0 : parameters.source;
    all.level = noLevel ? 0 : parameters.level;
    BufferPrint(this, text, all);
}

// Constants of functions that the original linker removed; nothing reads them. The string is a debug message of a shared header.
extern const double lbl_80266F10 = 4503601774854144.0;  // 0x4330000080000000: conversion of an int
extern const char lbl_80266F18[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80266F40[4] = { 255.0f, 255.0f, 0.0f, 0.0f };

// The constants of the last three functions come after two more that nothing reads (0x80266F58, 0x80266F60). The compiler cannot put
// anything between the constants of inline functions, so this file owns the range up to there and reads the rest by their labels.
extern "C" {
extern const float lbl_80266F68;  // 0.0f
extern const float lbl_80266F6C;  // 0.0f
extern const float lbl_80266F78;  // 0.0f
}

inline float CFont::Width(const char* text) const {
    float width = lbl_80266F68;
    if (text) {
        for (; *text; text++) {
            unsigned int letter = static_cast<unsigned char>(*text);
            if (static_cast<int>(letter) > static_cast<int>(count))
                letter = '?';
            width += sizes[letter].width;
        }
    }
    return width;
}

inline void CFont::GetSize(const char* text, float& width, float& height) const {
    width = lbl_80266F6C;
    height = lbl_80266F6C;
    if (text) {
        float line = lbl_80266F6C;
        for (const char* p = text; *p; p++) {
            int letter = static_cast<unsigned char>(*p);
            if (letter > static_cast<int>(count))
                letter = '?';
            if (letter == '\n') {
                height += sizes['A'].height;
                width = max__H1Zf_5x_stdRCX01T1_RCX01(width, line);
                line = lbl_80266F6C;
            } else {
                line += sizes[letter].width;
            }
        }
        width = max__H1Zf_5x_stdRCX01T1_RCX01(width, line);
        height += sizes['A'].height;
    }
}

inline float CFont::Width(const char* text, int length) const {
    float width = lbl_80266F78;
    if (text) {
        for (; *text && length > 0; text++, length--) {
            int letter = static_cast<unsigned char>(*text);
            if (letter > static_cast<int>(count))
                letter = '?';
            width += sizes[letter].width;
        }
    }
    return width;
}
