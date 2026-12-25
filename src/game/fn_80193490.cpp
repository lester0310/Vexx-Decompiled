// Vexx (GJXP51) - Span Area 1: HandleEntryIntoRegion__13CPlayerObjectFR7CRegion
// Address: 0x80193490 - 0x801934FC (size 0x6C)
// Symbol: HandleEntryIntoRegion__13CPlayerObjectFR7CRegion (HandleEntryIntoRegion__13CPlayerObjectFR7CRegion)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CC74;

}

void CPlayerObject::HandleEntryIntoRegion(CRegion& source) {
    void *physics = *(void **)((char *)&source + 0x118);
    float value = physics != 0
        ? *(float *)((char *)physics + 0x18)
        : lbl_8027CC74;

    if (value > lbl_8027CC74 && IsOnWaterSurface() == 0)
        EnterWater();
}
