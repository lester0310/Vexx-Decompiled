#ifndef GAME_PICKUP_HPP
#define GAME_PICKUP_HPP
#pragma interface
// CPickup: an actor that can be picked up. Class and method names are from the PS2 build.
#include "game/actor.hpp"

class CPickup : public CActor {
public:
    CPickup(const char* name, const char* className, const char* geometryFileName);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual ~CPickup();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();  // INFERRED: the name
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "pickup_inlines"
inline CPickup::~CPickup() {}
#pragma interface

#endif
