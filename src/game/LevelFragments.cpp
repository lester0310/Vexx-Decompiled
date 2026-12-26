// Vexx (GJXP51) - CLevelFragment and CLevelFragments: parts of a level that are loaded when they are needed; CLevelProperties
// Range: 0x80052670 - 0x80052FE8 (2424 bytes, 18 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8025A530-0x8025A6F4.
#include "game/actor.hpp"
#include "game/property_parser.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8025A530[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025A55C[] = "OS HALTED in DebugHalt()\n";
extern const int lbl_8025A578 = 0;

// x_std::string: an empty one shares one global buffer.
extern "C" char* m_EmptyData__Q25x_std6string;
extern "C" void Delete__Q25x_std6stringFv(void* text);
class CFragmentName {
public:
    CFragmentName() : m_data(m_EmptyData__Q25x_std6string) {}
    ~CFragmentName() {
        if (m_data != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this);
    }

    char* m_data;
};
int x_stricmp(const char* a, const char* b);

class CGame {
public:
    struct CSettings {
        char unknown0[28];
        int m_isLoading;  // 28
    };

    char unknown0[156];
    CSettings* m_settings;  // 156
};
extern "C" CGame* _g_Game;

class CLevelFragment {
public:
    enum State { kEmpty = 0, kLoading = 1, kLoaded = 3 };

    CLevelFragment() : m_actor(0), m_state(0), unknown16(0), m_isUpdated(0), m_isRendered(0) {}
    void Update();
    void SetRendered(int isRendered);
    void SetUpdated(int isUpdated);
    void SetActor(CActor* actor);
    void Load();  // Load__14CLevelFragmentFv. INFERRED: the name
    void Unload();

    CActor* m_actor;            // 0
    CFragmentName m_name;       // 4
    CFragmentName m_nickname;   // 8
    int m_state;                // 12
    int unknown16;
    int m_isUpdated;            // 20
    int m_isRendered;           // 24
};

// x_std::vector<CLevelFragment*>
struct CFragmentAllocator {
    CFragmentAllocator() {}
};
class CFragmentList {
public:
    CFragmentList(const CFragmentAllocator& allocator = CFragmentAllocator());
    ~CFragmentList();
    void reserve(unsigned int count);
    void resize(unsigned int count, CLevelFragment* value);
    void pop_back();
    CLevelFragment** begin() const { return m_first; }
    CLevelFragment** end() const { return m_last; }
    CLevelFragment*& back() const { return m_last[-1]; }
    int size() const { return m_last - m_first; }
    bool empty() const { return !(m_last > m_first); }
    CLevelFragment*& operator[](int i) const { return m_first[i]; }

    int m_allocator;
    CLevelFragment** m_first;
    CLevelFragment** m_last;
    CLevelFragment** m_end;
};
// The fragments of a level; their numbers count from 1.
class CLevelFragments {
public:
    CLevelFragments();
    ~CLevelFragments();
    void Update();
    CLevelFragment* Add(int number);
    CLevelFragment* FindByNickName(const char* name);
    int FindNumberByNickName(const char* name) const;
    CLevelFragment* Fragment(int number) const {
        if (number <= m_fragments.size()) return m_fragments[number - 1];
        return 0;
    }

    CFragmentList m_fragments;
};

int ActorResourcesLoaded(CActor* actor);
void LoadActorResources(CActor* actor);
void UnloadActorResources(CActor* actor);

// INFERRED: the names
static inline float StandardGravity() { return 9.8f; }
static float gravityUnit = StandardGravity();

static inline CActor* FirstChild(const CActor* actor) { return actor->m_children.m_count ? actor->m_children.m_first : 0; }
static inline CActor* NextSibling(const CActor* actor) { return actor->CActorSiblingLinks::m_next; }

extern "C" const CProperty m_MemberProperties__16CLevelProperties[] = {
    {"fWF", 13, 12, 0},
    {"fWE", 13, 16, 0},
    {"fGX", 13, 0, &gravityUnit},
    {"fGY", 13, 4, &gravityUnit},
    {"fGZ", 13, 8, &gravityUnit},
    {"iTyp", 4, 20, 0},
    {"iSt", 4, 24, 0},
    {"sNa1", 15, 28, 0},
    {"sNa2", 15, 32, 0},
    {"iId1", 4, 36, 0},
    {"iId2", 4, 40, 0},
    {"sPGF", 15, 44, 0},
    {"c_a", 13, 100, 0},
    {"c_b", 13, 104, 0},
    {"iPp", 4, 108, 0},
    {"iPs", 4, 112, 0},
    {0, 0, 0, 0},
};

static inline int AllAreLoaded(CActor* actor) {
    if (actor->ResourcesAreLoaded()) {
        for (CActor* child = FirstChild(actor); child; child = NextSibling(child))
            if (!ActorResourcesLoaded(child)) return 0;
        return 1;
    }
    return 0;
}
static inline void LoadAll(CActor* actor) {
    if (actor->m_typeInfo) actor->LoadGeometry(actor->m_typeInfo->m_geometryName, 0);
    for (CActor* child = FirstChild(actor); child; child = NextSibling(child)) LoadActorResources(child);
}

