// Vexx (GJXP51) - CVexxSpecialCaseLinkConditional: does a link do its work, by the copy number or the stun count of a creature?
// Range: 0x8015FD14 - 0x801600E0 (972 bytes, 3 functions). INFERRED: the file name, from the code.
// Built with -mps-float. Owns .rodata 0x80275CC8-0x80275E08, so the constants must stay literals.
#pragma implementation "game_conditionals.hpp"
#include "game/game_conditionals.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275CC8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275CF4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275D10[] = "Filename not saved in release builds.";
extern const char lbl_80275D38[] = "";
}

class CGame {
public:
    void LogWarning(const char* format, ...);
};
extern CGame* _g_JinxedGame;
extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;

template <const CActor::dynamic_cast_info_type* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* type = Type;
    if (type == info || (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0))
        result = true;
    return result;
}
static inline const CCreature* CreatureCast(const CActor* actor) {
    return actor != 0 && IsKindOf<&m_dynamic_cast_info__9CCreature>(actor) ? static_cast<const CCreature*>(actor) : 0;
}
static inline bool InRange(float value, float low, float high) { return value >= low && value <= high; }

const CProperty CVexxSpecialCaseLinkConditional::MemberProperties[] = {
    {"V", 14, 28, 0},
    {"C", 14, 32, 0},
    {"V1", 13, 36, 0},
    {"V2", 13, 40, 0},
    {0, 0, 0, 0},
};

inline CVexxSpecialCaseLinkConditional::CVexxSpecialCaseLinkConditional() {
    m_test = kNotZero;
    m_value = kCopyNumber;
    m_low = 0.0f;
    m_high = 0.0f;
}

inline int CVexxSpecialCaseLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}

int CVexxSpecialCaseLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        float value;
        switch (m_value) {
        case 0: {
            const CCreature* creature = CreatureCast(&target);
            value = creature ? creature->m_copyNumber : 0.0f;
            break;
        }
        case 1:
            value = 0.0f;
            _g_JinxedGame->LogWarning("Link conditional on zone no longer supported");
            break;
        case 2: {
            const CCreature* creature = CreatureCast(&target);
            value = creature ? creature->m_stunCount : 0.0f;
            break;
        }
        default:
            value = 0.0f;
            break;
        }

        switch (m_test) {
        case 0: result = value != 0.0f; break;
        case 1: result = value == 0.0f; break;
        case 2: result = value == m_low; break;
        case 3: result = value != m_low; break;
        case 4: result = value < m_low; break;
        case 5: result = value <= m_low; break;
        case 6: result = value > m_low; break;
        case 7: result = value >= m_low; break;
        case 8: result = InRange(value, m_low, m_high); break;
        case 9: result = !InRange(value, m_low, m_high); break;
        }
    }
    return result;
}

// String of the inline functions that wait for a resource; not used in this build.
extern "C" const char lbl_80275DDC[] = "Blocking on an async load for CRC=%x.\n";
