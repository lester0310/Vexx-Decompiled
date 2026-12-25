extern "C" {
extern void* lbl_802B21D8;
void* __ct__6CDeityFPCcPCc(void* self);

void* __ct__10CVexxDeityFPCcPCc(void* self)
{
    __ct__6CDeityFPCcPCc(self);
    *(void**)((char*)self + 0x260) = &lbl_802B21D8;
    char* p = (char*)self + 0x2E0;
    p[3] = -1;
    *((char*)self + 0x2E0) = 0;
    p[1] = 0;
    p[2] = 0;
    return self;
}
}
