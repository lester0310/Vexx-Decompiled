#ifndef GAME_CACTORASSOCIATES_HPP
#define GAME_CACTORASSOCIATES_HPP
#include "actor_list.hpp"

class CActorAssociates : public CGameClassAllocator {
public:
    CActorAssociates();
    ~CActorAssociates();
private:
    #ifndef TARGET_GC
    // ProDG reserves a word for the empty allocator base; modern Linux C++
    // applies empty-base optimization, so reserve that word explicitly here.
    unsigned int unknown_0;
#endif
    safe_ptr<CActor> actor_4;
    safe_ptr<CActor> actor_10;
    unsigned int unknown_1c;
    unsigned int unknown_20;
    safe_ptr<CActor> actor_24;
    safe_ptr<CActor> actor_30;
    typedef x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > > ActorList;
    union ListStorage { void *alignment; unsigned char bytes[sizeof(ActorList)]; } actors_3c;
};
#endif
