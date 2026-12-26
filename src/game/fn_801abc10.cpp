struct Pair
{
  int a;
  void *b;
};
extern "C" {
extern void *_g_JinxedGame;
void fn_801ABF44();
void *fn_801ACA04(void *self);
void SetIgnoreInfluencers__14CBlendedCameraFi(void *self, void *arg);
void UpdateMicrophone__13CJinxedCameraFv(void *self);
int FollowBehavior__13CJinxedCameraCFv(void *cam);
void *__opP6CActor__Ct8safe_ptr1Z6CActor(void *sp);
int JoystickIsActive__6CActorCFv(void *act);
void *LastJoystickId__6CActorCFv(void *act);
void fn_80253ECC(void *self, float dt, void *target);
void AdvanceFirstPerson__13CJinxedCameraFf(void *self, float dt);
void Update__18CThirdPersonCameraFf(void *self, float dt);
void Update__13CJinxedCameraFf(char *self, float dt)
{
  char *new_var2;
  void **new_var;
  struct
  {
    struct Pair pair;
  } fr;
  if ((*((int *) (self + 2016))) == 0)
  {
    *((int *) (self + 2016)) = 1;
    fn_801ABF44();
  }
  if (fn_801ACA04(self) != 0)
  {
    char *target = (char *) fn_801ACA04(self);
    *((void **) (target + 664)) = *((void **) (((char *) (*((void **) (&_g_JinxedGame)))) + 300));
    target = (char *) fn_801ACA04(self);
    *((void **) (target + 1768)) = *((void **) (((char *) (*((void **) (&_g_JinxedGame)))) + 308));
  }
  new_var = (void **) (self + 88);
  char *game = *((char **) (&_g_JinxedGame));
  *((void **) (self + 1368)) = *((void **) (game + 312));
  *((void **) (self + 1424)) = *((void **) (game + 316));
  SetIgnoreInfluencers__14CBlendedCameraFi(self, *((void **) (game + 320)));
  UpdateMicrophone__13CJinxedCameraFv(self);
  if ((FollowBehavior__13CJinxedCameraCFv(*new_var) & 16) == 0)
  {
    void *sp = self + 1784;
    void *jinxed;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(self + 1784) != 0)
    {
      int active = 0;
      char *act = (char *) __opP6CActor__Ct8safe_ptr1Z6CActor(self + 1784);
      if ((*((int *) (act + 552))) != 0)
      {
        new_var2 = act;
        if (JoystickIsActive__6CActorCFv(new_var2) != 0)
        {
          active = 1;
        }
      }
      if (active != 0)
      {
        void *act2 = __opP6CActor__Ct8safe_ptr1Z6CActor(self + 1784);
        char *p1892 = self + 1892;
        fr.pair.b = LastJoystickId__6CActorCFv(act2);
        *((struct Pair *) (p1892 + 36)) = fr.pair;
        fn_80253ECC(p1892, dt, self);
      }
    }
  }
  AdvanceFirstPerson__13CJinxedCameraFf(self, dt);
  Update__18CThirdPersonCameraFf(self, dt);
}

}
