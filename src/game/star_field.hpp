#ifndef GAME_STAR_FIELD_HPP
#define GAME_STAR_FIELD_HPP
// CStarField: the stars of the night sky. Class and function names are from the PS2 build. StarField.cpp writes the method table.
#pragma interface
#include "game/backdrop_actor.hpp"

class CStarField : public CBackdrop {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    CStarField(const char* name, const char* className, const char* geometryFileName);
    virtual ~CStarField();
    void Initialize();
};

#endif
