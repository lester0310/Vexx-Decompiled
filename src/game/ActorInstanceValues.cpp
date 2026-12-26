// Vexx (GJXP51) - CActorInstanceValues: one byte for each actor of each level that the game remembers
// INFERRED: the file name, from the class.
// Range: 0x8012658C - 0x80126960 (980 bytes, 8 functions). Built with -mps-float.
#include "game/actor.hpp"
#include "game/library_vector.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const float lbl_8026EBC0 = 0.0f;
extern const char lbl_8026EBC4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026EBF0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026EC0C[] = "Filename not saved in release builds.";
}

class CGame;
extern "C" {
extern CGame* _g_Game;
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void* memset(void*, int, int, ...);
int LastActorId__6CLevelCFv(const CLevel*);
}

class CActorInstanceValues {
public:
    // The part of the values that belongs to one level
    struct CLevelLookup {
        CLevelLookup() { memset(this, 0, sizeof(*this)); }

        int m_level;  // 0: the id of the level
        int m_first;  // 4
        int m_last;   // 8: behind the last one
    };
    LIBRARY_VECTOR(CLevelLookups, CLevelLookup, "Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__",
                   "Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup_", "Q220CActorInstanceValues12CLevelLookup");
    LIBRARY_VECTOR(CValues, unsigned char, "Q25x_std34vector_Uc_Q25x_std13allocator_Uc__", "Q25x_std13allocator_Uc_", "Uc");

    CActorInstanceValues();
    ~CActorInstanceValues();
    CLevelLookup* AddLevel(const CLevel& level);
    void Reserve(int levels, int values);
    unsigned char FindValue(const CActor& actor) const;
    void SetValue(const CActor& actor, unsigned char value);
    void SetValue(unsigned int id, const CLevel& level, unsigned char value);
    void ResetValues();

    CLevelLookups m_levels;  // 0
    CValues m_values;        // 16
};

extern "C" {
void resize__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUc(CActorInstanceValues::CValues*, unsigned int count, int value);
void reserve__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUi(CActorInstanceValues::CValues*, unsigned int count);  // reserve
void clear__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__Fv(CActorInstanceValues::CValues*);                      // clear
// x_std::find: the first lookup of the level, or `last`
const CActorInstanceValues::CLevelLookup* find_PCQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPCQ220CActorInstanceValues12CLevelLookupPCQ220CActorInstanceValues12CLevelLookupRCUi(const CActorInstanceValues::CLevelLookup* first, const CActorInstanceValues::CLevelLookup* last,
                                                      const int& level);
CActorInstanceValues::CLevelLookup* find_PQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPQ220CActorInstanceValues12CLevelLookupPQ220CActorInstanceValues12CLevelLookupRCUi(CActorInstanceValues::CLevelLookup* first, CActorInstanceValues::CLevelLookup* last, const int& level);
}

// 0x8012658C (292 bytes)
CActorInstanceValues::CLevelLookup* CActorInstanceValues::AddLevel(const CLevel& level) {
    int size = m_levels.size();
    if (size == m_levels.capacity())
        LogWarning__5CGameFPCce(_g_Game, "Reserved instance value level lookup table is too small - must be >= %i or memory will be fragmented.", size + 1);
    m_levels.push_back(CLevelLookup());
    CLevelLookup* lookup = &m_levels.back();
    lookup->m_first = m_values.size();
    int count = LastActorId__6CLevelCFv(&level);
    lookup->m_last = lookup->m_first + count + 1;
    lookup->m_level = level.m_id;
    unsigned int needed = lookup->m_last;
    if ((unsigned int)m_values.capacity() < needed)
        LogWarning__5CGameFPCce(_g_Game, "Reserved instance values vector is too small - must be >= %i or memory will be fragmented.", needed);
    resize__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUc(&m_values, needed, 0);
    return lookup;
}

// 0x801266B0 (64 bytes)
CActorInstanceValues::CActorInstanceValues() {}

// 0x801266F0 (84 bytes)
CActorInstanceValues::~CActorInstanceValues() {}

// 0x80126744 (60 bytes)
void CActorInstanceValues::Reserve(int levels, int values) {
    m_levels.reserve(levels);
    reserve__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUi(&m_values, values);
}

// 0x80126780 (144 bytes)
unsigned char CActorInstanceValues::FindValue(const CActor& actor) const {
    unsigned char value = 0;
    const CLevel* level = actor.m_level;
    if (level != 0 && actor.m_id != 0) {
        const CLevelLookup* end = m_levels.end();
        int id = level->m_id;
        const CLevelLookup* lookup = find_PCQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPCQ220CActorInstanceValues12CLevelLookupPCQ220CActorInstanceValues12CLevelLookupRCUi(m_levels.begin(), end, id);
        if (lookup != end) {
            int index = lookup->m_first + actor.m_id;
            if (index < lookup->m_last) value = m_values[index];
        }
    }
    return value;
}

// 0x80126810 (152 bytes)
void CActorInstanceValues::SetValue(const CActor& actor, unsigned char value) {
    const CLevel* level = actor.m_level;
    if (level != 0 && actor.m_id != 0) {
        CLevelLookup* end = m_levels.end();
        int id = level->m_id;
        CLevelLookup* lookup = find_PQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPQ220CActorInstanceValues12CLevelLookupPQ220CActorInstanceValues12CLevelLookupRCUi(m_levels.begin(), end, id);
        if (lookup == end) lookup = AddLevel(*level);
        int index = lookup->m_first + actor.m_id;
        if (index < lookup->m_last) m_values[index] = value;
    }
}

// 0x801268A8 (132 bytes)
void CActorInstanceValues::SetValue(unsigned int id, const CLevel& level, unsigned char value) {
    if (id != 0) {
        CLevelLookup* end = m_levels.end();
        int levelId = level.m_id;
        CLevelLookup* lookup = find_PQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPQ220CActorInstanceValues12CLevelLookupPQ220CActorInstanceValues12CLevelLookupRCUi(m_levels.begin(), end, levelId);
        if (lookup == end) lookup = AddLevel(level);
        int index = lookup->m_first + id;
        if (index < lookup->m_last) m_values[index] = value;
    }
}

// 0x8012692C (52 bytes)
void CActorInstanceValues::ResetValues() {
    m_levels.clear();
    clear__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__Fv(&m_values);
}

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_8026ECF8[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026ED20[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026ED4C[] = "OS HALTED in DebugHalt()\n";
}
