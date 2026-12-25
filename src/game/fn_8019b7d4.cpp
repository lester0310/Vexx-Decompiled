extern "C" {
extern char __vt__13CStateMachine;
void __ct__6CActorFv_800BA1C4(void *object);
unsigned short __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(void *vector, unsigned int count, const void *value, const void *allocator);

void *__ct__13CStateMachineFUi(void *object, unsigned int count)
{
  unsigned int initialValue;
  unsigned int c;
  char *vec;
  unsigned int *pVal;
  unsigned int allocatorStorage;
  __ct__6CActorFv_800BA1C4(object);
  c = count;
  vec = ((char *) object) + 0x274;
  pVal = &initialValue;
  *((void **) (((char *) object) + 0x260)) = &__vt__13CStateMachine;
  *((unsigned int *) (((char *) object) + 0x268)) = 0;
  *((unsigned int *) (((char *) object) + 0x26C)) = 0;
  *((unsigned int *) (((char *) object) + 0x270)) = 0;
  initialValue = 0;
  __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(vec, c, pVal, &allocatorStorage);
  return object;
}
}
