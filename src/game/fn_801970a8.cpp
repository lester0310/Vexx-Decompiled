// MATCHING: 46/46 instructions (184 B). Two levers were needed:
// 1. The ladder ends with a shared `return 1` block. Writing the last
//    threshold test as a plain `return` made the compiler duplicate the
//    `li r3,1` and if-convert the final compare. Routing both the first test
//    and the final fallthrough to one `ret1` label keeps a single block at
//    the end, so the final test compiles to `fcmpu; ble ret1; li r3,36; b`.
// 2. The `== 2` gate must wrap the final test. When written as an early
//    `return 5`, the compiler inlines the return-5 block and inverts the
//    branch. Nesting the final test inside `if (state == 2)` leaves `return 5`
//    as a separate block, reproducing retail's `bne` to the return-5 block.
// -mps-float reserves the extra 8 bytes of retail stack frame (32 vs 24) for
// the paired-single half of the saved FPR.

#include "game/player.hpp"

int CPlayerObject::DetermineCurrentWalkMode() const {

    float value = CalculateDesiredHorizontalVelocityScale() * CurrentRateOfDeceleration();
    if (value < m_parameters.unknown656)
        goto ret1;
    if (value < m_parameters.fMaxHVelocitySneak)
        return 2;
    if (value < m_parameters.fMaxHVelocityWalk)
        return 3;
    if (value < m_parameters.fMaxHVelocityJog)
        return 4;
    if (m_powerup == 2) {
        if (value > m_parameters.fMaxHVelocityRun)
            return 36;
        goto ret1;
    }
    return 5;
ret1:
    return 1;
}
