

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A04C;
extern const float lbl_8027A050;
extern const float lbl_8027A054;
extern const float lbl_8027A058;
float x_sqrt__Ff(float);
inline static int HasTarget(const void* p) {
  return p != 0;
}

}

float CPlayerObject::CalculateDesiredHorizontalVelocityScale() const {
  const char *target = (const char*)m_miniGameAI;
  const float *new_var;
  if (HasTarget(target))
  {
    return *((const float *) (target + 0x2A0));
  }
  vector3 v;
  vector3 *pv = &v;
  float zero = lbl_8027A04C;
  v.x = m_stickX;
  v.y = m_stickY;
  v.z = zero;
  float len = x_sqrt__Ff(((v.x * v.x) + (pv->y * pv->y)) + (pv->z * pv->z));
  float min_val = lbl_8027A050;
  float result;
  if (len < min_val) { result = zero; } else {
    if (len > lbl_8027A054) len = lbl_8027A054;
    result = (len - min_val) * lbl_8027A058;
  }
  return result;
}
