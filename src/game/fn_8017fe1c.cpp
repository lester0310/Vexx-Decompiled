

#include "game/player.hpp"

struct VecEntry {
    int id;
    float timer;
};

struct Vec8 {
    void* allocator;
    VecEntry* begin;
    VecEntry* end;

    inline unsigned int Size() const {
        return (unsigned int)(end - begin);
    }
    inline VecEntry& operator[](int i) {
        return *(i + begin);
    }
};

extern "C" {
extern float fPLAYER_BUTTON_PRESS_DECAY_TIME;
void fn_802519C4(Vec8* vec, VecEntry* it);

}

void CPlayerObject::UpdatePendingButtonPresses(float dt) {
    unsigned int i = 0;
    while (i < ((Vec8*)(m_pendingButtonPresses))->Size()) {
        Vec8* vec = (Vec8*)(m_pendingButtonPresses);
        (*vec)[i].timer += dt;
        if ((*vec)[i].timer >= fPLAYER_BUTTON_PRESS_DECAY_TIME) {
            fn_802519C4(vec, &(*vec)[i]);
        } else {
            i++;
        }
    }

    Vec8* vec2 = (Vec8*)(m_pendingButtonPresses);
    if (vec2->Size() != 0) {
        if (AttemptToHandleButtonPress(vec2->begin[0].id) != 0) {
            fn_802519C4(vec2, vec2->begin);
        }
    }
}

extern "C" {

}
