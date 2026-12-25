
struct Vec3
{
  float x;
  float y;
  float z;
};
extern "C" {
extern const float lbl_802810A8;
extern const float lbl_802810AC;
int safe_list_size(const void *list);
char *Camera__15CCameraBehaviorCFv(char *self);
void AABBAroundActorsToKeepInView__23CMiniGameCameraBehaviorFR7vector3R7vector3(char *self, struct Vec3 *a, struct Vec3 *b);
struct Vec3 LinearVector3Blend__FRC7vector3RC7vector3fi(char *current, const struct Vec3 *target, int mode, float rate);
inline struct Vec3 inline_fn(char *arg0)
{
  return *((struct Vec3 *) (arg0 + 0x54C));
}

void CalculateActorsToKeepInViewAvePosition__23CMiniGameCameraBehaviorFv(char *self)
{
  if (safe_list_size(self + 0x2F8) == 0)
  {
    char *p = Camera__15CCameraBehaviorCFv(self);
    struct Vec3 tmp = inline_fn(p);
    *((struct Vec3 *) (self + 0x30C)) = tmp;
  }
  else
  {
    struct Vec3 a;
    struct Vec3 b;
    struct Vec3 c;
    AABBAroundActorsToKeepInView__23CMiniGameCameraBehaviorFR7vector3R7vector3(self, &a, &b);
    c = a;
    c.x = (c.x + b.x) * lbl_802810A8;
    c.y = (c.y + b.y) * lbl_802810A8;
    c.z = (c.z + b.z) * lbl_802810A8;
    struct Vec3 r = LinearVector3Blend__FRC7vector3RC7vector3fi(self + 0x30C, &c, 1, lbl_802810AC);
    *((struct Vec3 *) (self + 0x30C)) = r;
  }
}

}
