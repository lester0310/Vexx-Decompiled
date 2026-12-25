
extern "C" {
extern const float lbl_80281A20;
extern const float lbl_80281A24;
extern const float lbl_802831A4;
void *Player__6CLevelCFi(void *level, int index);
int fn_80198354(void *player);
void *__cl__Ct8safe_ptr1Z6CActor(void *sp);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void *target, const void *pos);
int fn_801B1A48(void *self, float arg);
int fn_801CC82C(void *self, float arg);
inline static int IsExpired(const float *timer)
{
  return timer[3] > timer[2];
}

void fn_801B1ED8(char *self)
{
  int prevMode = 0;
  char *pMode = *((char **) (self + 0x144));
  if (pMode != 0)
  {
    prevMode = *((int *) (pMode + 4));
  }
  if (prevMode == 25)
  {
    return;
  }
  int playerFlag = fn_80198354(Player__6CLevelCFi(*((void **) (self + 0x58)), 0));
  if (playerFlag == 0)
  {
    void *sp = self + 0x580;
    int farAway = 0;
    if (__cl__Ct8safe_ptr1Z6CActor(sp) != 0)
    {
      void *target = __cl__Ct8safe_ptr1Z6CActor(sp);
      char *player = (char *) Player__6CLevelCFi(*((void **) (self + 0x58)), 0);
      if (SignedDistanceToBoundary__7CRegionCFRC7vector3(target, player + 0x48) > lbl_80281A24)
      {
        farAway = 1;
      }
    }
    if ((farAway == 0) && (fn_801B1A48(self, lbl_80281A20) == 0))
    {
      typedef int (*VFn)(void *, int);
      char *vt = *((char **) (self + 0x260));
      int offset = *((short *) (vt + 0x260));
      ((VFn) (*((void **) (vt + 0x264))))(self + offset, 4);
      return;
    }
  }
  if (fn_801CC82C(self, lbl_802831A4) != 0)
  {
    typedef void (*VFn)(void *, int);
    char *vt = *((char **) (self + 0x260));
    ((VFn) (*((void **) (vt + 0x49C))))(self + (*((short *) (vt + 0x498))), 0);
    return;
  }
  if (IsExpired((const float *) (self + 0x604)) && (playerFlag != 0))
  {
    typedef void (*VFn)(void *, int);
    char *vt = *((char **) (self + 0x260));
    ((VFn) (*((void **) (vt + 0x264))))(self + (*((short *) (vt + 0x260))), 22);
  }
}

}
