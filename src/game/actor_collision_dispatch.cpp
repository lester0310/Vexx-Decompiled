#include "actor_lifecycle.hpp"

extern "C" {
int fn_800D3EE8(LifeActor*, LifeActor*, int, const void*, const void*);

// CActor::SendMessageTo
int fn_800D3EC8(LifeActor* from, LifeActor* to, int message, const void* first, const void* second) {
    return fn_800D3EE8(from, to, message, first, second);
}

// CActor::SendMessageFrom
int fn_800D3EE8(LifeActor* from, LifeActor* to, int message, const void* first, const void* second) {
    int handled = 0;
    if (to) handled = to->handleMessage(from, message, first, second);
    return handled;
}
}
