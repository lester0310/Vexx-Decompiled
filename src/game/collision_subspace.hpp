#ifndef GAME_COLLISION_SUBSPACE_HPP
#define GAME_COLLISION_SUBSPACE_HPP

// CCollisionSubspace: the actors near a movement, so that all tests of one movement look at them only (4036 bytes). The class name is from the PS2
// build; INFERRED: the other names. The file that includes this needs a complete vector3 first.
class CActor;
class CLevel;

// The part of CQuickVector<CActor*> that the movement uses. INFERRED: the function names.
struct CActorArray {
    CActor** first;
    CActor** last;
    void clear() { last = first; }
    CActor** begin() const { return first; }
    CActor** end() const { return last; }
    void push_back(CActor* const& actor) {
        *last = actor;
        ++last;
    }
    // Returns how many were removed. The last actor takes the free place.
    int remove(CActor* const& actor) {
        int count = 0;
        for (CActor** it = first; it != last;) {
            if (*it == actor) {
                ++count;
                *it = last[-1];
                --last;
            } else ++it;
        }
        return count;
    }
    bool empty() const { return last <= first; }
};
// Room for a fixed number of actors that somebody else owns.
struct CActorBuffer : CActorArray {
    CActor** limit;
    CActorBuffer() {}
    void Attach(CActor** items, int count) {
        first = items;
        last = first;
        limit = first + count;
    }
    CActorBuffer(CActor** items, int count) {
        first = items;
        last = first;
        limit = first + count;
    }
};

class CCollisionSubspace {
public:
    struct CBox {
        void Set(const vector3& center, float radius) {
            m_low.x = center.x - radius;
            m_low.y = center.y - radius;
            m_low.z = center.z - radius;
            m_high.x = center.x + radius;
            m_high.y = center.y + radius;
            m_high.z = center.z + radius;
        }

        vector3 m_low, m_high;
    };
    // An array with room for a fixed number of actors
    struct CActors : CActorBuffer {
        CActors() : CActorBuffer(m_items, 1000) {}

        CActor* m_items[1000];
    };

    CBox& Bounds() { return m_bounds; }
    void SetActors(const CLevel& level, int kinds);

    CBox m_bounds;     // 0
    CActors m_actors;  // 24
};

#endif
