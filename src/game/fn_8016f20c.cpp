

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A1F0;
extern const float lbl_8027A1F4;
extern const float lbl_8027A1F8;

void SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(void*, float);
int fn_801782D8(CPlayerObject*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);

static inline radian3 GetAngles(const CSchizoRotation* part) {
    if (part->m_isQuaternion != 0)
        return CSchizoRotation::BuildAngles(part->m_quaternion);
    return part->m_angles;
}

static inline int GetPrevMode(const CPlayerObject* player) {
    return player->m_mode.Get() != 0 ? player->m_mode->m_previous : 0;
}

}

void CPlayerObject::WaterSurfaceIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    self->m_physics->m_velocity.y = lbl_8027A1F0;

    radian3 angles = GetAngles(&self->m_rotation);
    angles.z = lbl_8027A1F0;
    angles.x = lbl_8027A1F0;
    self->SetRotations(angles);

    CJinxedCamera* obj = self->GetJinxedCamera();
    obj->SetFollowVerticalDifferenceRange(lbl_8027A1F4, lbl_8027A1F8);

    SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(self->GetJinxedCamera(), lbl_8027A1F0);
    if (GetPrevMode(self) != 0x40) {
        self->m_swimBobAngle = lbl_8027A1F0;
        self->EnsureMinimumDistanceBelowWaterSurface();
    }

    if (fn_801782D8(self) != 0) {
        CJinxedCamera* camera = self->GetJinxedCamera();
        if (camera != 0) {
            UseUnderwaterSwimCam__13CJinxedCameraFi(camera, 0);
        }
    }
}

extern "C" {
}
