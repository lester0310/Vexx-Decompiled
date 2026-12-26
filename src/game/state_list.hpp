#ifndef GAME_STATE_LIST_HPP
#define GAME_STATE_LIST_HPP

// The states that a state machine owns: an x_std::vector of pointers. The functions are in VexxAI.cpp. This is not in state_machine.hpp,
// because the pragma there would make GCC emit them, and the retail game has them only inside other functions.
#include "game/actor.hpp"

class CState;

struct CStateList : public VectorOf<CState*> {
    CStateList(unsigned int count);
    ~CStateList();
};

#endif
