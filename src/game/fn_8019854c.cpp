

#include "game/player.hpp"

void CPlayerObject::UpdateDuringPerformance(float dt) {
    ManageCamera(dt);
    CActor::UpdateDuringPerformance(dt);
}