// 0x80052670: switches the fragment on when the resources of its actor are in memory
void CLevelFragment::Update() {
    if (m_state == kLoading && !_g_Game->m_settings->m_isLoading && AllAreLoaded(m_actor)) {
        m_state = kLoaded;
        m_actor->SetNeverUpdates(m_isUpdated == 0);
        m_actor->SetRendered(m_isRendered);
    }
}

void CLevelFragment::SetRendered(int isRendered) {
    CActor* actor = m_actor;
    m_isRendered = isRendered;
    if (actor) {
        if (isRendered) {
            int isLoaded = m_state == kLoaded;
            if (isLoaded) {
                actor->SetRendered(isRendered);
            } else if (m_state != kLoading && !isLoaded) {
                LoadAll(actor);
                m_state = kLoading;
            }
        } else {
            actor->SetRendered(0);
        }
    }
}

void CLevelFragment::SetUpdated(int isUpdated) {
    CActor* actor = m_actor;
    m_isUpdated = isUpdated;
    if (actor) {
        if (isUpdated) {
            int isLoaded = m_state == kLoaded;
            if (isLoaded) {
                actor->SetNeverUpdates(0);
            } else if (m_state != kLoading && !isLoaded) {
                LoadAll(actor);
                m_state = kLoading;
            }
        } else {
            actor->SetNeverUpdates(1);
        }
    }
}

void CLevelFragment::SetActor(CActor* actor) { m_actor = actor; }

void LoadActorResources(CActor* actor) { LoadAll(actor); }

int ActorResourcesLoaded(CActor* actor) { return AllAreLoaded(actor); }

// 0x80052A14
void CLevelFragment::Load() {
    if (m_state != kLoading && m_state != kLoaded) {
        LoadAll(m_actor);
        m_state = kLoading;
    }
}

// 0x80052AB8: switches the fragment off and frees the resources of its actor
void CLevelFragment::Unload() {
    if (m_state == kLoading) {
        unknown16 = 0;
    } else {
        m_actor->SetNeverUpdates(1);
        m_actor->SetRendered(0);
        CActor* actor = m_actor;
        actor->UnloadGeometry();
        for (CActor* child = FirstChild(actor); child; child = NextSibling(child)) UnloadActorResources(child);
        m_state = kEmpty;
        unknown16 = 0;
        m_isUpdated = 0;
        m_isRendered = 0;
    }
}

CLevelFragments::CLevelFragments() { m_fragments.reserve(10); }

CLevelFragments::~CLevelFragments() {
    while (!m_fragments.empty()) {
        delete m_fragments.back();
        m_fragments.pop_back();
    }
}

void CLevelFragments::Update() {
    CLevelFragment** it = m_fragments.begin();
    while (it != m_fragments.end()) {
        if (*it != 0) (*it)->Update();
        ++it;
    }
}

// 0x80052CA8: the fragment with this number, made if it is missing
CLevelFragment* CLevelFragments::Add(int number) {
    if (number > m_fragments.size()) m_fragments.resize(number, 0);
    CLevelFragment* fragment = m_fragments[number - 1];
    if (fragment == 0) {
        fragment = new CLevelFragment;
        m_fragments[number - 1] = fragment;
    }
    return fragment;
}

CLevelFragment* CLevelFragments::FindByNickName(const char* name) {
    int number = FindNumberByNickName(name);
    if (number != 0) return Fragment(number);
    return 0;
}

// 0x80052DB0: 0 when there is none
int CLevelFragments::FindNumberByNickName(const char* name) const {
    int number = 0;
    for (CLevelFragment** it = m_fragments.begin(); number == 0 && it != m_fragments.end(); ++it) {
        CLevelFragment* fragment = *it;
        if (fragment != 0 && x_stricmp(fragment->m_nickname.m_data, name) == 0) number = (it - m_fragments.begin()) + 1;
    }
    return number;
}

void UnloadActorResources(CActor* actor) {
    actor->UnloadGeometry();
    for (CActor* child = FirstChild(actor); child; child = NextSibling(child)) UnloadActorResources(child);
}

// Inline functions. The compiler writes them behind the static initializer.
#pragma implementation
#pragma interface
inline CLevelProperties::CLevelProperties()
    : unknown28(m_EmptyData__Q25x_std6string), unknown32(m_EmptyData__Q25x_std6string), m_performanceIndex(m_EmptyData__Q25x_std6string) {
    m_friction = 1.0f;
    m_elasticity = 1.0f;
    m_flags = 0;
    m_state = 0;
    unknown36 = 0;
    unknown40 = 0;
    m_gravity.Set(0.0f, -StandardGravity(), 0.0f);
    m_particleLimit = -1;
    m_swooshLimit = -1;
}

inline int CLevelProperties::ParseProperty(CTextFileParser& parser) {
    int isParsed = 0;
    if (parser.GetProperty(this, m_MemberProperties__16CLevelProperties) != 0) {
        isParsed = 1;
    } else if (m_fog.ParseProperty(parser) != 0) {
        isParsed = 1;
    }
    return isParsed;
}
