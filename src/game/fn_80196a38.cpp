// Vexx (GJXP51)

#include "game/player.hpp"

void CPlayerObject::BattleCamOff() {
    m_battleCamIsOn = 0;
    CJinxedCamera* obj = GetJinxedCamera();
    obj->RemoveAllActorsToKeepInView();
}
