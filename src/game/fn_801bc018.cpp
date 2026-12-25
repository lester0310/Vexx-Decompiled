// Levers: empty do{}while(0) after the base ctor call is a sched1 barrier that keeps
// `q` (buf+4) in the loop preheader; buf+2 goes through a block-local copy `pp` so
// local-alloc gives it r28 first; mutable lbl_80282C68 orders the lfs after the byte
// stores; `int one` shares r29 with the byte store; last uses (0x644/0x600) written last
// so sched1's register-weight tie-break emits the tail in retail order; int-returning
// fn_80254E00 flips the arg-setup order.

extern "C" {
extern float lbl_80282C68;
extern char __vt__Q26Bosses12CNormalYabu2[];
extern char __vt__Q26Bosses15CBaseNormalYabu[];
extern char __vt__Q26Bosses9CBaseYabu[];

void __ct__9CCreatureFPCcPCcPCc(void*);
void fn_80254CC8(void*, void*);
int fn_80254E00(void*, int, void*, void*);
void __ct__17safe_ptr_6CActor_FP6CActor(void*, void*);

void* fn_801BC018(void* self, void* arg2, void* arg3, void* arg4) {
    (void)arg2;
    (void)arg3;
    (void)arg4;
    char* p = static_cast<char*>(self);
    int buf[6];
    int* pp0 = buf + 2;

    __ct__9CCreatureFPCcPCcPCc(self);
    do { } while (0);
    *reinterpret_cast<void**>(p + 0x260) = __vt__Q26Bosses9CBaseYabu;

    int* q = buf + 4;
    int* pb = buf;
    for (int i = 0; i < 6; i++) {
    }

    *reinterpret_cast<void**>(p + 0x260) = __vt__Q26Bosses15CBaseNormalYabu;
    *reinterpret_cast<int*>(p + 0x5C8) = 0;
    *reinterpret_cast<unsigned char*>(p + 0x3AF) = 0;
    int one = 1;
    *reinterpret_cast<unsigned char*>(p + 0x3B3) = one;
    *reinterpret_cast<float*>(p + 0x5D0) = lbl_80282C68;
    int* pp = pp0;
    pp0++;
    fn_80254CC8(p + 0x5D4, pb);

    int flags = *reinterpret_cast<int*>(p + 0x44);
    flags = flags | 0x1000;
    *reinterpret_cast<int*>(p + 0x5E8) = -1;
    *reinterpret_cast<int*>(p + 0x5EC) = 0;
    *reinterpret_cast<int*>(p + 0x5F0) = 0;
    *reinterpret_cast<int*>(p + 0x5F4) = 0;
    *reinterpret_cast<int*>(p + 0x5F8) = 0;
    buf[2] = 0;
    *reinterpret_cast<int*>(p + 0x5FC) = 1;
    *reinterpret_cast<int*>(p + 0x600) = 0;
    *reinterpret_cast<int*>(p + 0x604) = 0;
    *reinterpret_cast<int*>(p + 0x608) = 0;
    *reinterpret_cast<int*>(p + 0x44) = flags;
    pp[1] = 0;
    *reinterpret_cast<int*>(p + 0x60C) = 0;
    *reinterpret_cast<void**>(p + 0x260) = __vt__Q26Bosses12CNormalYabu2;
    fn_80254E00(p + 0x610, 6, pp, q);

    *reinterpret_cast<int*>(p + 0x620) = 0;
    *reinterpret_cast<int*>(p + 0x624) = 0;
    __ct__17safe_ptr_6CActor_FP6CActor(p + 0x628, 0);
    *reinterpret_cast<int*>(p + 0x634) = 1;
    *reinterpret_cast<int*>(p + 0x638) = 1;
    *reinterpret_cast<int*>(p + 0x63C) = 0;
    *reinterpret_cast<int*>(p + 0x640) = 0;
    *reinterpret_cast<int*>(p + 0x648) = 1;
    *reinterpret_cast<int*>(p + 0x5F4) = 1;
    *reinterpret_cast<int*>(p + 0x644) = 0;
    *reinterpret_cast<int*>(p + 0x600) = 1;

    return self;
}
}
