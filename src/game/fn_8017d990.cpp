
extern "C" {
extern const float lbl_8027A70C;
int PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(char *, char *, float *);
int ShouldBeginPushing__13CPlayerObjectCFRC10CCollisionRC6CActor(char *self, char *arg1, char *arg2)
{
  char *p31 = self;
  char *p30 = arg2;
  int new_var;
  float f = (*((float *) (p31 + 1088))) * lbl_8027A70C;
  float f_buf = f;
  int r28 = 0;
  int r29 = 0;
  int c = PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(p31, arg1 + 36, &f_buf);
  char *pCopy = (char *) c;
  if (c != 0)
  {
    char *r9 = *((char **) (p31 + 324));
    int isNull = r9 == 0;
    pCopy = r9;
    int r10 = 0;
    if (!isNull)
    {
      r10 = *((int *) pCopy);
    }
    if (r10 != 6)
    {
      pCopy = (char *) r10;
      int r0 = 0;
      if (!isNull)
      {
        r0 = *((int *) r9);
      }
      pCopy = (char *) r0;
      new_var = 4;
      if (r0 != 25)
      {
        int r0_flags = *((int *) (p30 + 56));
        int r9_flag = (r0_flags & new_var) != 0;
        if (r9_flag != 0)
        {
          int r9_zero = (*((int *) (p31 + 648))) != 0;
          if (r9_zero == 0)
          {
            r29 = 1;
          }
        }
      }
    }
  }
  if (r29 != 0)
  {
    r28 = 1;
  }
  return r28;
}

}
