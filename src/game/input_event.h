#ifndef GAME_INPUT_EVENT_H
#define GAME_INPUT_EVENT_H

// Original routines copy five 32-bit words. Semantic names for the first
// four are unknown; the final word is compared as a signed sorting key.
struct input_event {
    int words[4];
    int sort_key;
};

#endif
