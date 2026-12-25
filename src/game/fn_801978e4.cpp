// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CED8;
struct Param { int id; float val; };
void push_back__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FRCQ213CPlayerObject18PendingButtonPress(void*, Param*);

}

void CPlayerObject::AddPendingButtonPress(CPlayerObject::ePlayerAction id) {
    Param p;
    p.id = id;
    p.val = lbl_8027CED8;
    push_back__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FRCQ213CPlayerObject18PendingButtonPress(m_pendingButtonPresses, &p);
}
