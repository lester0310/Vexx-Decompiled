extern "C" {
int fn_80178218(void *);
int fn_8017FD6C(char *self)
{
  int r30 = *((int *) (self + 0x83c));
  if ((r30 == 0x6c) && ((*((int *) (self + 0x84c))) == 0))
  {
    int r29 = 0;
    if (fn_80178218(self) != 0)
    {
      r29 = 1;
    }
    else
    {
      char *sub = *((char **) (self + 0x144));
      int found = 0;
      int v = 0;
      char *s = sub;
      int is_null = sub == 0;
      if (!is_null)
      {
        do { s = *((char **) s); v = (int) s; } while (0);
      }
      if (v == 0x3f)
      {
        found = 1;
      }
      else
      {
        int v2 = 0;
        if (!is_null)
        {
          s = *((char **) sub);
          v2 = (int) s;
        }
        if (v2 == 0x40)
        {
          found = 1;
        }
      }
      if (found != 0)
      {
        r29 = 1;
      }
      v = 0;
    }
    if (!r29)
    {
      r30 = 0xbd;
    }
  }
  return r30;
}
}
