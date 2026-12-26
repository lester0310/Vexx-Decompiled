#ifndef GAME_PS2_ALPHA_MANAGER_HPP
#define GAME_PS2_ALPHA_MANAGER_HPP
// CPS2AlphaManager: draws the sorted transparent triangles
// A header of its own, without #pragma interface: the compiler makes the method table of the class in the file that defines its first virtual function.
// Include it through enemies_world_combat_tail_types.hpp, which has the base class.

class CPS2AlphaManager : public CAlphaManager {
public:
    virtual void SystemDraw(const matrix4& world);  // 1
    virtual ~CPS2AlphaManager();                    // 2
};

#endif
