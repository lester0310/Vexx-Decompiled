// Update__20CRecentPlayerAttacksFfR6CLevel (1260 B)
// PS2 name suggestion (high): CRecentPlayerAttacks::Update(f32, CLevel&)
// Built with -mps-float: retail reserves the paired-single half of each
// saved FPR (f29-f31), which is the 24-byte frame difference without it.

#include "game/player.hpp"

typedef int xbool;
typedef unsigned int u32;

static inline bool Has(const u32& flags, u32 flag) { return (flags & flag) != 0; }

static inline bool IsVisible(const CActor* actor) { return Has(actor->m_settings, 0x80); }

static inline bool HasPtr(const void* p) { return p != 0; }

static inline bool HasRender(const CActor* actor) { return HasPtr(actor->m_collision.Get()); }

static inline bool IsActive(const CActor* actor) { return IsVisible(actor) && actor->m_isActive && HasRender(actor); }

static inline bool IsGroup(const CActor* actor, u32 g) { return Has(actor->m_kinds, g); }

static inline bool HasFilter(const CActor* actor) { return Has(actor->m_privateSettings, 2); }

inline bool CanCollide(CActor* a, CActor* b) {
    bool result = false;
    if (IsActive(a) && IsActive(b)) {
        if (!IsGroup(b, a->m_alsoIgnores) &&
            IsGroup(b, a->m_collidesWith | a->m_ignores) &&
            !IsGroup(a, b->m_alsoIgnores) &&
            (!HasFilter(a) || a->ShouldCollideWith(*b)) &&
            (!HasFilter(b) || b->ShouldCollideWith(*a)))
            result = true;
    }
    return result;
}

inline float x_sqr(float x) { return x * x; }

static inline float SquaredLength(const vector3& v) { return (v.x * v.x) + (v.y * v.y) + (v.z * v.z); }

static inline const vector3& GetPosition(const CActor* actor) { return actor->m_position; }

struct xcolor {
    unsigned char R, G, B, A;
    inline xcolor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        A = a;
        R = r;
        G = g;
        B = b;
    }
};

template <class T> struct CActorList {
    int pad;
    T* m_pFirst;
    T* m_pLast;
    inline T* begin() const { return m_pFirst; }
    inline T* end() const { return m_pLast; }
    inline bool Contains(const T& value) const;
};

struct CQuickVector {
    CActor** m_pBegin;
    CActor** m_pEnd;
    CActor** m_pCapacity;
    CActor* m_Data[300];
};

struct CBox {
    vector3 Min, Max;
};

struct CRecentAttack {
    CPlayerObject* m_pOwner;          // 0x00
    CPlayerAttack* m_pAttack;         // 0x04
    char pad08[0x18 - 0x08];
    vector3 m_Position;               // 0x18
    float m_Time;                     // 0x24
};

struct CDebugFlags {
    int On;
    int pad;
    int Enabled;
};

extern "C" {
extern const float lbl_80276FCC;
extern CDebugFlags lbl_8030A908;

void BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox(void* self, CBox* box);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(void* level, CQuickVector* actors, CBox* box, int mask);
CActor** fn_80250748(CActor** first, CActor** last, CActor* const* value);
CRecentAttack* fn_80250488(void* list, CRecentAttack* it);
}

template <class T> inline bool CActorList<T>::Contains(const T& value) const {
    return fn_80250748(begin(), end(), &value) != end();
}

struct CRecentPlayerAttacks {
    int pad;
    CRecentAttack* m_pFirst;
    CRecentAttack* m_pLast;
};

inline bool IsDebugOn() { return lbl_8030A908.Enabled && lbl_8030A908.On; }

extern "C" void Update__20CRecentPlayerAttacksFfR6CLevel(CRecentPlayerAttacks* self, float dt, CLevel* level) {
    CBox box;
    CQuickVector actors;
    actors.m_pBegin = actors.m_Data;
    actors.m_pEnd = actors.m_Data;
    actors.m_pCapacity = actors.m_Data + 300;
    xbool built = 0;

    CRecentAttack* it = self->m_pFirst;
    if (it == self->m_pLast || self->m_pLast <= it)
        return;

    do {
        xbool expired = 0;
        if (it->m_Time > lbl_80276FCC) {
            it->m_Time -= dt;
            if (it->m_Time <= lbl_80276FCC)
                expired = 1;
        }

        if (!expired && it->m_pAttack->m_usesPoint) {
            if (!built) {
                BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox(self, &box);
                built = 1;
                ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, &actors, &box, 0x401);
            }

            const vector3& pos = it->m_Position;
            float radius = it->m_pAttack->m_radius;

            for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
                CActor* actor = *p;
                if (!IsActive(actor))
                    continue;
                if (actor == (CActor*)it->m_pOwner)
                    continue;
                if (IsGroup(actor, 2))
                    continue;

                vector3 delta = GetPosition(actor) - pos;
                if (!(SquaredLength(delta) < x_sqr(actor->m_radius + radius)))
                    continue;
                if (!IsActive(actor))
                    continue;

                CActor* player = level->Player(0);
                if (!CanCollide(actor, player))
                    continue;

                int bone = actor->ClosestPartWhichIntersectsSphere(delta, pos, radius, 0x40);
                if (bone < 0)
                    continue;

                CActor* victim = actor;
                if (reinterpret_cast<CActorList<CActor*>&>(it->m_pOwner->m_recentAttacks[4]).Contains(victim))
                    continue;

                if (IsDebugOn()) {
                    xcolor color(255, 255, 255, 255);
                }

                it->m_pAttack->ApplyPlayerAttack(*actor, delta, bone, *it->m_pOwner);
            }
        }

        if (expired)
            it = fn_80250488(self, it);
        else
            it++;
    } while (it != self->m_pLast && self->m_pLast > self->m_pFirst);
}
