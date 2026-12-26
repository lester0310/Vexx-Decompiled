#ifndef GAME_ANIM_TIMER_HPP
#define GAME_ANIM_TIMER_HPP
// CAnimTimer: the time of an animation, as a part from 0 to 1. Class and function names are from the PS2 build. Member names are descriptive.
// AnimTimer.cpp writes the method table.
#pragma interface
#include "game/anim_link.hpp"

#pragma interface "anim_timer_without_table"
class CGameClassAllocator {
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* object);
};
#pragma interface

class CAnimTimer : public CAnimLinkToken, public CGameClassAllocator {
public:
    enum Flag {                // INFERRED: the names
        kBackward = 1,
        kRepeats = 2,
        kBackAndForth = 4,     // with kRepeats
        kRandomFrame = 8,
        kSquare = 16,          // the last three only with kIsShaped
        kSquareRoot = 32,
        kSine = 64,
        kIsShaped = 256
    };

    CAnimTimer();
    CAnimTimer(const CAnimTimer& other);
    float GetFrame(float time) const;
    float GetPrevFrame(float time) const;
    void Clear();
    void LoopAtFrame(int frame);
    void UpdateDuration();

    int m_flags;               // 12: Flag; the base CGameClassAllocator takes the word before it
    float m_rate;              // 16: frames in a second
    float m_length;            // 20: the time after which the next animation follows; below 0 for none
    int m_frameCount;          // 24
    float m_frameTime;         // 28
    float m_duration;          // 32
    int m_isLooping;           // 36: set by LoopAtFrame
    int m_loopFrame;           // 40
    int m_loopFlags;           // 44: Flag, in place of m_flags
    int m_isHeld;              // 48
    float m_heldFrame;         // 52
    float unknown56;
    float m_start;             // 60
    // 4: the virtual functions, in the order of the method table (0x802AF390)

    virtual ~CAnimTimer();                       // 1
    virtual void Init();                         // 2
    virtual void AddLink(CAnimLinkToken* next);  // 3

private:
    // INFERRED: the default constructor again, for AddLink. Retail has the constructor as a function of its own and also expanded there.
    enum EInPlace { kInPlace };
    CAnimTimer(EInPlace);
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "anim_timer_inlines"
inline CAnimTimer::CAnimTimer(EInPlace)
    : m_flags(0), m_rate(24.0f), m_length(-1.0f), m_frameCount(0), m_frameTime(0.0f), m_duration(0.0f), m_isLooping(0), m_loopFrame(0),
      m_loopFlags(0), m_isHeld(0), m_heldFrame(0.0f), unknown56(0.0f), m_start(0.0f) {}
#pragma interface

#endif
