#include "actor_lifecycle.hpp"

extern "C" {
int fn_800D3EE8(LifeActor*, LifeActor*);
int fn_800D3EC8(LifeActor* a, LifeActor* other) {
    return fn_800D3EE8(a, other);
}

int fn_800D3EE8(LifeActor* a, LifeActor* other) {
    return !other ? 0 : other->query(a);
}
}
