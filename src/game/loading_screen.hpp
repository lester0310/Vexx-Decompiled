#ifndef GAME_LOADING_SCREEN_HPP
#define GAME_LOADING_SCREEN_HPP
// CLoadingScreen: the picture, the eight turning dots and the text while a level loads. Class and function names are from the PS2 build. Member
// names are descriptive. LoadingScreen.cpp writes the method table.
#pragma interface
#include "game/hud.hpp"
#include "game/camera_class.hpp"

class CLoadingScreen : public CHUD {
public:
    CLoadingScreen();
    virtual void Render();      // 5
    virtual ~CLoadingScreen();  // 91
    void DefaultMemberData();

    CScreenSprite* m_logo;     // 640
    CScreenSprite* m_dots[8];  // 644
    int m_frame;               // 676
    CCameraView m_view;        // 680
};

#endif
