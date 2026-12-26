#ifndef GAME_SKY_COLOR_SPHERE_HPP
#define GAME_SKY_COLOR_SPHERE_HPP
// CSkyColorSphere: the sphere with the colours of the sky. Class and function names are from the PS2 build. SkyColorSphere.cpp writes the
// method table.
#pragma interface
#include "game/backdrop_actor.hpp"

class CSkyColorSphere : public CBackdrop {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    CSkyColorSphere(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);
    virtual void Setup();
    virtual ~CSkyColorSphere();  // in the block of shared destructors
    void Initialize();
};

#endif
