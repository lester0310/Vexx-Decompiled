#ifndef GAME_CREATURE_RESPAWNER_HPP
#define GAME_CREATURE_RESPAWNER_HPP

// The actors around the creatures: the one that brings a creature back, and an actor that hangs on another one.
// Class names: the symbols of the PS2 build. Fields: the functions of the classes.
#include "game/creature_species.hpp"

// Brings a creature back when the camera does not see its place any more.
class CCreatureRespawner : public CActor {
public:
    CCreatureRespawner(CActor* subject, float delay);
    virtual ~CCreatureRespawner();

    void fn_801E427C(float time);  // slot 2, PS2: Update

    CActor* m_subject;  // 616
    float m_delay;      // 620
};

class CAttachment : public CActor {
public:
    virtual ~CAttachment();
    virtual void Render();
};

// The place of one actor on another. INFERRED: the name.
class CPlacedConnection : public CMachineConnection {
public:
    char unknown220[12];
    int m_hotPoint;  // 232
    int m_bone;      // 236
};

// The part of a camera that knows what it sees. INFERRED: the names.
struct CameraView { int unknown0[60]; };
class CViewingActor : public CActor {
public:
    CameraView& View() {
        if (m_oldParts) {
            RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
            m_oldParts = 0;
        }
        return m_view;
    }

    CameraView m_view;  // 616
};

extern "C" {
int SphereInView__4viewFQ24view6systemRC7vector3f(CameraView&, int system, const vector3& center, float radius);
int BBoxInView__4viewFRC7vector3RC7vector3(CameraView&, const vector3& low, const vector3& high);
}

#endif
