#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF3C;

}

void CPlayerObject::HandleRootTranslate(const vector3& in_vec) {
    vector3 vec = in_vec;
    if (unknown3360 != 0 || unknown2380 != 0) {
        vec.x = lbl_8027CF3C;
        vec.z = lbl_8027CF3C;
    }
    CActor::HandleRootTranslate(vec);
}
