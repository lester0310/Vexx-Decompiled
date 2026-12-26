#ifndef GAME_INPUT_EVENT_H
#define GAME_INPUT_EVENT_H

enum input_gadget {
    INPUT_MSG_DISCONNECT = 0x17F,
    INPUT_MSG_CONNECT = 0x180,
    INPUT_GCN_BTN_BEGIN = 0x185,
    INPUT_GCN_BUTTONS = 0x186,          // the 14 button gadgets follow in the order of PADStatus::button
    INPUT_GCN_BTN_LAST = 0x193,
    INPUT_GCN_LEFT = 0x186,
    INPUT_GCN_RIGHT = 0x187,
    INPUT_GCN_DOWN = 0x188,
    INPUT_GCN_UP = 0x189,
    INPUT_GCN_Z = 0x18A,
    INPUT_GCN_R = 0x18B,
    INPUT_GCN_L = 0x18C,
    INPUT_GCN_A = 0x18E,
    INPUT_GCN_B = 0x18F,
    INPUT_GCN_X = 0x190,
    INPUT_GCN_Y = 0x191,
    INPUT_GCN_START = 0x192,
    INPUT_GCN_STICK = 0x196,
    INPUT_GCN_CSTICK = 0x197,
    INPUT_GCN_ANALOG_Z = 0x198,         // button state as an analog value
    INPUT_GCN_ANALOG_R = 0x199,
    INPUT_GCN_ANALOG_L = 0x19A,
    INPUT_GCN_ANALOG_A = 0x19B,
    INPUT_GCN_ANALOG_B = 0x19C,
    INPUT_GCN_ANALOG_X = 0x19D,
    INPUT_GCN_ANALOG_Y = 0x19E
};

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
