

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF60;
extern const float lbl_8027CF64;
}

void CPlayerObject::EnsureMinimumDistanceBelowWaterSurface() {
  float *posF = &m_position.x;
  const float *new_var;
  float f18 = posF[1];
  if ((*(&unknown2468)) == 0)
  {
    float f1c = lbl_8027CF64;
    new_var = &lbl_8027CF60;
    if (ApproximateNearbyWaterSurface(f18, f1c))
    {
      vector3 newPos;
      vector3 *pos = (vector3 *) (&m_position);
      newPos = *pos;
      *((float *) (&newPos.y)) = f18 - (*new_var);
      SetPosition(newPos);
    }
  }
}
