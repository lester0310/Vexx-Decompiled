// CPlayerAttack::ApplyPlayerAttack (0x80164168 - 0x8016527C), name suggested by the PS2 build.
//
// Tests one frame of a player attack against the level and hits every actor that it touches. The attack
// is a sphere at a point fixed to the player, or a sphere that sweeps from its position of the last frame.
// It can also bounce the player back when an obstacle blocks the sphere.
// Built with -mps-float, like its neighbours.
// Owns .rodata 0x80276F7C-0x80276F88 (0, 0.5, -1), so those constants must stay literals.

typedef int xbool;
typedef unsigned int u32;

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    inline float SquaredLength() const { return (X * X) + (Y * Y) + (Z * Z); }
};

inline vector3 operator-(const vector3& V1, const vector3& V2) {
    return vector3(V1.X - V2.X, V1.Y - V2.Y, V1.Z - V2.Z);
}

inline float x_sqr(float x) { return x * x; }

struct xcolor {
    unsigned char R, G, B, A;
    inline xcolor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        A = a;
        R = r;
        G = g;
        B = b;
    }
};

struct CActor;
struct CPlayerObject;

struct CFlags {
    u32 v;
    inline bool Has(u32 m) const { return (v & m) != 0; }
};

static inline bool HasPtr(const void* p) { return p != 0; }

struct TypeInfo {
    const TypeInfo* m_pBase;          // 0x00
};

struct CCollision {
    char pad00[0x18];
    vector3 m_Position;               // 0x18
    char pad24[0x64 - 0x24];
    int m_Bone;                       // 0x64
};

struct CLevel {
    char pad000[0x198];
    CActor* m_pWorldActor;            // 0x198
    char pad19C[0x1B4 - 0x19C];
    CCollision* m_pCollision;         // 0x1B4
};

struct CHealth {
    int pad00;
    float m_Health;                   // 0x04
};

struct HitEvent {
    int m_Id;
    int m_Damaged;
    int m_Creature;
    int m_Blocked;
    inline HitEvent(int id, int damaged, int creature, int blocked) {
        m_Id = id;
        m_Damaged = damaged;
        m_Creature = creature;
        m_Blocked = blocked;
    }
};

// Reserves ten vtable slots.
#define SLOTS10(n) \
    virtual void slot##n##0(); \
    virtual void slot##n##1(); \
    virtual void slot##n##2(); \
    virtual void slot##n##3(); \
    virtual void slot##n##4(); \
    virtual void slot##n##5(); \
    virtual void slot##n##6(); \
    virtual void slot##n##7(); \
    virtual void slot##n##8(); \
    virtual void slot##n##9();

struct CActor {
    char pad00[0x2E];
    unsigned char m_Enabled;          // 0x2E
    char pad2F[0x34 - 0x2F];
    CFlags m_Groups;                  // 0x34
    char pad38[0x40 - 0x38];
    CFlags m_Flags;                   // 0x40
    CFlags m_Flags2;                  // 0x44
    vector3 m_Position;               // 0x48
    float m_Radius;                   // 0x54
    CLevel* m_pLevel;                 // 0x58
    char pad5C[0xA4 - 0x5C];
    void* m_pRender;                  // 0xA4
    char padA8[0x200 - 0xA8];
    CHealth* m_pHealth;               // 0x200
    char pad204[0x21C - 0x204];
    u32 m_HitGroups;                  // 0x21C
    u32 m_HitGroups2;                 // 0x220
    u32 m_IgnoreGroups;               // 0x224
    char pad228[0x260 - 0x228];

    virtual const TypeInfo* GetType() const;                    // +0x08
    SLOTS10(2_)
    virtual void slot12();
    virtual void OnEvent(int code, CActor* other, HitEvent* e); // +0x68
    SLOTS10(14_)
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual xbool CanBeHitBy(CActor* other);                    // +0xF0

    inline bool IsVisible() const { return m_Flags.Has(0x80); }
    inline bool HasRender() const { return HasPtr(m_pRender); }
    inline bool IsActive() const { return IsVisible() && m_Enabled && HasRender(); }
    inline bool IsGroup(u32 g) const { return m_Groups.Has(g); }
    inline bool HasFilter() const { return m_Flags2.Has(2); }
    inline const vector3& GetPosition() const { return m_Position; }
    inline float Health() const { return m_pHealth ? m_pHealth->m_Health : 0.0f; }
};

struct CCreature : CActor {};

inline bool CanCollide(CActor* a, CActor* b) {
    bool result = false;
    if (a->IsActive() && b->IsActive()) {
        if (!b->IsGroup(a->m_IgnoreGroups) &&
            b->IsGroup(a->m_HitGroups | a->m_HitGroups2) &&
            !a->IsGroup(b->m_IgnoreGroups) &&
            (!a->HasFilter() || a->CanBeHitBy(b)) &&
            (!b->HasFilter() || b->CanBeHitBy(a)))
            result = true;
    }
    return result;
}

