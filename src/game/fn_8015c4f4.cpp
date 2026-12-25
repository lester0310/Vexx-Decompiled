
extern "C" {
extern const float lbl_802753B8;

struct S {
    char pad[0x7c];
    float f7c;
    int f80;
    int f84;
};

void Show__12CHealthMeterFi(S* self, int flag) {
    if (flag == 0) {
        if (!(self->f7c <= lbl_802753B8)) {
            return;
        }
    }
    self->f80 = 1;
    self->f7c = lbl_802753B8;
    self->f84 = 0;
}
}
