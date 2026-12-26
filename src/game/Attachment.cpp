// Vexx (GJXP51) - Attachment; respawner: brings an actor back out of sight of the camera
// INFERRED: the file name, from the class.
// Range: 0x801E41A0 - 0x801E4414 (628 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x8028690C-0x80286910, so the constants must stay literals.
#include "game/creature_respawner.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8028689C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802868C8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802868E4[] = "Filename not saved in release builds.";
}

extern "C" {
extern const void* const __vt__11CAttachment[];  // the method table of CAttachment
void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor* self, const char* name, const char* className, const char* geometryFileName);
void GetHotPoint__6CActorCFiR7matrix4(CActor*, int, matrix4&);
void SetObjectToWorld__6CActorFRC7matrix4(CActor*, const matrix4&);
}

// 0x801E41A0 (128 bytes)
void CAttachment::Render() {
    matrix4 place;
    CActor* owner = DrivingMachinePart();
    if (owner) {
        CMachineConnection* connection = owner->FindMachineConnection(this);
        if (connection && connection->m_bone >= 0 && connection->m_hotPoint >= 0) {
            GetHotPoint__6CActorCFiR7matrix4(owner, connection->m_hotPoint, place);
            SetObjectToWorld__6CActorFRC7matrix4(this, place);
        }
    }
    CActor::Render();
}

// 0x801E4220 (92 bytes): Make
extern "C" CAttachment* Make__11CAttachmentFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CAttachment* attachment = static_cast<CAttachment*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(attachment, name, className, geometryFileName);
    SetMethodTable(attachment, __vt__11CAttachment);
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
            m_subject->SetNormalDrawDistance(normalDistance);
            SetMaxDrawDistance__6CActorFf(m_subject, maximumDistance);
            m_subject = 0;
            End();
        }
    }
}
