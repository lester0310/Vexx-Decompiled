#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD3C;
extern const float lbl_8027CD38;
extern const float lbl_8027CD40;

void SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(void*, float);

}

void CPlayerObject::WaterSurfaceSwimSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->GetJinxedCamera()->SetFollowVerticalDifferenceRange(lbl_8027CD38, lbl_8027CD3C);
    SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(self->GetJinxedCamera(), lbl_8027CD40);
}
