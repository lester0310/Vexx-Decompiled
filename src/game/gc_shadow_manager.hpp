#ifndef GAME_GC_SHADOW_MANAGER_HPP
#define GAME_GC_SHADOW_MANAGER_HPP
// CPS2ShadowManager: draws the shadows on the GameCube
// In a header of its own, without #pragma interface: so the compiler makes the method table in the file of the class.
// Included by enemies_world_combat_tail_types.hpp, which has the base classes.

class CPS2ShadowManager : public CShadowManager {
public:
    Mtx34 lightToTexture;                   // 1096
    Mtx34 worldToTexture;                   // 1144
    vector3 direction;                      // 1192

    CPS2ShadowManager();
    virtual ~CPS2ShadowManager();
    virtual void Begin();
    virtual void End();
    virtual void SetTarget(int, ShadowTarget*);
    virtual int WasVisible(void* mesh, const ShadowActor* target);
    virtual void CreateBitmap();
    virtual void DestroyBitmap();
    virtual void unused9();
    virtual void unused10();
};
#endif
