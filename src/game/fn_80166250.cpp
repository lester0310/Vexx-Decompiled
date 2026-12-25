// Update__20CRecentPlayerAttacksFfR6CLevel (1260 B)
// PS2 name suggestion (high): CRecentPlayerAttacks::Update(f32, CLevel&)
// Built with -mps-float: retail reserves the paired-single half of each
// saved FPR (f29-f31), which is the 24-byte frame difference without it.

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

struct CFlags {
    u32 v;
    inline bool Has(u32 m) const { return (v & m) != 0; }
};

static inline bool HasPtr(const void* p) { return p != 0; }

struct CVirtualEntry {
    short Delta;
    short Index;
    xbool (*Func)(CActor*, CActor*);
};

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
    char pad58[0xA4 - 0x58];
    void* m_pRender;                  // 0xA4
    char padA8[0x21C - 0xA8];
    u32 m_HitGroups;                  // 0x21C
    u32 m_HitGroups2;                 // 0x220
    u32 m_IgnoreGroups;               // 0x224
    char pad228[0x260 - 0x228];
    CVirtualEntry* m_pVTable;         // 0x260

    inline bool IsVisible() const { return m_Flags.Has(0x80); }
    inline bool HasRender() const { return HasPtr(m_pRender); }
    inline bool IsActive() const { return IsVisible() && m_Enabled && HasRender(); }
    inline bool IsGroup(u32 g) const { return m_Groups.Has(g); }
    inline bool HasFilter() const { return m_Flags2.Has(2); }
    inline const vector3& GetPosition() const { return m_Position; }
    inline xbool CanBeHitBy(CActor* other) {
        CVirtualEntry* e = (CVirtualEntry*)((char*)m_pVTable + 0xF0);
        return e->Func((CActor*)((char*)this + e->Delta), other);
    }
};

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

struct CPlayerAttack {
    int pad0;
    float m_Radius;                   // 0x04
    char pad08[0x28 - 0x08];
    xbool m_Active;                   // 0x28
};

struct CPlayerObject {
    char pad[0x7D8];
    CActorList<CActor*> m_HitList;    // 0x7D8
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
CActor* Player__6CLevelCFi(void* level, int index);
int ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(CActor* actor, vector3* hit, const vector3* pos, float radius, int mask);
CActor** fn_80250748(CActor** first, CActor** last, CActor* const* value);
void ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(CPlayerAttack* attack, CActor* victim, vector3* hit, int bone, CPlayerObject* owner);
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

extern "C" void Update__20CRecentPlayerAttacksFfR6CLevel(CRecentPlayerAttacks* self, float dt, void* level) {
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

        if (!expired && it->m_pAttack->m_Active) {
            if (!built) {
                BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox(self, &box);
                built = 1;
                ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, &actors, &box, 0x401);
            }

            const vector3& pos = it->m_Position;
            float radius = it->m_pAttack->m_Radius;

            for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
                CActor* actor = *p;
                if (!actor->IsActive())
                    continue;
                if (actor == (CActor*)it->m_pOwner)
                    continue;
                if (actor->IsGroup(2))
                    continue;

                vector3 delta = actor->GetPosition() - pos;
                if (!(delta.SquaredLength() < x_sqr(actor->m_Radius + radius)))
                    continue;
                if (!actor->IsActive())
                    continue;

                CActor* player = Player__6CLevelCFi(level, 0);
                if (!CanCollide(actor, player))
                    continue;

                int bone = ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(actor, &delta, &pos, radius, 0x40);
                if (bone < 0)
                    continue;

                CActor* victim = actor;
                if (it->m_pOwner->m_HitList.Contains(victim))
                    continue;

                if (IsDebugOn()) {
                    xcolor color(255, 255, 255, 255);
                }

                ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(it->m_pAttack, actor, &delta, bone, it->m_pOwner);
            }
        }

        if (expired)
            it = fn_80250488(self, it);
        else
            it++;
    } while (it != self->m_pLast && self->m_pLast > self->m_pFirst);
}
