// Vexx (GJXP51) - CCreatureAnimationOverlays: the animations that creatures play over the one of their mode
// Range: 0x801CFA48 - 0x801CFB68 (288 bytes, 3 functions). INFERRED: the file name, from the class.
// Built with -mps-float.
#include "game/creature_class.hpp"

struct COverlayInfo {
    int m_id;
    const char* m_fileName;
};
extern "C" {
extern const char FlymbeeApproachAnimation1__13ResourceNames[];
extern const char FlymbeeFlankAnimation1__13ResourceNames[];
extern const char FlymbeeFlankAnimation2__13ResourceNames[];
extern const char FlymbeeFlankAnimation3__13ResourceNames[];
extern const char PodlingEvadeAnimation1__13ResourceNames[];
extern const char PodlingEvadeAnimation2__13ResourceNames[];
extern const char PodlingEvadeAnimation3__13ResourceNames[];
extern const char EvadeAnimation1__13ResourceNames[];
extern const char EvadeAnimation2__13ResourceNames[];
extern const char FlankAnimation1__13ResourceNames[];
extern const char FlankAnimation2__13ResourceNames[];
extern const char FlankAnimation3__13ResourceNames[];
extern const char FlankAnimation4__13ResourceNames[];
extern const char FlankAnimation5__13ResourceNames[];
extern const char FlankAnimation6__13ResourceNames[];
extern const char SineWingAnimation__13ResourceNames[];
extern const char SineZeroStartAnimation__13ResourceNames[];
extern const char WideSineSwingAnimation__13ResourceNames[];
extern const char CirclingApproachAnimation__13ResourceNames[];

// The number and the file of each animation. The first one is empty.
COverlayInfo OverlayInfo[20] __attribute__((aligned(8))) = {
    {0, 0},
    {1, FlymbeeApproachAnimation1__13ResourceNames},
    {2, FlymbeeFlankAnimation1__13ResourceNames},
    {3, FlymbeeFlankAnimation2__13ResourceNames},
    {4, FlymbeeFlankAnimation3__13ResourceNames},
    {5, PodlingEvadeAnimation1__13ResourceNames},
    {6, PodlingEvadeAnimation2__13ResourceNames},
    {7, PodlingEvadeAnimation3__13ResourceNames},
    {14, EvadeAnimation1__13ResourceNames},
    {15, EvadeAnimation2__13ResourceNames},
    {8, FlankAnimation1__13ResourceNames},
    {9, FlankAnimation2__13ResourceNames},
    {10, FlankAnimation3__13ResourceNames},
    {11, FlankAnimation4__13ResourceNames},
    {12, FlankAnimation5__13ResourceNames},
    {13, FlankAnimation6__13ResourceNames},
    {16, SineWingAnimation__13ResourceNames},
    {17, SineZeroStartAnimation__13ResourceNames},
    {18, WideSineSwingAnimation__13ResourceNames},
    {19, CirclingApproachAnimation__13ResourceNames},
};
}

CCreatureAnimationOverlays::CCreatureAnimationOverlays() {}

CCreatureAnimationOverlays::~CCreatureAnimationOverlays() {}

// 0x801CFAA4
CSimpleAnimation* CCreatureAnimationOverlays::Start(CSimpleAnimation& animation, IdType overlay, float speed, Anim::ePlayMode playMode) {
    if (!m_animations.Get()) {
        m_animations.Set(new CSimpleAnimations);
        m_animations->Reserve(19);
        for (int i = 1; i <= 19; i++) m_animations->Add(OverlayInfo[i].m_id, OverlayInfo[i].m_fileName);
    }
    return m_animations->Start(overlay, animation, speed, playMode);
}
