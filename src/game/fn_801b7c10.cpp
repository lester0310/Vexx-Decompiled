// Vexx (GJXP51) - Span Area 1: fn_801b7c10
// Address: 0x801B7C10 - 0x801B7D4C (size 0x13C)
// Symbol: __ct__Q26Bosses15CBaseNormalYabuFPCcPCcPCc (__ct__Q26Bosses15CBaseNormalYabuFPCcPCcPCc)

extern "C" {
extern float lbl_8028252C;
extern const float lbl_80282530;
extern const float lbl_80282534;
extern char __vt__Q26Bosses12CNormalYabu1[];
extern char __vt__Q26Bosses15CBaseNormalYabu[];
extern char __vt__Q26Bosses9CBaseYabu[];

void __ct__9CCreatureFPCcPCcPCc(void* self);
void fn_80254CC8(void* self, void* scratch);
void __ct__17safe_ptr_6CActor_FP6CActor(void* self, void* arg);
void fn_80254C58(void* self);
void __t8safe_ptr1Z6CActor(void* self);

void* __ct__Q26Bosses15CBaseNormalYabuFPCcPCcPCc(void* self) {
    char* p = static_cast<char*>(self);

    __ct__9CCreatureFPCcPCcPCc(self);
    *(void**)(p + 0x260) = __vt__Q26Bosses9CBaseYabu;

    short buf[6];
    short* bp = buf;
    for (int i = 0; i < 6; i++) {
    }

    int zero = 0;
    int one = 1;
    int neg = -1;
    *(void**)(p + 0x260) = __vt__Q26Bosses15CBaseNormalYabu;
    *(int*)(p + 0x5C8) = zero;
    *(char*)(p + 0x3AF) = zero;
    *(char*)(p + 0x3B3) = one;
    float c = lbl_8028252C;
    *(float*)(p + 0x5D0) = c;
    fn_80254CC8(p + 0x5D4, bp);

    int flags = *(int*)(p + 0x44);
    flags = flags | 0x1000;
    *(int*)(p + 0x5FC) = one;
    *(int*)(p + 0x5E8) = neg;
    *(int*)(p + 0x5EC) = zero;
    *(int*)(p + 0x5F0) = zero;
    *(int*)(p + 0x5F4) = zero;
    *(int*)(p + 0x5F8) = zero;
    *(int*)(p + 0x600) = zero;
    *(int*)(p + 0x604) = zero;
    *(int*)(p + 0x608) = zero;
    *(int*)(p + 0x60C) = zero;
    *(int*)(p + 0x44) = flags;
    *(void**)(p + 0x260) = __vt__Q26Bosses12CNormalYabu1;

    __ct__17safe_ptr_6CActor_FP6CActor(p + 0x610, 0);
    __t8safe_ptr1Z6CActor(p + 0x61C);
    __t8safe_ptr1Z6CActor(p + 0x628);

    float* q = (float*)(p + 0x650);
    *(int*)(p + 0x648) = neg;
    q[0] = lbl_80282530;
    *(int*)(p + 0x644) = zero;
    *(int*)(p + 0x64C) = zero;
    q[1] = lbl_80282534;
    q[2] = c;
    q[3] = c;
    fn_80254C58(q);

    *(float*)(p + 0x660) = c;
    *(char*)(p + 0x664) = zero;
    *(char*)(p + 0x665) = zero;
    *(char*)(p + 0x666) = zero;
    *(int*)(p + 0x5F4) = 2;
    *(int*)(p + 0x5F8) = 2;

    return self;
}
}
