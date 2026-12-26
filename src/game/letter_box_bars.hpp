#ifndef GAME_LETTER_BOX_BARS_HPP
#define GAME_LETTER_BOX_BARS_HPP

// CLetterBoxBars: the two dark bars of a film scene, above and below the picture. They slide in and out.
// Class and function names are from the PS2 build. Member names are descriptive.
#include "game/screen_sprite.hpp"
#pragma interface

class CLetterBoxBars : public CScreenSprite {
public:
    // INFERRED: the names of the values
    enum StateType { kSlidingIn, kSlidingOut, kShown, kHidden };

    CLetterBoxBars(const char* fileName);
    virtual ~CLetterBoxBars();
    virtual void Update(float time);
    virtual void Render();

    void Show();
    void Hide();
    void ChangeState(StateType state);

    StateType m_state;   // 80
    float m_time;        // 84: since the state began
    float m_slideTime;   // 88
    vector2 m_size;      // 92: of the picture; 0 without one
};

#endif
