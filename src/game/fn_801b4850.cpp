// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281EF0;
void InitializeData__Q26Bosses5CSumoFv(void*);

void InitializeData__Q26Bosses6CSumo1Fv(char* self) {
    InitializeData__Q26Bosses5CSumoFv(self);
    *(int*)(self + 0x678) = 0;
    float val = lbl_80281EF0;
    *(float*)(self + 0x66c) = *(float*)(self + 0x664) = *(float*)(self + 0x660) = val;
}
}
