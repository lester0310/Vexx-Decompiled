// Vexx (GJXP51) - fn_801624f8
// Address: 0x801624F8 - 0x8016296C (size 0x474)
// Symbol: Apply__21CRespawnGameLinkEventCFP6CActorP6CActorP6CActor
//
// Respawn event. Owns .rodata 0x80276854-0x8027685C, so the float constants must stay literals.
// Member names are descriptive.

struct CActor;
struct CLevel;
struct CGame;
struct CCreature;

struct vector3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct TypeInfo {
    const TypeInfo* m_base; // 0
};

class CCreatureRespawner;

extern "C" {
extern const TypeInfo lbl_802A7D00; // CCreature
extern CGame* _g_Game;
extern CGame* _g_JinxedGame;
extern const char lbl_802767F4[]; // "Respawn"
extern const char lbl_802767FC[]; // "Respawn event target was not a creature"
extern const char lbl_80276824[]; // "Cannot determine type of actor to respawn as"
extern const char lbl_80275F58[]; // ""

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int x_stricmp__FPCcT0(const char*, const char*);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char* name, const char* type);
int NumberOfReincarnationsLeft__9CCreatureCFv(const CCreature*); // reincarnations left
void fn_801CF6F0(CCreature*, const CCreature*);
void SetNumberOfReincarnationsLeft__8CCreatureFi(CCreature*, int);
void* fn_801CF880(const CCreature*);
void* __nw__FUi(unsigned int);
void fn_801E4D70(void*, CCreature*, CCreature*);
void TakeLinksFrom__6CActorFR6CActor(CActor*, CActor*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void SetRotations__6CActorFRC7radian3(CActor*, const vector3&);
void SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor* parent);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
}

struct CSchizoRotation {
    int m_isQuaternion;      // 0
    quaternion m_quaternion; // 4
    vector3 m_angles;        // 20

    vector3& Angles() {
        if (m_isQuaternion) {
            m_isQuaternion = 0;
            m_angles = BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    vector3 GetAngles() const {
        if (m_isQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CActorType {
    char pad0[16];
    const char* m_name; // 16
};

struct CHealth {
    int m_0;
    float m_value; // 4
};

struct CActor {
    char pad0[50];
    unsigned char m_flags;      // 50
    char pad33[72 - 51];
    vector3 m_position;         // 72
    char pad54[88 - 84];
    CLevel* m_level;            // 88
    char pad5C[168 - 92];
    vector3 m_startPosition;    // 168
    vector3 m_startAngles;      // 180
    char padC0[244 - 192];
    CSchizoRotation m_rotation; // 244
    char pad114[508 - 276];
    CActorType* m_type;         // 508
    CHealth* m_health;          // 512
    char pad204[608 - 516];

    virtual const TypeInfo* GetType() const; // +8
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055(); // +440
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void slot076();
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void CopyFrom(CCreature*); // +984

    const vector3& Position() const { return m_position; }
    bool IsDead() const { return m_health == 0 || m_health->m_value <= 0.0f; }
    void GetTypeName(const char*& name) const {
        if (m_type) {
            name = m_type->m_name;
        } else {
            name = 0;
        }
    }
};

struct CCreature : CActor {
    int m_612;
    unsigned int m_616;    // 616
    char pad26C[1120 - 620];
    float m_respawnDelay;  // 1120
    char pad464[1144 - 1124];
    int m_deaths;          // 1144
};

class CCreatureRespawner : public CActor {
public:
    CCreatureRespawner(void* creature, float delay);
    static void* operator new(unsigned int size) { return __nw__FUi(size); }

    char pad264[624 - 612];
};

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
static inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? (T*)actor : 0;
}

// Replaces a creature with a new one of the given type, or of its own type when none is given.
// Flags: 1 respawn at the start position, 2 wrap it in a delayed respawner, 4 do nothing when the
// source already has the type in m_skip.
extern "C" void Apply__21CRespawnGameLinkEventCFP6CActorP6CActorP6CActor(const CRespawnGameLinkEvent* self, CActor*, CActor*, CActor* source) {
    CLevel* level = source->m_level;
    CCreature* creature = ActorCast<CCreature, &lbl_802A7D00>(source);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, source, lbl_802767F4);
    if (creature == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_802767FC);
        return;
    }
    const char* type;
    if (self->m_type.length() != 0) {
        type = self->m_type.c_str();
    } else {
        creature->GetTypeName(type);
    }
    if (type == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80276824);
        return;
    }
    if ((self->m_flags & 4) && source->m_type != 0 && x_stricmp__FPCcT0(source->m_type->m_name, self->m_skip.c_str()) == 0) {
        return;
    }
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, lbl_80275F58, type);
    if (actor) {
        bool atStart = self->m_flags & 1;
        CCreature* respawned = ActorCast<CCreature, &lbl_802A7D00>(actor);
        int lives = creature ? NumberOfReincarnationsLeft__9CCreatureCFv(creature) : -1;
        bool dead = creature->IsDead();
        if (!dead || lives != 0) {
            if (respawned) {
                respawned->m_deaths = creature->m_deaths + (dead != 0);
                fn_801CF6F0(respawned, creature);
                SetPosition__6CActorFRC7vector3(respawned, creature->m_startPosition);
                SetRotations__6CActorFRC7radian3(respawned, creature->m_startAngles);
                void* owner = fn_801CF880(creature);
                if (owner) {
                    fn_801E4D70(owner, creature, respawned);
                }
            } else if (atStart) {
                SetPosition__6CActorFRC7vector3(actor, creature->m_startPosition);
            } else {
                SetPosition__6CActorFRC7vector3(actor, creature->Position());
            }
            if (respawned) {
                int left = lives;
                if (dead && left > 0) {
                    left--;
                }
                SetNumberOfReincarnationsLeft__8CCreatureFi(respawned, left);
                CActor* spawned;
                if (self->m_flags & 2) {
                    spawned = new CCreatureRespawner(respawned, creature->m_respawnDelay);
                } else {
                    spawned = respawned;
                }
                SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
            } else {
                SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
            }
            if (!atStart) {
                vector3 position = creature->Position();
                if (creature->m_616 & 0x40000) {
                    position.y += 0.7f;
                }
                SetPosition__6CActorFRC7vector3(actor, position);
                SetRotations__6CActorFRC7radian3(actor, creature->m_rotation.GetAngles());
            } else {
                actor->m_flags |= 2;
                actor->m_rotation.Angles() = creature->m_startAngles;
            }
            if (respawned) {
                TakeLinksFrom__6CActorFR6CActor(respawned, creature);
                respawned->CopyFrom(creature);
            }
        }
    }
    source->slot055();
}
