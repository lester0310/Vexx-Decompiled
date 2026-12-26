#ifndef GAME_BACKDROP_CLASS_HPP
#define GAME_BACKDROP_CLASS_HPP
#pragma interface
// Actors far away that stay around the camera. Class names are from the PS2 build and the table of actor types; member names are descriptive.
#include "game/actor.hpp"

// An actor that stays around the camera, such as the sky
class CBackdrop : public CActor {
public:
    CBackdrop(const char* name, const char* className, const char* geometryFileName);
    virtual void Render();
    virtual ~CBackdrop();
    virtual void UpdatePosition();  // 98

    void GetCurrentCameraPosition(vector3& position);
};

// Keeps the distance to the camera that it has in the level file
class CInitialPositionBackdrop : public CBackdrop {
public:
    CInitialPositionBackdrop(const char* name, const char* className, const char* geometryFileName);
    virtual void Setup();
    virtual ~CInitialPositionBackdrop();
    virtual void UpdatePosition();

    vector3 m_offset;  // 616
};

// They differ in the order of drawing: the nearer ones come later.
#define BACKDROP_CLASS(Class)                                                                  \
    class Class : public CInitialPositionBackdrop {                                            \
    public:                                                                                    \
        Class(const char* name, const char* className, const char* geometryFileName);          \
        virtual ~Class();                                                                      \
        void Initialize();                                                                     \
    }
BACKDROP_CLASS(CAsteroidBelt);
BACKDROP_CLASS(CCentralIsland);
BACKDROP_CLASS(CClouds);
BACKDROP_CLASS(CMeteor);
BACKDROP_CLASS(COuterIsland);
#undef BACKDROP_CLASS

#endif
