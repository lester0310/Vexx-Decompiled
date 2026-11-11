// Vexx (GJXP51) - Span Area 1: fn_801989e0
// Address: 0x801989E0 - 0x80198A50 (size 0x70)
// Symbol: fn_801989E0 (fn_801989E0)



struct Vec3 {
    float x, y, z;
};

extern "C" {
void fn_801EE0C8(void* p);
void fn_801EDC84(Vec3* out, void* p, void* arg);
void fn_80187A78(void* self, const Vec3* v);

void fn_801989E0(void* self) {
    Vec3 copy;
    Vec3 v;
    Vec3* pv = &v;
    void* p = (char*)self + 0xF68;
    fn_801EE0C8(p);
    fn_801EDC84(pv, p, *(void**)((char*)self + 0xA64));
    copy = *pv;
    fn_80187A78(self, &copy);
}
}
