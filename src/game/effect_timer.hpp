#ifndef GAME_EFFECT_TIMER_HPP
#define GAME_EFFECT_TIMER_HPP

// The virtual tables are linked from the retail data section, not emitted by the units.
#pragma interface

// A value that runs with time; the collision test below is one.
struct Timer {
    int owner;                      // 0
    float value;                    // 4
    float rate;                     // 8
    int stopped;                    // 12
    Timer(int owner_ = 0);
    virtual ~Timer();               // table at 16
    virtual void Unknown2();
    virtual void Reset();
    virtual void Stop();
    virtual void Advance(float elapsed);
};

#endif
