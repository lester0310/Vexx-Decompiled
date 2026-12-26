// INFERRED: the file name, from the class.
#include "INPUTQ.hpp"

input_event s_Queue[256];
int _s_Head;
int _s_Tail;
int _s_Count;
// The binary reserves eight bytes but accesses the first word as an integer.
int _s_Initialized[2] = {0, 0};

void INPUTQ_EnQueue(input_event &event)
{
    if (_s_Count < 256) {
        int position = _s_Head;
        int previous = position - 1;
        if (previous < 0) previous = 255;
        while (position != _s_Tail && event.sort_key < s_Queue[previous].sort_key) {
            s_Queue[position] = s_Queue[previous];
            position = previous;
            previous = position - 1;
            if (previous < 0) previous = 255;
        }
        s_Queue[position] = event;
        _s_Head++;
        if (_s_Head == 256) _s_Head = 0;
        _s_Count++;
    }
}

void INPUTQ_InitModule()
{
    _s_Initialized[0] = 1;
    _s_Head = 0;
    _s_Tail = 0;
    _s_Count = 0;
}

void INPUTQ_KillModule()
{
    _s_Initialized[0] = 0;
}

int INPUTQ_DeQueue(input_event &event)
{
    int result = 0;
    if (_s_Count != 0) {
        event = s_Queue[_s_Tail];
        _s_Tail++;
        if (_s_Tail > 255) _s_Tail -= 256;
        _s_Count--;
        result = 1;
    }
    return result;
}

int INPUTQ_GetNEvents()
{
    return _s_Count;
}
