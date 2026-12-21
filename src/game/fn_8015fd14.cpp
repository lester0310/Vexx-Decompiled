// Vexx (GJXP51) - Span Area 1: fn_8015fd14
// Address: 0x8015FD14 - 0x80160020 (size 0x30C)
// Symbol: fn_8015FD14
// PS2 counterpart (suggested):
//   CVexxSpecialCaseLinkConditional::IsTrue(CActor&, CActor*, CActor*) const
//
// Built with -mps-float. Owns .rodata 0x80275DD0-0x80275E08, so the zeros must
// stay literals.

struct dynamic_cast_info_type {
    const dynamic_cast_info_type* m_parent;
};

extern "C" {
extern const dynamic_cast_info_type lbl_802A7D00; // CPlayerObject type info
extern void* _g_JinxedGame;
extern const char lbl_80275D9C[]; // "Link conditional on zone no longer supported"

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const dynamic_cast_info_type* target, const dynamic_cast_info_type* base);
void LogWarning__5CGameFPCce(void* game, const char* msg, ...);
}

struct CActorVtbl {
    int m_pad0;
    int m_pad4;
    short m_adj;
    short m_pad10;
    const dynamic_cast_info_type* (*m_getInfo)(void*);
};

struct CActor {
    char m_pad0[608];
    CActorVtbl* m_vtbl; // 608
    char m_pad264[528];
    int m_hearts;       // 1140
    int m_health;       // 1144

    const dynamic_cast_info_type* GetInfo() {
        return m_vtbl->m_getInfo((char*)this + m_vtbl->m_adj);
    }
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
    char m_pad0[28];
    int m_type;     // 28
    int m_compare;  // 32
    float m_low;    // 36
    float m_high;   // 40
};

extern "C" bool CLinkConditional_IsTrue(const CSpecialCaseConditional* self, CActor* actor);

extern "C" bool fn_8015FD14(const CSpecialCaseConditional* self, CActor* actor) {
    bool result = CLinkConditional_IsTrue(self, actor);
    if (result) {
        float value;
        switch (self->m_type) {
        case 0: {
            CActor* player = ActorCast<&lbl_802A7D00>(actor);
            value = player ? player->m_health : 0.0f;
            break;
        }
        case 1:
            value = 0.0f;
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80275D9C);
            break;
        case 2: {
            CActor* player = ActorCast<&lbl_802A7D00>(actor);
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

// Per-TU copy of a shared header string, then the 0.0f that fn_80160020 uses.
// Owning both ends this unit's .rodata on the 8-byte boundary its double needs.
extern "C" {
extern const char lbl_80275DDC[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80275E04 = 0.0f;
}
