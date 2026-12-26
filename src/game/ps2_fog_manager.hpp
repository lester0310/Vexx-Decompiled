#ifndef GAME_PS2_FOG_MANAGER_HPP
#define GAME_PS2_FOG_MANAGER_HPP
// CPS2FogManager: the fog of the GameCube
// In a header of its own, without #pragma interface: so the compiler makes the method table in the file of the class.
// Included by enemies_world_combat_tail_types.hpp, which has the base classes.

class CPS2FogManager : public CFogManager {
public:
    vector4 vectors[4];                     // 72

    CPS2FogManager();
    virtual ~CPS2FogManager();
    virtual void Activate();
    virtual void Deactivate();
    virtual void SetSphere(int i, float x, float y, float z, float w);
    virtual void SetPlane(int i, float x, float y, float z, float w);
    virtual void SetSphere(int i, const vector4& value);
    virtual void SetPlane(int i, const vector4& value);
    virtual void SetRange(float start, float end, float density);
    virtual void SetColor(color c);
};
#endif
