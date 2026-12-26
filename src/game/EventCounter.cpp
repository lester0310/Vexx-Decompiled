// Vexx (GJXP51) - CEventCounter, and the searches in the tables of properties
// INFERRED: the file name, from the class.
// Range: 0x8012E68C - 0x8012E87C (496 bytes, 6 functions).
#include "game/event_counter.hpp"
#include "game/property_parser.hpp"
#include "game/x_string.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CEventCounter* CEventCounter::m_GlobalList __attribute__((aligned(8))) = 0;

// 0x8012E68C (88 bytes)
CEventCounter::CEventCounter(const char* name, CEventCounter* parent) {
    CEventCounter* next = m_GlobalList;
    m_name = name;
    m_parent = parent;
    unknown12 = 0;
    unknown16 = 0;
    m_isShown = 0;
    m_next = next;
    m_GlobalList = this;
    Reset();
}

// 0x8012E6E4 (64 bytes)
CEventCounter::~CEventCounter() { RemoveFromGlobalList(this); }

// 0x8012E724 (88 bytes)
void CEventCounter::RemoveFromGlobalList(CEventCounter* counter) {
    CEventCounter* first = m_GlobalList;
    if (first == 0) return;
    if (first == counter) {
        m_GlobalList = counter->m_next;
        return;
    }
    CEventCounter* at = first;
    while (at != 0) {
        CEventCounter* next = at->m_next;
        if (next == counter) {
            at->m_next = counter->m_next;
            at = 0;
        } else {
            at = next;
        }
    }
}

// 0x8012E77C (28 bytes)
void CEventCounter::Reset() {
    m_count = 0;
    m_total = 0;
    m_lowest = -1;
    m_highest = 0;
}

// Gives the first entry with the name, or 0. An entry without a name ends the table. INFERRED: that the two functions share this code
#define FIND_BY_NAME(Entry, entries)                                  \
    const Entry* found = 0;                                           \
    if (HAS_TABLE) {                                                  \
        const Entry* entry = entries;                                 \
        while (entry->name != 0) {                                    \
            if (x_stricmp(name, entry->name) == 0) found = entry;     \
            entry++;                                                  \
            if (found != 0) return found;                             \
        }                                                             \
    }                                                                 \
    return found;

// 0x8012E798 (116 bytes)
const CProperty::CEnumeration* CProperty::FindEnumeration(const char* name, const CEnumeration* enumerations) {
#define HAS_TABLE name != 0 && enumerations != 0
    FIND_BY_NAME(CEnumeration, enumerations)
#undef HAS_TABLE
}

// 0x8012E80C (112 bytes)
const CProperty* FindPropertyByName(const CProperty* properties, const char* name) {
#define HAS_TABLE properties != 0
    FIND_BY_NAME(CProperty, properties)
#undef HAS_TABLE
}
