// CCommandLinkEvent::Apply (0x80162CDC - 0x80162F40), name suggested by the PS2 build.
// Sends the target (a creature or the player) to the source's linked actor, or to a fixed position.

#include "game/player.hpp"

struct CCreature : public CActor {};

struct CGame;

extern "C" {
extern CGame* _g_Game;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CPlayerObject;
extern const char lbl_802769E0[]; // "Command event with empty source finger"

CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void fn_801CE08C(CCreature*, const vector3&);
void MakeAI__13CVexxCinemaAIFP13CPlayerObjectP6CActor(CPlayerObject*, CActor*);         // CVexxCinemaAI::MakeAI
void MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(CPlayerObject*, const vector3&); // CVexxCinemaAI::MakeAI
}

struct CCommandLinkEvent {
    char pad0[44];
    int m_target;       // 44
    int m_unknown30;
    vector3 m_position; // 52
};

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline CActor* LinkedActor(const CActor* actor) { return actor->m_associates.Get() != 0 ? __opP6CActor__Ct8safe_ptr1Z6CActor(&actor->m_associates->m_fingered) : 0; }

template <const CActor::dynamic_cast_info_type* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent))) {
        result = true;
    }
    return result;
}

template <class T, const CActor::dynamic_cast_info_type* Type>
static inline T* ActorCast(CActor* actor) { return actor && IsKindOf<Type>(actor) ? (T*)actor : 0; }

extern "C" void Apply__17CCommandLinkEventCFP6CActorP6CActorP6CActor(const CCommandLinkEvent* self, CActor*, CActor* source, CActor* target) {
    CPlayerObject* player; // shared by both cases

    switch (self->m_target) {
    case 0: {
        CActor* linked = LinkedActor(source);
        if (linked) {
            const vector3& position = PositionOf(linked);
            CCreature* creature = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(target);
            if (creature) {
                fn_801CE08C(creature, position);
            } else {
                player = ActorCast<CPlayerObject, &m_dynamic_cast_info__13CPlayerObject>(target);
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
        CCreature* creature = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(target);
        if (creature) {
            fn_801CE08C(creature, position);
        } else {
            player = ActorCast<CPlayerObject, &m_dynamic_cast_info__13CPlayerObject>(target);
            if (player) {
                MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(player, position);
            }
        }
        break;
    }
    }
}
