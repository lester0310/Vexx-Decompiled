
extern "C" {
extern const float lbl_802820F8;
extern const float lbl_802820FC;
extern const float lbl_802831A4;
void *Player__6CLevelCFi(void *level, int index);
int HasReachedMoveTarget__10CGeneralAiCFf(void *self, float arg);
inline static int HasPtr(const void *p)
{
  return p != 0;
}

void AdvancePatrolMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf(char *self)
{
  int new_var;
  float zero = lbl_802820F8;
  if (!((*((float *) (self + 0x51C))) > zero))
  {
    char *player = (char *) Player__6CLevelCFi(*((void **) (self + 0x58)), 0);
    char *p200 = *((char **) (player + 0x200));
    float val;
    if (p200 != 0)
    {
      val = *((float *) (p200 + 0x18));
      new_var = 0x24;
    }
    else
    {
      val = zero;
    }
    if (val < lbl_802820FC)
    {
      char *mode = *((char **) (self + 0x144));
      if (HasPtr(mode))
      {
        *((int *) (mode + new_var)) = 0;
      }
      typedef void (*VFn)(void *, int);
      char *vt = *((char **) (self + 0x260));
      ((VFn) (*((void **) (vt + 0x264))))(self + (*((short *) (vt + 0x260))), 4);
      return;
    }
  }
  if (HasReachedMoveTarget__10CGeneralAiCFf(self, lbl_802831A4) != 0)
  {
    typedef void (*VFn)(void *, int);
    char *vt = *((char **) (self + 0x260));
    ((VFn) (*((void **) (vt + 0x49C))))(self + (*((short *) (vt + 0x498))), 0);
  }
}

}
