

#include "game/player.hpp"

struct Actors {
    CActor* at(unsigned int offset) { return *(CActor**)((char*)begin + offset); }
    unsigned int size() { return end - begin; }
    int capacity;
    CActor** begin;
    CActor** end;
};

extern "C" {
extern const float fPLAYER_TO_POLE_COLLISION_RADIUS;
extern const float lbl_8027A5DC;
extern const float lbl_8027A5E0;
extern const float lbl_8027A5E4;
float x_sqrt__Ff(float);

static inline int ReadMode(CActorMode* mode, int missing) {
    int value = 0;
    if (!missing) value = mode->m_current;
    return value;
}

}

void CPlayerObject::CheckForPoleActorCollisions() {
    CActorMode* mode = m_mode.Get();
    int missing = mode == 0;
    if (ReadMode(mode, missing) == 27 || ReadMode(mode, missing) == 73)
        return;

    float radius;
    if (!unknown2124) radius = fPLAYER_TO_POLE_COLLISION_RADIUS;
    else radius = lbl_8027A5DC;
    Actors* actors = (Actors*)(unknown2688);
    unsigned int i = 0;
    if (i < (unsigned int)(actors->end - actors->begin)) {
        unsigned int offset = 0;
        vector3 delta;
        const vector3* pos = &m_position;
        float zero = lbl_8027A5E0;
        float height = lbl_8027A5E4;
        do {
            CActor* actor = ((Actors*)(unknown2688))->at(offset);
            vector3* d = &delta;
            int x = *reinterpret_cast<const int*>(&m_position.x);
            int y = *(int*)&pos->y;
            int z = *(int*)&pos->z;
            *(int*)&delta.x = x;
            *(int*)&d->y = y;
            *(int*)&d->z = z;
            const vector3* other = &actor->m_position;
            delta.x -= other->x;
            d->y -= other->y;
            d->z -= other->z;
            delta.y = zero;
            float len = x_sqrt__Ff(delta.x * delta.x + d->y * d->y + d->z * d->z);
            if (len < radius && pos->y <= PoleTopExtent(actor) + height &&
                pos->y >= PoleBottomExtent(actor) && actor->m_isActive &&
                !m_carried) {
                CActorMode* state = m_mode.Get();
                if (ReadMode(state, state == 0) != 54)
                    GrabPole(actor);
            }
            offset = ++i * 4;
        } while (i < ((Actors*)(unknown2688))->size());
    }
}
