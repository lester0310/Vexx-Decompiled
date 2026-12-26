// Vexx (GJXP51) - the link causes of this game: Vexx hits something, a creature hits something, a countdown ends, a message changes, a creature dies
// Range: 0x8015F474 - 0x8015FCBC (2120 bytes, 17 functions). The file name is from the PS2 build.
// Owns .rodata 0x80275AF0-0x80275C78. Class and function names are from the PS2 build. Member names are descriptive.
#pragma implementation "game_causes.hpp"
#include "game/game_causes.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275AF0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275B1C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275B38[] = "";
extern const char lbl_80275B3C[] = "Filename not saved in release builds.";

int FindFirstCause__6CActorCFsR18CLinkCauseIterator(const CActor*, short type, CLinkCauseIterator&);
int FindNextCause__6CActorCFR18CLinkCauseIterator(const CActor*, CLinkCauseIterator&);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const CActor::dynamic_cast_info_type*, const CActor::dynamic_cast_info_type*);
CActorRelations* AddAssociatesIntermediate(CActor*);
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;
}

const CProperty CHitByVexxCause::MemberProperties[] = {
    {"Atta", 4, 20, 0},
    {"Over", 14, 24, 0},
    {"Kind", 4, 28, 0},
    {0, 0, 0, 0},
};
const CProperty CHitByCreatureCause::MemberProperties[] = {
    {"A", 4, 20, 0},
    {"O", 14, 24, 0},
    {"K", 4, 28, 0},
    {0, 0, 0, 0},
};
const CProperty CVexxCountdownLinkCause::MemberProperties[] = {
    {"N", 15, 20, 0},
    {0, 0, 0, 0},
};
const CProperty CVexxMessageStateChangedCause::MemberProperties[] = {
    {"S", 14, 20, 0},
    {0, 0, 0, 0},
};

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80275C50[] = "Blocking on an async load for CRC=%x.\n";

// What the causes get: the attack (from 1) and its properties. INFERRED: what the properties mean
struct CHit {
    int m_attack;
    int m_first;
    int m_second;
    int m_third;
};

// Do both causes accept one attack of one kind? A 0 accepts everything.
template <class Cause>
static inline int Overlap(const Cause* a, const Cause* b) {
    int sameAttack = 0;
    if ((a->m_attacks & b->m_attacks) || !a->m_attacks || !b->m_attacks) sameAttack = 1;
    int overlap = 0;
    if (sameAttack) {
        if ((a->m_kinds & b->m_kinds) || !a->m_kinds || !b->m_kinds) overlap = 1;
    }
    return overlap;
}

static inline int HasBit(int bits, int bit) {
    int has = 1;
    unsigned int mask = 1u << bit;
    if ((bits & mask) == 0) has = 0;
    return has;
}

struct CauseIterator : CLinkCauseIterator {
    CauseIterator() {
        links = 0;
        current = 0;
    }
    const CLink* Current() const { return current; }
    const CLinkCause* Cause() const { return Current()->cause.object; }
};

// 0x8015F474 (624 bytes)
int CHitByVexxCause::ConditionIsTrue(const CActor* first, const CActor*, const void* data) const {
    const CHit* hit = static_cast<const CHit*>(data);
    int isTrue = 1;
    if (m_attacks) isTrue = HasBit(m_attacks, hit->m_attack - 1);
    if (isTrue && m_kinds) {
        int kinds = (hit->m_first ? 1 : 2) | (hit->m_second ? 4 : 8) | (hit->m_third ? 16 : 32);
        isTrue = (m_kinds & kinds) == m_kinds;
    }
    if (isTrue && m_only) {
        if (m_only == 1 && first) {
            CauseIterator it;
            FindFirstCause__6CActorCFsR18CLinkCauseIterator(first, type, it);
            while (it.Current()) {
                isTrue = !Overlap(this, static_cast<const CHitByVexxCause*>(it.Cause()));
                FindNextCause__6CActorCFR18CLinkCauseIterator(first, it);
                if (!isTrue) break;
            }
        }
    }
    if (isTrue && first) {
        CauseIterator it;
        FindFirstCause__6CActorCFsR18CLinkCauseIterator(first, type, it);
        while (it.Current()) {
            const CHitByVexxCause* cause = static_cast<const CHitByVexxCause*>(it.Cause());
            if ((cause->m_only & 2) && Overlap(this, cause)) isTrue = 0;
            FindNextCause__6CActorCFR18CLinkCauseIterator(first, it);
            if (!isTrue) break;
        }
    }
    return isTrue;
}

