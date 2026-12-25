
struct Vec3
{
  float x;
  float y;
  float z;
};
extern "C" {
extern float lbl_8027A304;
extern const float lbl_8027A308;
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void *self);
void BuildAngles__15CSchizoRotationFRC10quaternion(struct Vec3 *out, const void *quat);
float x_ModAngle2__Ff(float rad);
void SetRotations__6CActorFRC7radian3(void *self, const struct Vec3 *rot);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void *self);
void AddPhysics__6CActorFv(void *self);
void WorldDirection__6CActorCFRC7vector3(struct Vec3 *out, const void *self, const struct Vec3 *in);
inline static void ApplyPendingTurn(char *self, float maxTurn)
{
  if ((*((float *) (self + 0x59C))) == lbl_8027A304)
    return;
  struct Vec3 rot;
  if ((*((int *) (self + 0xF4))) != 0)
  {
    BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
  }
  else
  {
    rot = *((const struct Vec3 *) (self + 0x108));
  }
  float y = rot.y;
  float delta = x_ModAngle2__Ff(*((float *) (self + 0x59C)));
  *((float *) (self + 0x59C)) = delta;
  float zero = lbl_8027A304;
  if (maxTurn != zero)
  {
    float absDelta = (delta < zero) ? (-delta) : (delta);
    if (absDelta > maxTurn)
    {
      if (delta < zero)
        maxTurn = -maxTurn;
      absDelta = delta - maxTurn;
      *((float *) (self + 0x59C)) = absDelta;
      y += maxTurn;
    }
    else
    {
      y += delta;
      *((float *) (self + 0x59C)) = zero;
    }
  }
  else
  {
    y += delta;
  }
  rot.y = y;
  SetRotations__6CActorFRC7radian3(self, &rot);
}

void PoleSitLeapSetup__13CPlayerObjectFR6CActor(char *self)
{
  struct Vec3 dir;
  char *new_var;
  CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
  ApplyPendingTurn(self, lbl_8027A304);
  dir.z = -(*((float *) (self + 0x410)));
  dir.x = lbl_8027A304;
  dir.y = *((float *) (self + 0x40C));
  dir.z *= CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
  if ((*((void **) (self + 0x114))) == 0)
  {
    AddPhysics__6CActorFv(self);
  }
  struct Vec3 tmp;
  char *phys = *((char **) (self + 0x114));
  new_var = phys + 0x1C;
  WorldDirection__6CActorCFRC7vector3(&tmp, self, &dir);
  *((struct Vec3 *) new_var) = tmp;
  *((int *) (self + 0xA6C)) = 15;
  *((float *) (self + 0xA94)) = lbl_8027A308;
}

}
