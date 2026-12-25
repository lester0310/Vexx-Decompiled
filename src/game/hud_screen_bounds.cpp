extern "C" {
extern void* __vt__10CVexxDeity;
void* __ct__6CDeityFPCcPCc(void* self);

void* __ct__10CVexxDeityFPCcPCc(void* self)
{
    __ct__6CDeityFPCcPCc(self);
    *(void**)((char*)self + 0x260) = &__vt__10CVexxDeity;
    char* p = (char*)self + 0x2E0;
    p[3] = -1;
    *((char*)self + 0x2E0) = 0;
    p[1] = 0;
    p[2] = 0;
    return self;
}
}
