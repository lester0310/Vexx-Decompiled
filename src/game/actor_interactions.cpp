#include "actor_lifecycle.hpp"

extern "C" {
void fn_800D41E4(LifeActor* a) { a->notify(26, 0); }
void HandleRelease__6CActorFv(LifeActor* a) { a->notify(37, 0); }

int CanBePickedUp__6CActorCFRC6CActor(const LifeActor* a, const LifeActor* other) {
    return a->has(512) && other->has(8);
}
int CanPickUp__6CActorCFRC6CActor(const LifeActor* a, const LifeActor* other) {
    return a->has(8) && other->has(512);
}

void PickUp__6CActorFR6CActor(LifeActor* a, LifeActor* other) {
    other->methods->send.invoke(reinterpret_cast<char*>(other) + other->methods->send.offset, a);
    a->methods->receive.invoke(reinterpret_cast<char*>(a) + a->methods->receive.offset, other);
}
void HandlePickUp__6CActorFR6CActor(LifeActor* a, LifeActor* other) { a->notify(34, other); }
void HandleBeingPickedUp__6CActorFR6CActor(LifeActor* a, LifeActor* other) { a->notify(33, other); }
void HandleNotBeingPickedUp__6CActorFR6CActor(LifeActor* a, LifeActor* other) { a->notify(30, other); }

extern int lbl_8030A96C[];
void* __ct__7CSoundsFv(void*);
void __dt__7CSoundsFv(void*, int);
int LoadSound__7CSoundsFRC10CSoundInfoii(void*, int, int, int);
int LoadSound__6CActorFRC10CSoundInfoi(LifeActor* a, int sound, int option) {
    int result = 0;
    if (!lbl_8030A96C[1]) {
        if (!a->sounds) {
            void* sounds = __ct__7CSoundsFv(__nw__19CGameClassAllocatorUi(24));
            if (a->sounds) __dt__7CSoundsFv(a->sounds, 3);
            a->sounds = sounds;
        }
        result = LoadSound__7CSoundsFRC10CSoundInfoii(a->sounds, sound, option, 1);
    }
    return result;
}
void HandlePlayedSound__6CActorFRC10CSoundInfoiii(LifeActor* a, int, int, int count, int enabled) {
    if (enabled && count > 0) a->options |= 0x200000;
}
int ModeTable__6CActorCFv(LifeActor* a) {
    return a->component ? a->component->value : 0;
}
int ModeHierarchy__6CActorCFv() { return 0; }
}
