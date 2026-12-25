#ifndef GAME_MORPH_TARGETS_HPP
#define GAME_MORPH_TARGETS_HPP
// CMorphTargets: the morph targets of a dynamic mesh
// A header of its own, without #pragma interface: the compiler makes the method table of the class in the file that defines its first virtual function.
// Include it through enemies_world_combat_tail_types.hpp, which has the base class.

class CMorphTargets : public CMorphTargetsBase {
public:
    MorphPoint* points;                     // 20
    u16 setCount;                           // 24
    MorphPoints* sets;                      // 28
    MorphPoints* targets;                   // 32

    CMorphTargets();                // inline in the file of the dynamic mesh, the only one that uses it
    virtual ~CMorphTargets();
    virtual int LoadTargetData(Iff& iff);
};

#endif
