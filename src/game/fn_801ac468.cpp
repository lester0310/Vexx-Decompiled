extern "C" {
extern const float lbl_80280FE4;
extern const float lbl_80280FE8;
extern const float lbl_80280FEC;

void Setup__20CCosineInterpolationFfff(void*, float, float, float);

struct Target {
    // 
};

void FirstPersonOn__13CJinxedCameraFv(char* self) {
    *(int*)(self + 0x7bc) = 1;
    Setup__20CCosineInterpolationFfff(self + 0x7c0, lbl_80280FE4, lbl_80280FE8, lbl_80280FEC);
    char* vtbl = *(char**)(self + 0x260);
    short off = *(short*)(vtbl + 0x330);
    typedef void (*VFunc)(void*);
    VFunc fn = *(VFunc*)(vtbl + 0x334);
    fn(self + off);
}
}