struct CQuickVector {
    CActor** m_pBegin;
    CActor** m_pEnd;
    CActor** m_pCapacity;
    CActor* m_Data[300];
    inline void push_back(CActor* actor) {
        *m_pEnd = actor;
        m_pEnd++;
    }
};

struct CBox {
    vector3 Min, Max;
    inline void SetSphere(const vector3& center, float radius) {
        Min.X = center.X - radius;
        Min.Y = center.Y - radius;
        Min.Z = center.Z - radius;
        Max.X = center.X + radius;
        Max.Y = center.Y + radius;
        Max.Z = center.Z + radius;
    }
};

struct CPlayerAttack {
    float m_Damage;                   // 0x00
    float m_Radius;                   // 0x04
    float m_ObstacleRadius;           // 0x08
    char pad0C[0x20 - 0x0C];
    int m_Id;                         // 0x20
    int pad24;
    xbool m_UsePoint;                 // 0x28
    vector3 m_Point;                  // 0x2C
    float m_Time;                     // 0x38
};

struct CRecentAttack {
    CPlayerObject* m_pOwner;          // 0x00
    const CPlayerAttack* m_pAttack;   // 0x04
    int m_Index;                      // 0x08
    vector3 m_LocalPosition;          // 0x0C
    vector3 m_Position;               // 0x18
    float m_Time;                     // 0x24
};

struct CRecentPlayerAttacks {
    int pad00;
    CRecentAttack* m_pFirst;          // 0x04
    CRecentAttack* m_pLast;           // 0x08
};

struct CPlayerObject : CActor {
    char pad264[0x7C8 - 0x264];
    CRecentPlayerAttacks m_RecentAttacks; // 0x7C8
};

struct CDebugFlags {
    int On;
    int pad;
    int Enabled;
};

extern "C" {
extern const TypeInfo lbl_802A7D00; // CCreature
extern CDebugFlags lbl_8030A908;

vector3 WorldPosition__6CActorCFRC7vector3(const CActor* self, const vector3& local);
vector3 LocalPosition__6CActorCFRC7vector3(const CActor* self, const vector3& world);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
    const CActor*, CCollision&, const vector3& start, const vector3& delta, float radius);
unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char);
int HasRecentVictim__20CRecentPlayerAttacksP6CActor(const CRecentPlayerAttacks*, const CActor*);
void Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(CBox*, const vector3& start, float radius, const vector3& delta);

// CLevel::ListCollidingActors
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel*, CQuickVector&, const CBox&, int groups);
// CActor::ClosestPartWhichIntersectsSphere
int ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(const CActor*, vector3& hit, const vector3& center, float radius, u32 mask);
// CActor::FindClosestBlockingCollisionFromSphere, with a mask
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(const CActor*, CCollision&, const vector3& start, const vector3& delta, float radius, u32 mask);
// CPlayerAttack::ApplyPlayerAttack for one actor
void ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(const CPlayerAttack*, CActor*, const vector3& hit, int bone, CPlayerObject*);
// CPlayerAttack::BouncePlayerBack
void BouncePlayerBack__13CPlayerAttackCFR13CPlayerObjectRC7vector3(const CPlayerAttack*, CPlayerObject*, const vector3&);
// CRecentPlayerAttacks::Add, Find and FindLastObstacleCheck
void Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(CRecentPlayerAttacks*, CPlayerObject*, const CPlayerAttack*, int index, const vector3& local, const vector3& world);
CRecentAttack* Find__20CRecentPlayerAttacksCFi(CRecentPlayerAttacks*, int index);
CRecentAttack* FindLastObstacleCheck__20CRecentPlayerAttacksCFv(const CRecentPlayerAttacks*);
}

inline bool IsDebugOn() { return lbl_8030A908.Enabled && lbl_8030A908.On; }

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* info = actor->GetType();
    const TypeInfo* type = Type;
    if (type == info ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             type, info->m_pBase) != 0)) {
        result = true;
    }
    return result;
}

static inline CCreature* CreatureCast(CActor* actor) {
    return actor && IsKindOf<&lbl_802A7D00>(actor) ? (CCreature*)actor : 0;
}

