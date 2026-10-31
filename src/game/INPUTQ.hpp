#ifndef GAME_INPUTQ_HPP
#define GAME_INPUTQ_HPP
#include "input_event.h"

void INPUTQ_EnQueue(input_event &event);
void INPUTQ_InitModule();
void INPUTQ_KillModule();
int INPUTQ_DeQueue(input_event &event);
int INPUTQ_GetNEvents();

#endif
