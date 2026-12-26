#ifndef GAME_PICKUP_HPP
#define GAME_PICKUP_HPP
#pragma interface
// CPickup: an actor that can be picked up. Class and method names are from the PS2 build.
#include "game/actor.hpp"

class CPickup : public CActor {
public:
    CPickup(const char* name, const char* className, const char* geometryFileName);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual ~CPickup() {}

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();  // INFERRED: the name
};

// A piece of an item that the player collects
class CShardPickup : public CPickup {
public:
    CShardPickup(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);
    virtual ~CShardPickup();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

#endif
