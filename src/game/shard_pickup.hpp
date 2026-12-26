#ifndef GAME_SHARD_PICKUP_HPP
#define GAME_SHARD_PICKUP_HPP
// CShardPickup. In a header of its own, because ShardPickup.cpp writes its method table and pickup.cpp that of CPickup.
#pragma interface
#include "game/pickup.hpp"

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