// 0x8015F6E4 (372 bytes)
int CHitByCreatureCause::ConditionIsTrue(const CActor* first, const CActor*, const void* data) const {
    const CHit* hit = static_cast<const CHit*>(data);
    int isTrue = 1;
    if (m_attacks) isTrue = HasBit(m_attacks, hit->m_attack - 1);
    if (isTrue && m_kinds) {
        isTrue = 0;
        if ((hit->m_first && (m_kinds & 1)) || (!hit->m_first && (m_kinds & 2))) isTrue = 1;
    }
    if (isTrue && m_only) {
        if (m_only == 1 && first) {
            CauseIterator it;
            FindFirstCause__6CActorCFsR18CLinkCauseIterator(first, type, it);
            while (it.Current()) {
                isTrue = !Overlap(this, static_cast<const CHitByCreatureCause*>(it.Cause()));
                FindNextCause__6CActorCFR18CLinkCauseIterator(first, it);
                if (!isTrue) break;
            }
        }
    }
    return isTrue;
}

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8015F858, and 0x8015FC90 at the end of the file

// 0x8015F880 - 0x8015FC90: small functions. Retail has them behind the static initializer, as inline functions.
inline CHitByVexxCause::CHitByVexxCause() : m_attacks(0), m_only(0), m_kinds(0) {}

inline int CHitByVexxCause::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, MemberProperties)) return 1;
    CLinkCause::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

inline CHitByCreatureCause::CHitByCreatureCause() : m_attacks(0), m_only(0), m_kinds(0) {}

inline int CHitByCreatureCause::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, MemberProperties)) return 1;
    CLinkCause::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

inline CVexxCountdownLinkCause::CVexxCountdownLinkCause() {}

inline int CVexxCountdownLinkCause::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, MemberProperties)) return 1;
    CLinkCause::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

static inline int LengthOf(const x_std::string& text) { return reinterpret_cast<const int*>(text.data)[-2]; }

inline int CVexxCountdownLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    int isTrue = 0;
    if (LengthOf(m_name) == 0 || x_stricmp(m_name.data, static_cast<const char*>(data)) == 0) isTrue = 1;
    return isTrue;
}

inline CVexxMessageStateChangedCause::CVexxMessageStateChangedCause() {}

inline int CVexxMessageStateChangedCause::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, MemberProperties)) return 1;
    CLinkCause::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

inline int CVexxMessageStateChangedCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    return *static_cast<const int*>(data) == m_state;
}

inline CVexxKilledCreature::CVexxKilledCreature() {}

inline int CVexxKilledCreature::ParseProperty(CTextFileParser& parser) { return CLinkCause::ParseProperty(parser); }

// dynamic_cast<CCreature*>
static inline CActor* CreatureCast(CActor* actor) {
    if (actor) {
        int isCreature = 0;
        const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* creatureType = &m_dynamic_cast_info__9CCreature;
        if (creatureType == type ||
            (type != 0 &&
             dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(creatureType, type->m_parent) != 0))
            isCreature = 1;
        if (isCreature) return actor;
    }
    return 0;
}

// The player fingers the creature.
inline int CVexxKilledCreature::ConditionIsTrue(const CActor*, const CActor* second, const void* data) const {
    int isTrue = 0;
    CActor* creature = CreatureCast(static_cast<CActor*>(const_cast<void*>(data)));
    if (creature) {
        CActor* player = Player__6CLevelCFi(second->level, 0);
        if (player) AddAssociatesIntermediate(player)->parent.link(creature);
        isTrue = 1;
    }
    return isTrue;
}