extern "C" void ApplyPlayerAttack__13CPlayerAttackCFRC7vector3R13CPlayerObjecti(const CPlayerAttack* self, const vector3& position, CPlayerObject* player, int index) {
    CLevel* level = player->m_pLevel;
    float radius = self->m_Radius != 0.0f ? self->m_Radius : 0.5f;
    CBox box;
    CQuickVector actors;
    actors.m_pBegin = actors.m_Data;
    actors.m_pEnd = actors.m_Data;
    actors.m_pCapacity = actors.m_Data + 300;
    CRecentAttack* recent = index >= 0 ? Find__20CRecentPlayerAttacksCFi(&player->m_RecentAttacks, index) : 0;

    if (self->m_UsePoint) {
        vector3 point = WorldPosition__6CActorCFRC7vector3(player, self->m_Point);
        box.SetSphere(point, radius);
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, 0x401);
        for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
            CActor* actor = *p;
            if (!actor->IsActive())
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (actor->IsGroup(2))
                continue;
            vector3 hit = actor->GetPosition() - point;
            if (!(hit.SquaredLength() < x_sqr(actor->m_Radius + radius)))
                continue;
            int bone = ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(actor, hit, point, radius, 0x40);
            if (bone < 0)
                continue;
            if (HasRecentVictim__20CRecentPlayerAttacksP6CActor(&player->m_RecentAttacks, actor))
                continue;
            if (IsDebugOn()) {
                xcolor color(255, 255, 255, 255);
            }
            ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(self, actor, hit, bone, player);
        }

        if (self->m_ObstacleRadius > 0.0f) {
            CRecentAttack* last = FindLastObstacleCheck__20CRecentPlayerAttacksCFv(&player->m_RecentAttacks);
            if (level->m_pWorldActor)
                actors.push_back(level->m_pWorldActor);
            vector3 start = !last ? player->m_Position : last->m_Position;
            vector3 delta = point - start;
            if (IsDebugOn()) {
                xcolor startColor(255, 255, 255, 255);
                xcolor endColor(255, 255, 255, 255);
            }
            xbool blocked = 0;
            for (CActor** p = actors.m_pBegin; p != actors.m_pEnd && !blocked; p++) {
                CActor* actor = *p;
                if (CreatureCast(actor))
                    continue;
                if (actor == player)
                    continue;
                if (!actor->IsGroup(1) && !actor->IsGroup(2) && !actor->IsGroup(0x100))
                    continue;
                if (actor->Health() != 0.0f)
                    continue;
                CCollision collision;
                unsigned char flags = NonCollidingFaceFlags__15CollisionOctreev();
                SetNonCollidingFaceFlags__15CollisionOctreeUc(flags | 0x20);
                blocked = FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
                    actor, collision, start, delta, self->m_ObstacleRadius);
                SetNonCollidingFaceFlags__15CollisionOctreeUc(flags);
                if (blocked) {
                    if (IsDebugOn()) {
                        xcolor color(255, 255, 255, 255);
                    }
                    BouncePlayerBack__13CPlayerAttackCFR13CPlayerObjectRC7vector3(self, player, WorldPosition__6CActorCFRC7vector3(player, vector3(0.0f, 0.0f, -1.0f)));
                    HitEvent event(self->m_Id, 0, 0, 1);
                    CCollision* previous = level->m_pCollision;
                    level->m_pCollision = &collision;
                    player->OnEvent(47, actor, &event);
                    level->m_pCollision = previous;
                }
            }
        }
        if (self->m_Time > 0.0f)
            Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(&player->m_RecentAttacks, player, self, -1, self->m_Point, point);
    } else if (!recent) {
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        box.SetSphere(position, radius);
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, 0x401);
        for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
            CActor* actor = *p;
            if (!actor->IsActive())
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (actor->IsGroup(2))
                continue;
            vector3 hit = actor->GetPosition() - position;
            if (!(hit.SquaredLength() < x_sqr(actor->m_Radius + radius)))
                continue;
            int bone = ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(actor, hit, position, radius, 0x40);
            if (bone < 0)
                continue;
            if (IsDebugOn()) {
                xcolor color(255, 255, 255, 255);
            }
            ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(self, actor, hit, bone, player);
        }
        if (index >= 0)
            Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(&player->m_RecentAttacks, player, self, index, LocalPosition__6CActorCFRC7vector3(player, position), position);
    } else {
        vector3 start = recent->m_Position;
        vector3 delta = position - start;
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&box, start, radius, delta);
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, 0x401);
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        CCollision collision;
        for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
            CActor* actor = *p;
            if (actor->IsGroup(2))
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(actor, collision, start, delta, radius, 0x40)) {
                if (IsDebugOn()) {
                    xcolor color(255, 255, 255, 255);
                }
                ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(self, actor, collision.m_Position, collision.m_Bone, player);
            }
        }
        if (self->m_ObstacleRadius > 0.0f) {
            if (IsDebugOn()) {
                xcolor color(255, 255, 255, 255);
            }
            if (level->m_pWorldActor)
                actors.push_back(level->m_pWorldActor);
            xbool blocked = 0;
            for (CActor** p = actors.m_pBegin; p != actors.m_pEnd && !blocked; p++) {
                CActor* actor = *p;
                if (CreatureCast(actor))
                    continue;
                if (actor == player)
                    continue;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
                        actor, collision, start, delta, self->m_ObstacleRadius)) {
                    blocked = 1;
                    BouncePlayerBack__13CPlayerAttackCFR13CPlayerObjectRC7vector3(self, player, WorldPosition__6CActorCFRC7vector3(player, vector3(0.0f, 0.0f, -1.0f)));
                }
            }
        }
        recent->m_Position = position;
        recent->m_LocalPosition = LocalPosition__6CActorCFRC7vector3(player, position);
    }
}
