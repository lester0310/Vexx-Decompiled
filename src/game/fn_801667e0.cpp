
extern "C" {
extern void *_g_JinxedGame;
extern const float lbl_80276FE0;
extern const float lbl_80276FE4;
extern const float lbl_80276FE8;
extern const float lbl_80276FEC;
float fn_800D55A0(void *actor, void *pos);
int VexxPowerLevel__11CJinxedGameCFv(void *game);
int VexxPowerLimit__11CJinxedGameCFv(void *game);
void SetVexxPowerLevel__11CJinxedGameFi(void *game, int val);
int VexxPowerIsOn__11CJinxedGameCFv(void *game);
void SetVexxPowerOn__11CJinxedGameFi(void *game, int val);
void Update__17CVexxFireBallModeFf(char *self, float dt)
{
  void *game = _g_JinxedGame;
  *((float *) (self + 4)) -= dt;
  float zero = 0.0f;
  if ((*((float *) (self + 8))) > zero)
  {
    *((float *) (self + 8)) -= dt;
    if (((*((float *) (self + 8))) <= zero) || (fn_800D55A0(*((void **) (self + 0x3C)), (*((char **) (self + 0x3C))) + 0x3834) > lbl_80276FE4))
    {
      *((int *) ((*((char **) (self + 0x3C))) + 0x3840)) = 0;
    }
  }
  if (VexxPowerLevel__11CJinxedGameCFv(game) > VexxPowerLimit__11CJinxedGameCFv(game))
  {
    SetVexxPowerLevel__11CJinxedGameFi(game, VexxPowerLimit__11CJinxedGameCFv(game));
  }
  if (VexxPowerIsOn__11CJinxedGameCFv(game) != 0)
  {
    const float *pRate = &lbl_80276FE8;
    int count = VexxPowerLevel__11CJinxedGameCFv(game);
    float acc = (*((float *) self)) + (dt * (*(&lbl_80276FE8)));
    *((float *) self) = acc;
    if (acc >= lbl_80276FEC)
    {
      do
      {
        acc -= lbl_80276FEC;
        count--;
      }
      while (acc >= lbl_80276FEC);
      *((float *) self) = acc;
    }
    if (count <= 0)
    {
      SetVexxPowerLevel__11CJinxedGameFi(game, 0);
      SetVexxPowerOn__11CJinxedGameFi(game, 0);
      *((int *) ((*((char **) (self + 0x3C))) + 0x3840)) = 0;
    }
    else
    {
      SetVexxPowerLevel__11CJinxedGameFi(game, count);
    }
  }
}

}
