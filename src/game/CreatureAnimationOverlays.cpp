// Vexx (GJXP51) - CCreatureAnimationOverlays: the animations that creatures play over the one of their mode
// Range: 0x801CFA48 - 0x801CFB68 (288 bytes, 3 functions). INFERRED: the file name, from the class.
// Built with -mps-float.
#include "game/creature_class.hpp"

struct COverlayInfo {
    int m_id;
    const char* m_fileName;
};
extern "C" const COverlayInfo OverlayInfo[20];  // the first one is empty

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
