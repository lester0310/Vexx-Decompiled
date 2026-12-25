

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A70C;
}

int CPlayerObject::ShouldBeginPushing(const CCollision& arg1, const CActor& arg2) const {
  int new_var;
  float f = (*(&m_parameters.fWallFacingAngle)) * lbl_8027A70C;
  float f_buf = f;
  int r28 = 0;
  int r29 = 0;
  int c = PlayerFacingWall(arg1.m_contact.m_normal, f_buf);
  char *pCopy = (char *) c;
  if (c != 0)
  {
    char *r9 = *((char **) (&m_mode));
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
        int r0_flags = *((int*)&arg2.unknown56);
        int r9_flag = (r0_flags & new_var) != 0;
        if (r9_flag != 0)
        {
          int r9_zero = (*((int*)&m_miniGameAI)) != 0;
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
