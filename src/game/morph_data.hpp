#ifndef GAME_MORPH_DATA_HPP
#define GAME_MORPH_DATA_HPP

// The state of a playing animation and of the morph targets. Namespace and class names are from the PS2 build; member names are descriptive.
// In a header of its own, because GCC would write out the inline functions of morph.hpp in Morph.cpp.
#pragma interface

#include "game/actor_math.hpp"

// Where an animation stands in its keys
namespace Anim {
struct CStreamData {
    CStreamData()
        : m_animation(-1), m_time(0.0f), m_speed(1.0f), m_speedScale(1.0f), m_mode(0), m_direction(1), m_firstKey(0), m_secondKey(0), m_fraction(0.0f),
          m_weight(1.0f), m_keep(1.0f, 1.0f, 1.0f), m_remove(0.0f, 0.0f, 0.0f) {}

    int m_animation;      // 0: -1 for none
    float m_time;         // 4
    float m_speed;        // 8
    float m_speedScale;   // 12: another factor, from the blend of two animations
    int m_mode;           // 16: how it plays. 1, 3, 5 and 7 are 0, 2, 4 and 6 with a wait for the end; 2, 3, 6 and 7 play backwards
    short m_direction;    // 20: 1 or -1
    short m_firstKey;     // 22
    short m_secondKey;    // 24
    float m_fraction;     // 28: between the two keys
    float m_weight;       // 32
    vector3 m_keep;       // 36: for each axis, 1: the movement of the root counts
    vector3 m_remove;     // 48: for each axis, 1: the movement of the root goes to the actor and not to the mesh
};
}

namespace Morph {
// An expression that comes, stays and goes
class CLayerData {
public:
    CLayerData() : m_isActive(0), m_time(0.0f), m_weight(0.0f), m_morph(-1), m_maximum(1.0f), m_fadeInTime(0.0f), m_holdTime(0.0f), m_fadeOutTime(0.0f) {}
    void Update(float time);
    void Start(int morph, float maximum, float fadeInTime, float holdTime, float fadeOutTime) {
        m_time = 0.0f;
        m_morph = morph;
        m_maximum = maximum;
        m_fadeInTime = fadeInTime;
        m_holdTime = holdTime;
        m_fadeOutTime = fadeOutTime;
        m_isActive = 1;
    }

    int m_isActive;       // 0
    float m_time;         // 4
    float m_weight;       // 8
    int m_morph;          // 12: the number of its morph stream, -1 for none
    float m_maximum;      // 16: of the weight
    float m_fadeInTime;   // 20
    float m_holdTime;     // 24
    float m_fadeOutTime;  // 28
};

class CMorphSubstream;
class CMorphTargetsBase;

// For each vertex, the four targets that move it most
class CMorphTable {
public:
    struct CEntry {
        CEntry() : m_count(0) {}

        int m_count;
        int m_ids[4];            // -1 for none
        float m_weights[4];
    };

    CMorphTable(int count) : m_count(count), m_entries(new CEntry[count]) {}
    ~CMorphTable() {
        delete[] m_entries;
        m_entries = 0;
    }
    void Reset();
    void Add(const CMorphSubstream& stream, const CMorphTargetsBase& targets, float weight, int layer);

    int m_count;
    CEntry* m_entries;
};
}

#endif
