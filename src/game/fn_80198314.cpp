// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
int Flags__6CLevelCFv(void*);

}

CActor* CPlayerObject::GetMiniGameAI() const {
    if (Flags__6CLevelCFv(m_level) & 0x10) {
        return static_cast<CActor*>(m_miniGameAI);
    }
    return 0;
}
