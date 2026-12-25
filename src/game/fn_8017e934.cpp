// Vexx (GJXP51) - fn_8017e934
// Address: 0x8017E934 - 0x8017ED88 (size 0x454)
// Symbol: ActivateAutoTargetSystem__13CPlayerObjectFv
//
// Automatic target selection. Owns .rodata 0x8027A748-0x8027A754, so the float constants must stay
// literals. Compiled with -mps-float. Member names are descriptive.

struct CActor;
struct CPlayerCamera;

struct vector3 {
    float x, y, z;

    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct quaternion {
    float x, y, z, w;
};

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
};

struct CActorNode {
    CActorNode* m_next; // 0
    CActorNode* m_prev; // 4
    safe_ptr m_value;   // 8
};

struct CActorPtrList {
    CActorNode* m_node;
};

struct CActorIterator;

struct CListIterator {
    CActorNode* m_node;
    bool IsNot(const CActorNode* node) const { return m_node != node; }

    CActor* operator*() const;
    void operator++() { m_node = m_node->m_next; }
    bool operator!=(CListIterator other) const { return m_node != other.m_node; }
};

extern "C" {
int FollowBehavior__13CJinxedCameraCFv(CPlayerCamera*);
CListIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(CActorPtrList*, ...);
CListIterator SetThickness__4CFogPc(CActorPtrList*, ...); // end
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
float x_atan2__Fff(float, float);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
float x_MinAngleDiff__Fff(float, float);
void fn_802256C0(CActorIterator*); // advance
}

inline CActor* CListIterator::operator*() const { return __opP6CActor__Ct8safe_ptr1Z6CActor(&m_node->m_value); }

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

struct CActorList {
    CActor* m_first; // 0
    int m_4;
    int m_count;     // 8
};

struct CPlayerCamera {
    char pad0[172];
    CActorList* m_actors;    // 172
    char padB0[900 - 176];
    CActorPtrList m_targets; // 900
};

// Walks the actors of a level.
struct CActorIterator {
    CActor* m_actor;

    CActorIterator() : m_actor(0) {}
    bool IsNot(const CActor* actor) const { return m_actor != actor; }
    CActorIterator(const CPlayerCamera* level) {
        CActorList* list = level->m_actors;
        m_actor = list->m_count != 0 ? list->m_first : 0;
    }
    CActor* operator*() const { return m_actor; }
    void operator++() { fn_802256C0(this); }
    bool operator!=(CActorIterator other) const { return m_actor != other.m_actor; }
};

struct CSchizoRotation {
    int m_isQuaternion;      // 0
    quaternion m_quaternion; // 4
    vector3 m_angles;        // 20

    vector3 Angles() const {
        if (m_isQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CHealth {
    int m_0;
    float m_value; // 4
};

struct CActor {
    char pad0[52];
    unsigned int m_category;    // 52
    char pad38[72 - 56];
    vector3 m_position;         // 72
    char pad54[88 - 84];
    CPlayerCamera* m_level;     // 88
    char pad5C[244 - 92];
    CSchizoRotation m_rotation; // 244
    char pad114[512 - 276];
    CHealth* m_health;          // 512

    const vector3& Position() const { return m_position; }
    bool HasCategory(unsigned int mask) const { return (m_category & mask) != 0; }
    bool IsDead() const { return m_health == 0 || m_health->m_value <= 0.0f; }
};

struct CTarget {
    CActor* m_actor;    // 0
    float m_angle;      // 4
    float m_distance;   // 8
    vector3 m_offset;   // 12

    CTarget() {}
    CTarget(CActor* actor, float angle, float distance, const vector3& offset)
        : m_actor(actor), m_angle(angle), m_distance(distance), m_offset(offset) {}
    void Reset() {
        m_actor = 0;
        m_distance = 9999999.0f;
    }
    bool IsBetter(const CTarget& other) const { return m_distance < other.m_distance; }
};

// Finds the closest target in front of its owner.
struct CTargetFinder {
    int m_0;
    CActor* m_owner;   // 4
    float m_maxAngle;  // 8
    float m_range;     // 12, squared
    CTarget m_best;    // 16

    void Consider(CActor* actor) {
        vector3 offset = actor->Position();
        offset -= m_owner->Position();
        float distance = offset.LengthSquared();
        if (distance < m_range) {
            float heading = x_atan2__Fff(offset.x, offset.z) + 3.1415927f;
            float angle = x_MinAngleDiff__Fff(heading, m_owner->m_rotation.Angles().y);
            if (Abs(angle) < m_maxAngle) {
                CTarget target(actor, angle, distance, offset);
                if (target.IsBetter(m_best)) {
                    m_best = target;
                }
            }
        }
    }
};

struct CPlayerObject : CActor {
    char pad204[2840 - 516];
    CTargetFinder m_finder; // 2840
    float m_2880;           // 2880

    bool IsOtherCreature(const CActor* actor) const { return actor->HasCategory(8) && this != actor; }
};

static inline void FindAmongTargets(CTargetFinder& finder, CListIterator first, CActorNode* last) {
    finder.m_best.Reset();
    for (CListIterator it = first; it.IsNot(last); ++it) {
        CActor* actor = *it;
        if (actor && !actor->IsDead()) {
            finder.Consider(actor);
        }
    }
}

// The end is read out before the finder is reset.
static inline void FindAmongActors(CTargetFinder& finder, CActorIterator first, CActorIterator end, CPlayerObject* self) {
    CActor* last = end.m_actor;
    finder.m_best.Reset();
    for (CActorIterator it = first; it.IsNot(last); ++it) {
        CActor* actor = *it;
        if (actor && self->IsOtherCreature(actor)) {
            finder.Consider(actor);
        }
    }
}

// Picks the target to aim at: from the camera list normally, from all creatures in follow mode 16.
extern "C" void ActivateAutoTargetSystem__13CPlayerObjectFv(CPlayerObject* self) {
    bool lockedOn = (FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16) != 0;
    if (!lockedOn) {
        CActorPtrList* targets = &self->m_level->m_targets;
        CListIterator first = begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(targets);
        CListIterator last = SetThickness__4CFogPc(targets);
        FindAmongTargets(self->m_finder, first, last.m_node);
    } else {
        CActorIterator first(self->m_level);
        FindAmongActors(self->m_finder, first, CActorIterator(), self);
    }
    self->m_2880 = 0.0f;
}
