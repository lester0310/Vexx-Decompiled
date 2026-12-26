// Vexx (GJXP51) - CTextIterator: shows the texts of a group one after the other, forward or in a random order. Named causes control it.
// Range: 0x801A0618 - 0x801A0C3C (1572 bytes, 7 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x8027DC10-0x8027DDC8. Class and function names are from the PS2 build. Member names are descriptive.
#include "game/widget_class.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027DC10[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027DC3C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027DC58[] = "Filename not saved in release builds.";
extern const char lbl_8027DC80[] = "";
}

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};
class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties);
};

class CTextGroup {
public:
    int LastNumber() const;

    short m_id;  // 0
};
class CTextGroups {
public:
    CTextGroup* Find(const char* name) const;
    CTextGroup* Group(short id) const;
    const char* Text(unsigned int id) const;  // 0x80082BD8. Its name in the symbol list has CTextGroup, but it gets the groups
};
class CGame {
public:
    char unknown0[196];
    CTextGroups* m_textGroups;  // 196
};

// The number of a text: the group in the high half, the place in the group in the low half
class CTextId {
public:
    CTextId();
    void SetTextId(unsigned int id);
    void SetGroupId(short id);
    int ParseProperty(CTextFileParser& parser, const char* fileProperty, const char* textProperty);

    short Group() const { return m_group; }
    unsigned short Number() const { return m_number; }

    int unknown0;
    short m_group;            // 4
    unsigned short m_number;  // 6: the first one; 0 for 1
};

struct Allocator {
    Allocator() {}
};
// An x_std::vector<unsigned int>. The library has its functions.
class CTextIdList {
public:
    CTextIdList(const Allocator& allocator = Allocator());
    void clear();
    void reserve(unsigned int count);
    void push_back(const unsigned int& id);
    void pop_back();
    int empty() const { return m_last <= m_first; }
    unsigned int* begin() { return m_first; }
    unsigned int* end() { return m_last; }

    int m_allocator;
    unsigned int* m_first;
    unsigned int* m_last;
    unsigned int* m_end;
};

extern "C" {
extern CGame* _g_Game;
void* __nw__FUi(unsigned int size);
int x_stricmp__FPCcT0(const char*, const char*);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
void LogWarning__5CGameFPCce(CGame*, const char* format, ...);
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__7CWidget;

// Functions of the standard templates
struct RandomNumber {
    RandomNumber() {}
};
void Reverse(unsigned int* first, unsigned int* last) __asm__("fn_802532B8");
void Shuffle(unsigned int* first, unsigned int* last, const RandomNumber& random) __asm__("fn_802532F8");
}

class CTextIterator : public CActor {
public:
    enum Order { kForward, kBackward, kRandom };  // kBackward: INFERRED
    enum { kNamedCause = 6 };

    // A template, because GCC would keep a separate copy of a plain inline constructor next to the method table, and retail has none.
    template <class Name>
    CTextIterator(Name name, Name className, Name geometryFileName) : CActor(name, className, geometryFileName) { Initialize(); }
    virtual void Update(float time);                                         // 2
    virtual void HandleCause(short cause, CActor* other, const void* data);  // 13
    virtual int ParseProperty(CTextFileParser& parser);                      // 46
    virtual void Setup();                                                    // 49
    virtual ~CTextIterator();                                                // 91: with the other shared copies of the library

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void BuildTextIdList();
    void Initialize();

    static const CProperty m_MemberProperties[];

    int m_order;           // 616: Order
    CTextId m_firstText;   // 620
    int m_lastNumber;      // 628: 0 for the last text of the group
    int m_step;            // 632
    CTextIdList m_ids;     // 636: the next one is the last
    unsigned int m_textId; // 652: the current text
};

const CProperty CTextIterator::m_MemberProperties[] = {
    {"tior", 14, 616, 0},
    {"tic", 4, 632, 0},
    {"tilm", 4, 628, 0},
    {0, 0, 0, 0},
};
// The two properties for m_firstText. In a struct, because GCC would keep a second copy of a plain array.
struct PropertyName {
    char m_text[8];
};
extern "C" {
extern const PropertyName lbl_8027DCD8 = {"timf"};
extern const PropertyName lbl_8027DCE0 = {"tifm"};
}

// dynamic_cast<CWidget*>
static inline CWidget* WidgetCast(CActor* actor) {
    CWidget* widget;
    if (actor) {
        const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* widgetType = &m_dynamic_cast_info__7CWidget;
        int isWidget = widgetType == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(widgetType, type->m_parent) != 0);
        if (isWidget == 0)
            widget = 0;
        else
            widget = static_cast<CWidget*>(actor);
    } else {
        widget = 0;
    }
    return widget;
}

static inline bool IsBetween(int c, int low, int high) { return c >= low && c <= high; }

