#ifndef GAME_SCREEN_FLASH_HPP
#define GAME_SCREEN_FLASH_HPP
// CScreenFlash: fills the screen with a color for a short time. Class and function names are from the PS2 build. Member names are
// descriptive. ScreenFlash.cpp writes the method table.
#pragma interface
#include "game/actor.hpp"

class CCamera;

class CScreenFlash : public CActor {
public:
    enum Phase { kDone, kFadesIn, kHolds, kFadesOut };  // INFERRED: the names

    CScreenFlash(float red, float green, float blue, float strength, float holdTime, float inTime, float outTime, float radius, const CCamera* camera);
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual ~CScreenFlash();          // 91
    void Initialize(float red, float green, float blue, float strength, float holdTime, float inTime, float outTime, float radius);

    int m_phase;                   // 616: Phase
    float m_totalTime;             // 620
    float m_outStart;              // 624: when it starts to fade out
    float m_inTime;                // 628
    float m_holdTime;              // 632
    float m_outTime;               // 636
    float m_red, m_green, m_blue;  // 640
    float m_strength;              // 652
    float m_intensity;             // 656: the strength now. INFERRED: the name
    float m_elapsedTime;           // 660
    float m_distance;               // 664: farther from the actor it is not seen; 0 for everywhere
    const CCamera* m_camera;       // 668: the only camera that shows it, or 0
};

#endif
