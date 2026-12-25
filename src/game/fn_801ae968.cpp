struct ActorStorage801AE968 {
    char pad0[0x260];
    void* vt;
    char pad1[0x3B2 - 0x264];
    unsigned char b3B2;
    unsigned char b3B3;
    char pad2[0x580 - 0x3B4];
    int i580;
    int i584;
    int i588;
    int i58C;
    float f590;
    float f594;
    float f598;
    int i59C;
    int i5A0;
    int i5A4;
    float vectors[12];
};

extern "C" {
extern char __vt__Q26Bosses10CMummyBall;
extern const float lbl_80281514;
extern const float lbl_80281518;
extern const float lbl_8028151C;
extern const float lbl_80281520;
extern const float lbl_80281524;
extern const float lbl_80281528;

void __ct__9CCreatureFPCcPCcPCc(void* obj, void* a, void* b, void* c);
void fn_80226014(float* first, float* last, const float& val);

void* Make__Q26Bosses10CMummyBallFPCcPCcPCc(void* a, void* b, void* c) {
    ActorStorage801AE968* o = new ActorStorage801AE968;
    __ct__9CCreatureFPCcPCcPCc(o, a, b, c);

    o->i580 = 0;
    float* p0 = o->vectors;
    o->b3B3 = 1;
    float* p1 = o->vectors + 3;
    float zeroFloat = lbl_80281518;
    o->i584 = 0;
    o->b3B2 = 0;
    o->vt = &__vt__Q26Bosses10CMummyBall;
    float initialValue = lbl_80281514;
    float* p2 = o->vectors + 6;
    o->f594 = zeroFloat;
    o->f598 = zeroFloat;
    o->f590 = initialValue;
    o->i588 = 0;
    o->i58C = 0;

    float v0 = lbl_8028151C;
    o->i59C = 0;
    o->i5A0 = 0;
    o->i5A4 = 0;
    float* p3 = o->vectors + 9;

    fn_80226014(p0, p1, v0);
    float v1 = lbl_80281520;
    fn_80226014(p1, p2, v1);
    float v2 = lbl_80281524;
    fn_80226014(p2, p3, v2);
    float v3 = lbl_80281528;
    fn_80226014(p3, p3 + 3, v3);
    return o;
}
}
