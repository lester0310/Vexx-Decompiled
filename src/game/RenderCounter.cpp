// Vexx (GJXP51) - CRenderCounter: counts what is drawn in a frame
// INFERRED: the file name, from the class.
// Range: 0x8012ECAC - 0x8012ECDC (48 bytes, 2 functions).
#include "game/render_counter.hpp"

// 0x8012ECAC (32 bytes)
CRenderCounter::CRenderCounter() {
    unknown0[0] = 0;
    unknown0[1] = 0;
    m_count = 0;
    unknown12[0] = 0;
    unknown12[1] = 0;
}

// 0x8012ECCC (16 bytes)
void CRenderCounter::operator+=(int count) { m_count += count; }
