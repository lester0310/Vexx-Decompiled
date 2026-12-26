#ifndef GAME_SCREEN_PROXY_HPP
#define GAME_SCREEN_PROXY_HPP
// CScreenProxy: an actor that stands for the screen of its level ("Widget: Screen proxy"). Class and function names are from the PS2 build.
// actor_8008417c.cpp writes the method table.
#pragma interface
#include "game/actor.hpp"

class CScreenProxy : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    CScreenProxy(const char* name, const char* className, const char* geometryFileName);
    virtual int ParseProperty(CTextFileParser& parser);  // 46
    virtual void Setup();                                // 49
    virtual ~CScreenProxy();                             // 91: 0x80231514, among the shared copies of inline functions
    void Initialize();
};

#endif
