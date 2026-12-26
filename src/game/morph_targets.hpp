#ifndef GAME_MORPH_TARGETS_HPP
#define GAME_MORPH_TARGETS_HPP
// CMorphTargets: the morph targets of a dynamic mesh. Class and function names are from the PS2 build; INFERRED: the names of the fields.
// A header of its own, without #pragma interface: the compiler makes the method table of the class in the file that defines its first virtual function.
#include "game/morph.hpp"

// The points of one target that one group of vertices needs. A target has the same form, with its groups in place of points.
struct MorphPoints {
    MorphPoints() : count(0), unknown2(0), points(0) {}

    unsigned short count;
    unsigned short unknown2;
    int points;  // 4: an index in the file, then a pointer
};
struct MorphPoint {
    int words[4];
};

inline Morph::CMorphTargetsBase::CMorphTargetsBase() : m_vertices(0), m_ranges(0), m_count(0), m_firstRanges(0) {}

class CMorphTargets : public Morph::CMorphTargetsBase {
public:
    CMorphTargets();  // inline in the file of the dynamic mesh, the only one that uses it
    virtual ~CMorphTargets();
    virtual int LoadTargetData(Iff& iff);

    MorphPoint* m_points;       // 20
    unsigned short m_setCount;  // 24
    MorphPoints* m_sets;        // 28
    MorphPoints* m_targets;     // 32
};

#endif
