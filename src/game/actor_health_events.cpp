#include "actor_lifecycle.hpp"

extern "C" {
void HandleTriggeredLinkEvent__6CActorFUcP6CActor() {}
void HandleDeath__6CActorFv(LifeActor* a) { a->notify(22, 0); }

inline float smaller(float x, float y) { return x <= y ? x : y; }

// CActor::GainHealth
void GainHealth__6CActorFfiPC10CCollision(LifeActor* a, float amount, int limit) {
    if (!a->active || !a->getHealth() || !(amount > 0.0f)) return;
    LifeHealth* health = a->health;
    health->current += amount;
    if (limit) health->current = smaller(health->current, a->maxHealth());
}
}
