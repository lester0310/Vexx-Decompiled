#include "game/player.hpp"

namespace x_std {
    template<typename T>
    const T& max(const T& a, const T& b);
}

int CPlayerObject::InFallingMode() const {
    const int* mode = *reinterpret_cast<const int* const*>(&m_mode);
    int value = 0;
    if (mode != 0) {
        value = *mode;
    }
    if (value == 0x1E || value == 0x0B || value == 0x21 ||
        value == 0x22 || value == 0x23 || value == 0x54)
    {
        return 1;
    }
    return 0;
}

void CPlayerObject::HandleEndOfAnimation() {
    unknown2612 = 1;
}

float CPlayerObject::Noise() const {
    return unknown2216;
}

void CPlayerObject::SetNoise(float noise) {
    unknown2216 = noise;
}

extern "C" {

void addnoise_safe(CPlayerObject* player, float noise) {
    player->unknown2216 =
        x_std::max(noise, player->unknown2216);
}
}
