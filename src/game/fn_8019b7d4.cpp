extern "C" {
extern char lbl_802B5510;

void __ct__6CActorFv_800BA1C4(void *object);
void fn_80252578(void *vector, unsigned int count, const void *value,
                 const void *allocator);

void *fn_8019B7D4(void *object, unsigned int count) {
    __ct__6CActorFv_800BA1C4(object);
    unsigned int initialValue = 0;
    *(void **) ((char *)object + 0x260) = &lbl_802B5510;
    unsigned int c = count;
    *(unsigned int *) ((char *)object + 0x268) = 0;
    char* vec = (char *)object + 0x274;
    *(unsigned int *) ((char *)object + 0x26C) = 0;
    unsigned int* pVal = &initialValue;
    *(unsigned int *) ((char *)object + 0x270) = 0;
    unsigned int allocatorStorage;
    fn_80252578(vec, c, pVal, &allocatorStorage);
    return object;
}
}
