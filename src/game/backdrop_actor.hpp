#ifndef GAME_BACKDROP_ACTOR_HPP
#define GAME_BACKDROP_ACTOR_HPP
// CBackdrop. Class and function names are from the PS2 build.
// In a header without #pragma interface: so the compiler makes the method table in Backdrop.cpp.
#include "game/actor.hpp"

// An actor that stays around the camera, such as the sky
class CBackdrop : public CActor {
public:
    CBackdrop(const char* name, const char* className, const char* geometryFileName);
    virtual void Render();
    virtual ~CBackdrop();
    virtual void UpdatePosition();  // 98

    void Initialize();
    void GetCurrentCameraPosition(vector3& position);
};

#endif
