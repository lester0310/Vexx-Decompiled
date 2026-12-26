#ifndef GAME_HUD_HPP
#define GAME_HUD_HPP

// CHUD: an actor that draws a list of pictures over the scene. The functions are in hud_ui_overlay_suite.cpp. Class and function names are from
// the PS2 build. Member names are descriptive.
#pragma interface

#include "game/actor.hpp"
#include "game/screen_sprite.hpp"

class CCamera;

// An x_std::list of pictures. The library has its functions.
class CSpriteList {
public:
    CScreenSprite*& front() __asm__("front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv");
    void pop_front() __asm__("pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv");
    int empty() const __asm__("empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator");

private:
    int m_words[5];
};

class CHUD : public CActor {
public:
    CHUD(const CCamera* camera);
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual ~CHUD();                  // 91

    void AddSprite(void* sprite);
    int RemoveSprite(const CScreenSprite* sprite);

    CSpriteList m_sprites;    // 616
    const CCamera* m_camera;  // 636: the only camera that shows it, or 0
};

#endif
