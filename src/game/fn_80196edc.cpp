// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {

extern PlayerModeDataStruct lbl_8031D470[194];

}

const PlayerModeDataStruct* CPlayerObject::GetModeData(eMascotAIMode id) const {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].m_mode == id) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}
