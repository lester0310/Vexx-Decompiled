
struct vector3
{
  float x;
  float y;
  float z;
};
struct radian3
{
  float x;
  float y;
  float z;
};
extern const struct vector3 m_ZeroVector__6CActor;
extern "C" {
void *Microphone__6CLevelCFi(void *level, int index);
void *__opP6CActor__Ct8safe_ptr1Z6CActor(const void *safePtr);
void *__rf__17safe_ptrCFv(void *safePtr);
void SetPosition__6CActorFRC7vector3(void *actor, const struct vector3 *pos);
void BuildAngles__15CSchizoRotationFRC10quaternion(struct radian3 *outRot, const void *quat);
inline static void call_BuildAngles(struct radian3 *outRot, const void *quat)
{
  BuildAngles__15CSchizoRotationFRC10quaternion(outRot, quat);
}
void SetRotations__6CActorFRC7radian3(void *actor, const struct radian3 *rot);
void AddPhysics__6CActorFv(void *actor);
inline struct radian3 inline_fn(struct radian3 *arg0)
{
  return *arg0;
}

void UpdateMicrophone__13CJinxedCameraFv(void *self)
{
  char *p = (char *) self;
  void *mic = Microphone__6CLevelCFi(*((void **) (p + 0x58)), 0);
  if (mic != 0)
  {
    struct vector3 pos;
    struct radian3 rot = inline_fn((struct radian3 *) (p + 0x54C));
    pos = *((struct vector3 *) (&rot));
    void *safePtr7d4 = p + 0x7D4;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(safePtr7d4) != 0)
    {
      void *a = __rf__17safe_ptrCFv(safePtr7d4);
      pos = *((struct vector3 *) (((char *) a) + 0x48));
    }
    else
    {
      void *safePtr6f8 = p + 0x6F8;
      if (__opP6CActor__Ct8safe_ptr1Z6CActor(safePtr6f8) != 0)
      {
        void *a = __opP6CActor__Ct8safe_ptr1Z6CActor(safePtr6f8);
        pos = *((struct vector3 *) (((char *) a) + 0x48));
      }
    }
    SetPosition__6CActorFRC7vector3(mic, &pos);
    if ((*((int *) (p + 0xF4))) != 0)
    {
      call_BuildAngles(&rot, p + 0xF8);
    }
    else
    {
      const struct radian3 *src = (const struct radian3 *) (p + 0x108);
      int x = *((const int *) &src->x);
      int y = *((const int *) &src->y);
      int z = *((const int *) &src->z);
      *((int *) &rot.x) = x;
      *((int *) &rot.y) = y;
      *((int *) &rot.z) = z;
    }
    SetRotations__6CActorFRC7radian3(mic, &rot);
    const struct vector3 *vel;
    void *phys = *((void **) (p + 0x114));
    if (phys != 0)
    {
      vel = (const struct vector3 *) (((char *) phys) + 0x1C);
    }
    else
    {
      vel = &m_ZeroVector__6CActor;
    }
    if ((*((void **) (((char *) mic) + 0x114))) == 0)
    {
      AddPhysics__6CActorFv(mic);
    }
    *((struct vector3 *) (((char *) (*((void **) (((char *) mic) + 0x114)))) + 0x1C)) = *vel;
  }
}

}
