// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281EA4;
void* __cl__Ct8safe_ptr1Z6CActor(void*);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void*, void*);
void CCreature_SetMode_safe(void*, int);

void SetMode__Q26Bosses5CSumoFi(char* self, int mode) {
    if (mode == 22) {
        int m = 0;
        int* p = *(int**)(self + 0x144);
        if (p != 0) {
            m = *p;
        }
        if (m != 15) {
            const float* thresh = &lbl_80281EA4;
            void* actor = __cl__Ct8safe_ptr1Z6CActor(self + 0x580);
            if (SignedDistanceToBoundary__7CRegionCFRC7vector3(actor, self + 0x48) > *thresh) {
                mode = 15;
            }
        }
    }
    CCreature_SetMode_safe(self, mode);
}
}
