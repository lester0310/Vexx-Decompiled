// Vexx (GJXP51) - The link event "Respawn"
// Address: 0x801624F8 - 0x8016296C (size 0x474)
// Symbol: Apply__21CRespawnGameLinkEventCFP6CActorP6CActorP6CActor
// Built with -mps-float. Owns .rodata 0x80276854-0x8027685C, so the float constants must stay literals.
#include "game/creature_respawner.hpp"

struct CGame;
class CGenerator;

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature; // CCreature
extern CGame* _g_Game;
extern CGame* _g_JinxedGame;
extern const char lbl_802767F4[]; // "Respawn"
extern const char lbl_802767FC[]; // "Respawn event target was not a creature"
extern const char lbl_80276824[]; // "Cannot determine type of actor to respawn as"
extern const char lbl_80275F58[]; // ""

void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int x_stricmp__FPCcT0(const char*, const char*);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char* name, const char* type);
void fn_801CF6F0(CCreature*, const CCreature*);
CGenerator* fn_801CF880(const CCreature*);
void fn_801E4D70(CGenerator*, CCreature* from, CCreature* to);
void TakeLinksFrom__6CActorFR6CActor(CActor*, CActor*);
}

// CActorTypeInfo has no field for it yet: 16
static inline const char* TypeNameOf(const CActorTypeInfo* info) { return *reinterpret_cast<const char* const*>(&info->unknown0[16]); }
static inline bool IsWithoutHealth(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }
static inline void GetTypeName(const CActor* actor, const char*& name) {
    if (actor->m_typeInfo) {
        name = TypeNameOf(actor->m_typeInfo);
    } else {
        name = 0;
    }
}
// The shared class keeps the angles of the start as a plain vector.
static inline const radian3& StartAngles(const CActor* actor) { return reinterpret_cast<const radian3&>(actor->m_startAngles); }

namespace x_std {
class string {
public:
    unsigned int length() const { return ((const unsigned int*)m_data)[-2]; }
    const char* c_str() const { return m_data; }

private:
    const char* m_data;
};
}

struct CRespawnGameLinkEvent {
    char pad0[44];
    int m_flags;            // 44
    x_std::string m_type;   // 48
    x_std::string m_skip;   // 52
};

template <const CActor::dynamic_cast_info_type* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* type = actor->fn_800D221C();
    const CActor::dynamic_cast_info_type* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent))) {
        result = true;
    }
    return result;
}

template <class T, const CActor::dynamic_cast_info_type* Type>
static inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? (T*)actor : 0;
}

// Replaces a creature with a new one of the given type, or of its own type when none is given.
// Flags: 1 respawn at the start position, 2 wrap it in a delayed respawner, 4 do nothing when the
// source already has the type in m_skip.
extern "C" void Apply__21CRespawnGameLinkEventCFP6CActorP6CActorP6CActor(const CRespawnGameLinkEvent* self, CActor*, CActor*, CActor* source) {
    CLevel* level = source->m_level;
    CCreature* creature = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(source);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, source, lbl_802767F4);
    if (creature == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_802767FC);
        return;
    }
    const char* type;
    if (self->m_type.length() != 0) {
        type = self->m_type.c_str();
    } else {
        GetTypeName(creature, type);
    }
    if (type == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80276824);
        return;
    }
    if ((self->m_flags & 4) && source->m_typeInfo != 0 && x_stricmp__FPCcT0(TypeNameOf(source->m_typeInfo), self->m_skip.c_str()) == 0) {
        return;
    }
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, lbl_80275F58, type);
    if (actor) {
        bool atStart = self->m_flags & 1;
        CCreature* respawned = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(actor);
        int lives = creature ? creature->NumberOfReincarnationsLeft() : -1;
        bool dead = IsWithoutHealth(creature);
        if (!dead || lives != 0) {
            if (respawned) {
                respawned->m_copyNumber = creature->m_copyNumber + (dead != 0);
                fn_801CF6F0(respawned, creature);
                respawned->SetPosition(creature->m_startPosition);
                respawned->SetRotations(StartAngles(creature));
                CGenerator* owner = fn_801CF880(creature);
                if (owner) {
                    fn_801E4D70(owner, creature, respawned);
                }
            } else if (atStart) {
                actor->SetPosition(creature->m_startPosition);
            } else {
                actor->SetPosition(creature->Position());
            }
            if (respawned) {
                int left = lives;
                if (dead && left > 0) {
                    left--;
                }
                respawned->SetNumberOfReincarnationsLeft(left);
                CActor* spawned;
                if (self->m_flags & 2) {
                    spawned = new CCreatureRespawner(respawned, creature->m_respawnTime);
                } else {
                    spawned = respawned;
                }
                SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
            } else {
                SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
            }
            if (!atStart) {
                vector3 position = creature->Position();
                if (creature->m_movesOnlyAhead) {
                    position.y += 0.7f;
                }
                actor->SetPosition(position);
                actor->SetRotations(creature->m_rotation.Angles());
            } else {
                actor->m_oldParts |= CActor::kRotated;
                actor->m_rotation.EditAngles() = StartAngles(creature);
            }
            if (respawned) {
                TakeLinksFrom__6CActorFR6CActor(respawned, creature);
                respawned->CopyStateFrom(*creature);
            }
        }
    }
    source->End();
}
