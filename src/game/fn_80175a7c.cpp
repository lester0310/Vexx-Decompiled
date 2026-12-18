
struct Vec3
{
  float x;
  float y;
  float z;
};
extern "C" {
extern const float lbl_8027A4BC;
extern const struct Vec3 m_ZeroVector__6CActor;
void fn_800C2B9C(void *self, void *a1, void *a2, float f);
void AddPhysics__6CActorFv(void *self);
inline static int ReadMode(const int *m, int isNull)
{
  int v = 0;
  if (!isNull)
    v = *m;
  return v;
}

void fn_80175A7C(char *self, void *a1, char *a2)
{
  struct Vec3 *new_var;
  if ((*((int *) (self + 0x850))) == 0)
  {
    fn_800C2B9C(self, a1, a2, lbl_8027A4BC);
    return;
  }
  int *m = *((int **) (self + 0x144));
  int isNull = m == 0;
  if ((ReadMode(m, isNull) == 86) || (ReadMode(m, isNull) == 87))
  {
    struct Vec3 normal = *((const struct Vec3 *) (a2 + 0x24));
    const char *phys = *((const char * const *) (self + 0x114));
    const struct Vec3 *vel = (phys != 0) ? ((const struct Vec3 *) (phys + 0x1C)) : (&m_ZeroVector__6CActor);
    float dot = ((vel->y * normal.y) + (vel->x * normal.x)) + (vel->z * normal.z);
    if (dot < lbl_8027A4BC)
    {
      if ((*((void **) (self + 0x114))) == 0)
      {
        AddPhysics__6CActorFv(self);
      }
      struct Vec3 proj;
      new_var = &normal;
      proj.z = (*new_var).z * dot;
      proj.y = normal.y * dot;
      proj.x = (*new_var).x * dot;
      struct Vec3 *pVel = (struct Vec3 *) ((*((char **) (self + 0x114))) + 0x1C);
      pVel->x -= proj.x;
      pVel->y -= proj.y;
      pVel->z -= proj.z;
    }
    fn_800C2B9C(self, a1, a2, dot);
  }
}

}
