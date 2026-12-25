// Vexx (GJXP51) - Span Area 1: fn_8018f564
// Address: 0x8018F564 - 0x8018F658 (size 0xF4)
// Symbol: HandlePlayedSound__13CPlayerObjectFRC10CSoundInfoiii
// MATCHING: 61/61 instructions (0xF4 bytes)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C4E4;
extern const float lbl_8027C4E8;
extern const float lbl_8027C4EC;

int safe_list_empty(const void* list);
void ChangePitch__7CSoundsFifif(void*, int, float, float, int);

}

void CPlayerObject::HandlePlayedSound(const CSoundInfo& unused, int mode, int, int) {
    if (safe_list_empty(m_inhibitors) == 1)
        return;

    switch (mode)
    {
    case 1:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 1, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    case 2:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 2, lbl_8027C4EC, lbl_8027C4E8, 1);
        break;
    case 3:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 3, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    case 4:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 4, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    case 5:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 5, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    }
}
