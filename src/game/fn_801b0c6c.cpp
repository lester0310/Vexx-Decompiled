extern "C" {
extern void* __vt__Q26Bosses5CSumo;
extern const float lbl_80281990;
extern const float lbl_80281994;

void* __ct__9CCreatureFPCcPCcPCc(void*, void*, void*, void*);
void __t8safe_ptr1Z6CActor(void*);
void __ct__17safe_ptr_6CActor_FP6CActor(void*, void*);

void* __ct__Q26Bosses5CSumoFPCcPCcPCc(char* self, void* a, void* b, void* c) {
    char* p29 = self + 0x5e4;
    __ct__9CCreatureFPCcPCcPCc(self, a, b, c);

    *(void**)(self + 0x260) = &__vt__Q26Bosses5CSumo;
    __t8safe_ptr1Z6CActor(self + 0x580);
    __ct__17safe_ptr_6CActor_FP6CActor(p29, 0);

    float neg1 = lbl_80281990;
    volatile float* p5f4 = (volatile float*)(self + 0x5f4);
    volatile float* p604 = (volatile float*)(self + 0x604);
    const volatile float* zero_ptr = &lbl_80281994;
    volatile float* p614 = (volatile float*)(self + 0x614);

    *(volatile float*)(p29 + 0xc) = neg1;

    p5f4[0] = neg1;
    p5f4[3] = neg1;
    char* r3_ret = self;
    p5f4[1] = neg1;
    p5f4[2] = neg1;

    p604[0] = neg1;
    p604[3] = neg1;
    p604[1] = neg1;
    p604[2] = neg1;

    float zero = *zero_ptr;

    p614[0] = neg1;
    p614[3] = neg1;
    p614[1] = neg1;
    p614[2] = neg1;

    *(volatile int*)(self + 0x644) = 0;
    *(volatile float*)(self + 0x5c8) = zero;
    *(volatile float*)(self + 0x58c) = zero;
    *(volatile int*)(self + 0x5c0) = 0;

    *(volatile float*)(self + 0x5f4) = zero;
    *(volatile float*)(self + 0x5f8) = zero;
    *(volatile float*)(self + 0x604) = zero;
    *(volatile float*)(self + 0x608) = zero;

    *(volatile float*)(self + 0x590) = zero;
    *(volatile float*)(self + 0x594) = zero;
    *(volatile float*)(self + 0x598) = zero;

    *(volatile float*)(self + 0x5a0) = zero;
    *(volatile float*)(self + 0x5a4) = zero;
    *(volatile float*)(self + 0x5a8) = zero;

    *(volatile float*)(self + 0x5b0) = zero;
    *(volatile float*)(self + 0x5b4) = zero;
    *(volatile float*)(self + 0x5b8) = zero;

    *(volatile float*)(self + 0x5c4) = zero;
    *(volatile unsigned char*)(self + 0x3b3) = 1;

    return r3_ret;
}
}
