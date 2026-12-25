// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CE78;

void fn_80178398(CPlayerObject*, const void*, float);

}

void CPlayerObject::UpdateSwimStrokes(float strength) {
    float pad[4];
    float sum = lbl_8027CE78;
    float* value = (float*)(reinterpret_cast<char*>(this) + 0xC58);
    char* current = reinterpret_cast<char*>(this) + 0xC4C;
    for (int i = 5; i != 0; i--) {
        fn_80178398(this, current, strength);
        sum += *value;
        value += 4;
        current += 0x10;
    }
    m_swimForce = sum;
}
