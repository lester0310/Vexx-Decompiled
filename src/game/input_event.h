#ifndef GAME_INPUT_EVENT_H
#define GAME_INPUT_EVENT_H

struct input_event {
    short port;             // 0x00: controller 0-3
    short gadget;           // 0x02: button, stick or message (input_gadget in GC_Input.cpp)
    short state;            // 0x04: 1 for a pressed button
    signed char device;     // 0x06
    signed char type;       // 0x07: 0 message, 1 button, 2 one axis, 3 two axes
    float x;                // 0x08
    float y;                // 0x0C
    int sort_key;           // 0x10
};

#endif
