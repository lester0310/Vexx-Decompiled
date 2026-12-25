
struct vector3
{
  int x;
  int y;
  int z;
};
extern "C" {
extern const float lbl_8027CF60;
extern const float lbl_8027CF64;
int ApproximateNearbyWaterSurface__13CPlayerObjectCFRfRCf(void *, float *, float *);
void SetPosition__6CActorFRC7vector3(void *, const struct vector3 *);
void EnsureMinimumDistanceBelowWaterSurface__13CPlayerObjectFv(char *self)
{
  float *posF = (float *) (self + 0x48);
  const float *new_var;
  float f18 = posF[1];
  if ((*((int *) (self + 0x9a4))) == 0)
  {
    float f1c = lbl_8027CF64;
    new_var = &lbl_8027CF60;
    if (ApproximateNearbyWaterSurface__13CPlayerObjectCFRfRCf(self, &f18, &f1c))
    {
      struct vector3 newPos;
      struct vector3 *pos = (struct vector3 *) (self + 0x48);
      newPos = *pos;
      *((float *) (&newPos.y)) = f18 - (*new_var);
      SetPosition__6CActorFRC7vector3(self, &newPos);
    }
  }
}

}
