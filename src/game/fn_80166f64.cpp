extern "C" {
extern const float lbl_80277058;

struct SubVec {
    float x;
    float y;
    float z;
};

struct MyStruct {
    float f0;
    float f4;
    float f8;
    float fc;
    float f10;
    int f14;
    float f18;
    float f1c;
    int f20;
    int f24;
    int f28;
    SubVec sub;
    float f38;
};

MyStruct* __ct__13CPlayerAttackFv(MyStruct* self) {
    SubVec* pSub = &self->sub;
    self->f0 = lbl_80277058;
    self->f4 = lbl_80277058;
    self->f8 = lbl_80277058;
    self->fc = lbl_80277058;
    self->f10 = lbl_80277058;
    self->f18 = lbl_80277058;
    self->f1c = lbl_80277058;
    self->f20 = 0;
    self->f24 = 0;
    self->f14 = 0;
    self->f28 = 0;
    pSub->z = lbl_80277058;
    pSub->y = lbl_80277058;
    self->sub.x = lbl_80277058;
    self->f38 = lbl_80277058;
    return self;
}
}
