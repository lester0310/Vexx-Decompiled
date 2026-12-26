#ifndef GAME_COLLISION_SUBSPACE_HPP
#define GAME_COLLISION_SUBSPACE_HPP

// CCollisionSubspace: the actors near a movement, so that all tests of one movement look at them only (4036 bytes). The class name is from the PS2
// build; INFERRED: the other names. The file that includes this needs a complete vector3 first.
class CActor;
class CLevel;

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
    struct CActors {
        CActors() {
            m_first = m_items;
            m_last = m_first;
            m_end = m_first + 1000;
        }

        CActor** m_first;
        CActor** m_last;
        CActor** m_end;
        CActor* m_items[1000];
    };

    CBox& Bounds() { return m_bounds; }
    void SetActors(const CLevel& level, int kinds);

    CBox m_bounds;     // 0
    CActors m_actors;  // 24
};

#endif
