// CCommandLinkEvent::Apply (0x80162CDC - 0x80162F40), name suggested by the PS2 build.
// Sends the target (a creature or the player) to the source's linked actor, or to a fixed position.

struct vector3 {
    float x, y, z;
};

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
};

struct TypeInfo {
    const TypeInfo* m_base; // 0
};

struct CPlatform {
    char pad0[36];
    safe_ptr m_actor; // 36
};

struct CActor {
    char pad0[72];
    vector3 m_position;    // 72
    char pad54[520 - 84];
    CPlatform* m_link;     // 520
    char pad20C[608 - 524];

    virtual const TypeInfo* GetType() const; // +8

    const vector3& Position() const { return m_position; }
    CActor* LinkedActor() const;
};

struct CCreature : CActor {};
struct CPlayerObject : CActor {};

struct CGame;

extern "C" {
extern CGame* _g_Game;
extern const TypeInfo lbl_802A7D00;
extern const TypeInfo lbl_802A7A0C;
extern const char lbl_802769E0[]; // "Command event with empty source finger"

CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void fn_801CE08C(CCreature*, const vector3&);
void MakeAI__13CVexxCinemaAIFP13CPlayerObjectP6CActor(CPlayerObject*, CActor*);         // CVexxCinemaAI::MakeAI
void MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(CPlayerObject*, const vector3&); // CVexxCinemaAI::MakeAI
}

inline CActor* CActor::LinkedActor() const { return m_link != 0 ? __opP6CActor__Ct8safe_ptr1Z6CActor(&m_link->m_actor) : 0; }

struct CCommandLinkEvent {
    char pad0[44];
    int m_target;       // 44
    int m_unknown30;
    vector3 m_position; // 52
};

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->GetType();
    const TypeInfo* wanted = Type;
    if (wanted == type || (type != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(wanted, type->m_base))) {
        result = true;
    }
    return result;
}

template <class T, const TypeInfo* Type>
static inline T* ActorCast(CActor* actor) { return actor && IsKindOf<Type>(actor) ? (T*)actor : 0; }

extern "C" void Apply__17CCommandLinkEventCFP6CActorP6CActorP6CActor(const CCommandLinkEvent* self, CActor*, CActor* source, CActor* target) {
    CPlayerObject* player; // shared by both cases

    switch (self->m_target) {
    case 0: {
        CActor* linked = source->LinkedActor();
        if (linked) {
            const vector3& position = linked->Position();
            CCreature* creature = ActorCast<CCreature, &lbl_802A7D00>(target);
            if (creature) {
                fn_801CE08C(creature, position);
            } else {
                player = ActorCast<CPlayerObject, &lbl_802A7A0C>(target);
                if (player) {
                    MakeAI__13CVexxCinemaAIFP13CPlayerObjectP6CActor(player, source);
                }
            }
        } else {
            LogWarning__5CGameFPCce(_g_Game, lbl_802769E0);
        }
        break;
    }
    case 1: {
        const vector3& position = self->m_position;
        CCreature* creature = ActorCast<CCreature, &lbl_802A7D00>(target);
        if (creature) {
            fn_801CE08C(creature, position);
        } else {
            player = ActorCast<CPlayerObject, &lbl_802A7A0C>(target);
            if (player) {
                MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(player, position);
            }
        }
        break;
    }
    }
}
