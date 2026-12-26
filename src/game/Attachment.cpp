// Vexx (GJXP51) - Attachment; respawner: brings an actor back out of sight of the camera
// INFERRED: the file name, from the class.
// Range: 0x801E41A0 - 0x801E4518. Built with -mps-float.
#include "game/creature_helper_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build. The first four come from another source file, which has no code.
extern "C" {
extern const char lbl_80286804[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286830[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028684C[] = "Filename not saved in release builds.";
extern const char lbl_80286874[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8028689C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802868C8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802868E4[] = "Filename not saved in release builds.";
}

extern "C" {
// The method table that the compiler makes in this file. The maker has the constructor written out: a constructor in the class leaves a copy of
// itself here, which the original linker removed.
extern const void* const kTable[] __asm__("_vt.11CAttachment");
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

// Port: use `return new CAttachment(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) {}
CActor* CAttachment::Make(const char* name, const char* className, const char* geometryFileName) {
    CAttachment* self = static_cast<CAttachment*>(operator new(sizeof(CAttachment)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kTable);
    return self;
}

// 0x801E427C (408 bytes)
void CCreatureRespawner::Update(float time) {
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

extern "C" {
extern const char lbl_80286910[] = "Blocking on an async load for CRC=%x.\n";
}

CCreatureRespawner::CCreatureRespawner(CActor* subject, float delay) : m_subject(subject) {
    if (delay <= 0.0f) {
        m_delay = 40.0f;
    } else {
        m_delay = delay;
    }
    AddPublicSetting(kAlwaysUpdates);
    SetPosition(PositionOf(subject));
}

CCreatureRespawner::~CCreatureRespawner() {
    delete m_subject;
    m_subject = 0;
}
