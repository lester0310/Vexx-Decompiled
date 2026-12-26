#ifndef GAME_WIDGET_SPRITE_HPP
#define GAME_WIDGET_SPRITE_HPP
// The functions of CWidget::CSpritePointer that need the whole class CScreenSprite. In a header of their own: the compiler would write separate
// copies of them if they stood in Widget.cpp.
#pragma interface
#include "game/screen_sprite.hpp"
#include "game/widget_class.hpp"

inline CWidget::CSpritePointer::~CSpritePointer() { delete m_object; }
inline void CWidget::CSpritePointer::Set(CScreenSprite* sprite) {
    delete m_object;
    m_object = sprite;
}

#endif
