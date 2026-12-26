#ifndef GAME_COUNTDOWN_PARTS_HPP
#define GAME_COUNTDOWN_PARTS_HPP

// The parts of CCountdownDisplay with inline functions. In a header of their own, because GCC would write out the inline functions of countdown.hpp.
#include "game/screen_sprite.hpp"
#pragma interface

struct CCountdownFormat {
    CCountdownFormat() {
        m_digits = 1;
        m_decimals = 0;
        m_hasMinutes = 0;
        m_hasZeros = 0;
    }

    int m_digits;      // 0
    int m_decimals;    // 4
    int m_hasMinutes;  // 8
    int m_hasZeros;    // 12
};

// Moves into the screen, stays, and moves out
class CSlideInParts {
public:
    enum StateType { kHidden, kSlidingIn, kShown, kSlidingOut };  // INFERRED: the names

    CSlideInParts() {
        m_hiddenPlace.Set(1.5f, 0.5f);
        m_shownPlace.SetBoth(0.5f);
        m_slideOutTime = m_slideInTime = 0.9f;
        m_showTime = 1e30f;
        m_stateTime = 0.0f;
        m_state = kHidden;
        m_slide = 0.0f;
    }
    void Show() {
        switch (m_state) {
        case kHidden:
            m_state = kSlidingIn;
            m_slide = 0.0f;
            m_stateTime = 0.0f;
            break;
        case kSlidingIn:
        case kShown:
            break;
        case kSlidingOut:
            m_state = kSlidingIn;
            m_stateTime = m_slide * m_slideInTime;
            break;
        }
    }
    void Hide() {
        switch (m_state) {
        case kHidden:
            break;
        case kSlidingIn:
            m_state = kSlidingOut;
            m_stateTime = m_slide * m_slideOutTime;
            break;
        case kShown:
            m_state = kSlidingOut;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
            break;
        case kSlidingOut:
            break;
        }
    }

    vector2 m_hiddenPlace;  // 0
    vector2 m_shownPlace;   // 8
    float m_slideInTime;    // 16
    float m_slideOutTime;   // 20
    float m_showTime;       // 24
    float m_stateTime;      // 28
    int m_state;            // 32: StateType
    float m_slide;          // 36: 0 hidden to 1 shown
};

#endif
