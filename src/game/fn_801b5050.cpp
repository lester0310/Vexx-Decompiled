
extern "C" {
extern const float lbl_80281F10;
extern const float lbl_80281F14;
void ResetTargets__10CGeneralAiFv();
void *Player__6CLevelCFi(void *level, int index);
void fn_801D3518(void *sub, void *player);
void AddPhysics__6CActorFv(void *actor);
void SetMass__13CBasicPhysicsFf(void *phys, float mass);
void EnterSummonPlayerMode__Q26Bosses6CSumo1Fv(char *self)
{
  float zero = lbl_80281F10;
  char *sub = self + 1368;
  char *new_var;
  *((float *) (self + 1632)) = zero;
  ResetTargets__10CGeneralAiFv();
  void *level = *((void **) (self + 88));
  void *player = Player__6CLevelCFi(level, 0);
  fn_801D3518(sub, player);
  char *phys;
  *((float *) (self + 900)) = lbl_80281F14;
  float mass;
  float tmp;
  new_var = *((char **) (self + 276));
  if (new_var != 0)
  {
    phys = new_var;
    tmp = *((float *) (phys + 4)); mass = tmp;
  }
  else
  {
    mass = zero;
  }
  tmp = lbl_80281F10;
  *((float *) (self + 1420)) = mass;
  if ((*((void **) (self + 276))) == 0)
  {
    AddPhysics__6CActorFv(self);
  }
  SetMass__13CBasicPhysicsFf(*((void **) (self + 276)), tmp);
}

}
