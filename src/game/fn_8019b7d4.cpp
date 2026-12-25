extern "C" {
extern char lbl_802B5510;
void __ct__6CActorFv_800BA1C4(void *object);
unsigned short fn_80252578(void *vector, unsigned int count, const void *value, const void *allocator);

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
  *((void **) (((char *) object) + 0x260)) = &lbl_802B5510;
  *((unsigned int *) (((char *) object) + 0x268)) = 0;
  *((unsigned int *) (((char *) object) + 0x26C)) = 0;
  *((unsigned int *) (((char *) object) + 0x270)) = 0;
  initialValue = 0;
  fn_80252578(vec, c, pVal, &allocatorStorage);
  return object;
}
}
