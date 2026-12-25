// Vexx (GJXP51) - Attachment; respawner: brings an actor back out of sight of the camera
// Range: 0x801E4174 - 0x801E4414 (672 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x8028690C-0x80286910, so the constants must stay literals.
#include "game/creature_respawner.hpp"

extern "C" {
extern const void* const lbl_802CE2F0[];  // the method table of CAttachment
void fn_801E3794(int initialize, unsigned short priority);
void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor* self, const char* name, const char* className, const char* geometryFileName);
void GetHotPoint__6CActorCFiR7matrix4(CActor*, int, matrix4&);
void SetObjectToWorld__6CActorFRC7matrix4(CActor*, const matrix4&);

// 0x801E4174 (44 bytes)
void fn_801E4174() {
    fn_801E3794(1, 0xFFFF);
}
}

// 0x801E41A0 (128 bytes)
void CAttachment::Render() {
    matrix4 place;
    CActor* owner = DrivingMachinePart();
    if (owner) {
        CPlacedConnection* connection = static_cast<CPlacedConnection*>(owner->FindMachineConnection(this));
        if (connection && connection->m_bone >= 0 && connection->m_hotPoint >= 0) {
            GetHotPoint__6CActorCFiR7matrix4(owner, connection->m_hotPoint, place);
            SetObjectToWorld__6CActorFRC7matrix4(this, place);
        }
    }
    CActor::Render();
}

// 0x801E4220 (92 bytes): Make
extern "C" CAttachment* fn_801E4220(const char* name, const char* className, const char* geometryFileName) {
    CAttachment* attachment = static_cast<CAttachment*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(attachment, name, className, geometryFileName);
    SetMethodTable(attachment, lbl_802CE2F0);
    return attachment;
}

// 0x801E427C (408 bytes)
void CCreatureRespawner::fn_801E427C(float time) {
    CActor::Update(time);
    CViewingActor* camera = static_cast<CViewingActor*>(Camera__6CLevelCFi(m_level, 0));
    if (!m_subject) {
        End();
    } else if (camera) {
        SetPosition(PositionOf(m_subject));
        CameraView& view = camera->View();
        if (unknown464 >= m_delay && !SphereInView__4viewFQ24view6systemRC7vector3f(view, 0, PositionOf(this), m_subject->m_radius * 2.0f)
            && FlatDistanceSquared(camera, this) >= Square(30.0f)) {
            float normalDistance = m_subject->m_normalDrawDistance;
            float maximumDistance = m_subject->m_maximumDrawDistance;
            SpawnActor__6CLevelFP6CActorP6CActor(m_level, m_subject, 0);
            m_subject->fn_800D6C58(normalDistance);
            fn_800D6D0C(m_subject, maximumDistance);
            m_subject = 0;
            End();
        }
    }
}
