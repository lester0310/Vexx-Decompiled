// Vexx (GJXP51) - CVexxSpecialCaseLinkConditional: does a link apply, by the health or the hearts of the player?
// Range: 0x8015FD14 - 0x801600E0 (972 bytes, 3 functions). INFERRED: the file name, from the code.
// Built with -mps-float. Owns .rodata 0x80275CC8-0x80275E08, so the constants must stay literals.

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275CC8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275CF4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275D10[] = "Filename not saved in release builds.";
extern const char lbl_80275D38[] = "";
}

struct CProperty {
    const char* m_name;
    int m_type;
    int m_offset;
    const float* m_scale;
};
extern "C" const CProperty lbl_80275D4C[] = {
    {"V", 14, 28, 0},
    {"C", 14, 32, 0},
    {"V1", 13, 36, 0},
    {"V2", 13, 40, 0},
    {0, 0, 0, 0},
};

struct dynamic_cast_info_type {
    const dynamic_cast_info_type* m_parent;
};

extern "C" {
extern const dynamic_cast_info_type m_dynamic_cast_info__9CCreature; // CPlayerObject type info
extern void* _g_JinxedGame;

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const dynamic_cast_info_type* target, const dynamic_cast_info_type* base);
void LogWarning__5CGameFPCce(void* game, const char* msg, ...);
}

struct CActorBase {
    char m_pad0[608];

    virtual const dynamic_cast_info_type* GetInfo(); // +8
};

struct CActor : CActorBase {
    char m_pad264[528];
    int m_hearts;       // 1140
    int m_health;       // 1144
};

template <const dynamic_cast_info_type* Type>
static inline bool IsKindOf(CActor* actor) {
    bool result = false;
    const dynamic_cast_info_type* info = actor->GetInfo();
    const dynamic_cast_info_type* type = Type;
    if (type == info ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             type, info->m_parent) != 0)) {
        result = true;
    }
    return result;
}

template <const dynamic_cast_info_type* Type>
static inline CActor* ActorCast(CActor* actor) {
    if (actor != 0 && IsKindOf<Type>(actor)) {
        return actor;
    }
    return 0;
}

static inline bool InRange(float v, float lo, float hi) {
    return v >= lo && v <= hi;
}

struct CSpecialCaseConditional {
    int unknown0[6];
    const void* m_table;  // 24: the method table
    int m_type;           // 28: property "V"; 0 the health, 2 the hearts
    int m_compare;        // 32: property "C"
    float m_low;          // 36: property "V1"
    float m_high;         // 40: property "V2"
};

extern "C" bool CLinkConditional_IsTrue(const CSpecialCaseConditional* self, CActor* actor);

// 0x8015FD14 (780 bytes)
extern "C" bool IsTrue__31CVexxSpecialCaseLinkConditionalCFR6CActorP6CActorP6CActor(const CSpecialCaseConditional* self, CActor* actor) {
    bool result = CLinkConditional_IsTrue(self, actor);
    if (result) {
        float value;
        switch (self->m_type) {
        case 0: {
            CActor* player = ActorCast<&m_dynamic_cast_info__9CCreature>(actor);
            value = player ? player->m_health : 0.0f;
            break;
        }
        case 1:
            value = 0.0f;
            LogWarning__5CGameFPCce(_g_JinxedGame, "Link conditional on zone no longer supported");
            break;
        case 2: {
            CActor* player = ActorCast<&m_dynamic_cast_info__9CCreature>(actor);
            value = player ? player->m_hearts : 0.0f;
            break;
        }
        default:
            value = 0.0f;
            break;
        }

        switch (self->m_compare) {
        case 0: result = value != 0.0f; break;
        case 1: result = value == 0.0f; break;
        case 2: result = value == self->m_low; break;
        case 3: result = value != self->m_low; break;
        case 4: result = value < self->m_low; break;
        case 5: result = value <= self->m_low; break;
        case 6: result = value > self->m_low; break;
        case 7: result = value >= self->m_low; break;
        case 8: result = InRange(value, self->m_low, self->m_high); break;
        case 9: result = !InRange(value, self->m_low, self->m_high); break;
        }
    }
    return result;
}

extern "C" {
// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80275DDC[] = "Blocking on an async load for CRC=%x.\n";

extern const void* const __vt__31CVexxSpecialCaseLinkConditional[];
void* __ct__16CLinkConditionalFv(void*);
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* object, const CProperty* properties);
int ParseProperty__16CLinkConditionalFR15CTextFileParser(void*, void*);

// 0x80160020 (88 bytes)
void* __ct__31CVexxSpecialCaseLinkConditionalFv(CSpecialCaseConditional* self) {
    __ct__16CLinkConditionalFv(self);
    self->m_table = __vt__31CVexxSpecialCaseLinkConditional;
    self->m_compare = 0;
    self->m_type = 0;
    self->m_low = 0.0f;
    self->m_high = 0.0f;
    return self;
}

// 0x80160078 (104 bytes)
int ParseProperty__31CVexxSpecialCaseLinkConditionalFR15CTextFileParser(CSpecialCaseConditional* self, void* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80275D4C))
        parsed = 1;
    else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}
}