// Goes to the next text that exists, and tells the widget "More" or "Done"
static inline void Next(CTextIterator* self, CActor* widget) {
    int isFound = 0;
    CTextIdList& ids = self->m_ids;
    do {
        if (ids.empty()) {
            widget->HandleCause(CTextIterator::kNamedCause, self, "Done");
            isFound = 1;
        } else {
            self->m_textId = ids.m_last[-1];
            self->m_ids.pop_back();
            if (_g_Game->m_textGroups->Text(self->m_textId) != 0) {
                widget->HandleCause(CTextIterator::kNamedCause, self, "More");
                isFound = 1;
            }
        }
    } while (isFound == 0);
}

static inline void SetText(const CTextIterator* self, CActor* actor, int offset) {
    CWidget* widget = WidgetCast(actor);
    if (widget)
        reinterpret_cast<CTextId&>(widget->m_textId).SetTextId(self->m_textId + offset);
    else
        LogWarning__5CGameFPCce(_g_Game, "Text iterator 'Set' cause was not triggered from a widget.");
}

// 0x801A0618 (896 bytes)
void CTextIterator::HandleCause(short cause, CActor* other, const void* data) {
    const char* name = static_cast<const char*>(data);
    if (cause == kNamedCause) {
        if (x_stricmp__FPCcT0(name, "Next") == 0) {
            Next(this, other);
        } else if (x_stricmp__FPCcT0(name, "Set") == 0) {
            SetText(this, other, 0);
        } else if (x_strnicmp__FPCcT0i(name, "Set+", 4) == 0) {
            const char* p = name + 4;
            int offset = 0;
            while (IsBetween(*p, '0', '9')) {
                offset = offset * 10 + (*p - '0');
                p++;
            }
            SetText(this, other, offset);
        } else if (x_stricmp__FPCcT0(name, "Random") == 0) {
            m_order = kRandom;
        } else if (x_stricmp__FPCcT0(name, "Forward") == 0) {
            m_order = kForward;
        } else if (x_strnicmp__FPCcT0i(name, "Reset:", 4) == 0) {
            const char* p = name + 6;
            while (*p == ' ') p++;
            CTextGroup* group = _g_Game->m_textGroups->Find(p);
            if (group == 0) {
                LogWarning__5CGameFPCce(_g_Game, "Could not find text file specified in 'Reset:' named cause: %s", p);
            } else {
                m_firstText.SetGroupId(group->m_id);
                m_textId = 0;
                BuildTextIdList();
            }
        }
    }
    CActor::HandleCause(cause, other, data);
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_8027DDA0[] = "Blocking on an async load for CRC=%x.\n";

static inline void Reverse(CTextIdList& ids) { Reverse(ids.begin(), ids.end()); }
static inline void Shuffle(CTextIdList& ids) { Shuffle(ids.begin(), ids.end(), RandomNumber()); }

// 0x801A0998 (296 bytes)
void CTextIterator::BuildTextIdList() {
    m_ids.clear();
    short group = m_firstText.Group();
    CTextGroups* groups = _g_Game->m_textGroups;
    if (group == 0) return;
    CTextGroup* texts = groups->Group(group);
    if (!texts) return;
    int first = m_firstText.Number() == 0 ? 1 : m_firstText.Number();
    int last = m_lastNumber == 0 ? texts->LastNumber() : (unsigned short)m_lastNumber;
    if ((unsigned int)last >= (unsigned int)first) m_ids.reserve(last - first + 1);
    for (int i = first; i <= last; i += m_step) m_ids.push_back((unsigned int)(unsigned short)group << 16 | (unsigned short)i);
    switch (m_order) {
    case kForward:
        Reverse(m_ids);
        break;
    case kBackward:
        break;
    case kRandom:
        Shuffle(m_ids);
        break;
    }
}

// 0x801A0AC0 (24 bytes)
void CTextIterator::Initialize() {
    m_order = kForward;
    m_lastNumber = 0;
    m_step = 0;
    m_textId = 0;
}

// 0x801A0AD8 (140 bytes)
int CTextIterator::ParseProperty(CTextFileParser& parser) {
    int isParsed = 0;
    if (parser.GetProperty(this, m_MemberProperties) != 0)
        isParsed = 1;
    else if (m_firstText.ParseProperty(parser, lbl_8027DCD8.m_text, lbl_8027DCE0.m_text) != 0)
        isParsed = 1;
    else if (CActor::ParseProperty(parser) != 0)
        isParsed = 1;
    return isParsed;
}

// 0x801A0B64 (32 bytes)
void CTextIterator::Update(float time) { CActor::Update(time); }

// 0x801A0B84 (64 bytes)
void CTextIterator::Setup() {
    SetRendered(0);
    CActor::Setup();
    BuildTextIdList();
}

// 0x801A0BC4 (120 bytes)
CActor* CTextIterator::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CTextIterator(name, className, geometryFileName);
}
