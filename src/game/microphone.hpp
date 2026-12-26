#ifndef GAME_MICROPHONE_HPP
#define GAME_MICROPHONE_HPP
// CMicrophone: the actor that hears the 3D sounds of a level. Class and function names are from the PS2 build.

#pragma interface  // Microphone.cpp writes the method table

#include "game/actor.hpp"

class CMicrophone : public CActor {
public:
    CMicrophone(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);  // 2
    virtual ~CMicrophone();           // 91
    void Initialize();

    int m_isDisabled;  // 616. INFERRED: the name
};
#endif
