
struct Vec3
{
  float x;
  float y;
  float z;
};
extern "C" {
extern const float lbl_8027A04C;
extern const float lbl_8027A050;
extern const float lbl_8027A054;
extern const float lbl_8027A058;
float x_sqrt__Ff(float);
inline static int HasTarget(const void *p)
{
  return p != 0;
}

float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(const char *self)
{
  const char *target = *((const char * const *) (self + 0x288));
  const float *new_var;
  if (HasTarget(target))
  {
    return *((const float *) (target + 0x2A0));
  }
  struct Vec3 v;
  struct Vec3 *pv = &v;
  float zero = lbl_8027A04C;
  v.x = *((const float *) (self + 1444));
  v.y = *((const float *) (self + 1448));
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
}
