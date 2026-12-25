struct Vec3 {
    float x, y, z;
};

extern "C" {
extern int lbl_8031EAE8;
extern float lbl_8031EAE4;
extern const float lbl_802819FC; // 1.48353f
extern const float lbl_80281A00; // 0.0f
extern const float lbl_80281A04; // 1e-25f

float x_cos__Ff(float angle);
char* __rf__17safe_ptrCFv(void* sp);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_1oversqrt__Ff(float x);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void* actor, const void* pos);

int IsCloseToEdgeAndFacingAwayFromCenter__Q26Bosses5CSumoCFf(char* self, float minVal) {
    if (lbl_8031EAE8 == 0) {
        lbl_8031EAE4 = x_cos__Ff(lbl_802819FC);
        lbl_8031EAE8 = 1;
    }

    char* sp = self + 0x580;
    const Vec3* pos = (const Vec3*)(self + 0x48);
    Vec3 storage;
    Vec3* diff = &storage;
    Vec3 fwd;
    char* target = __rf__17safe_ptrCFv(sp);
    *diff = *(const Vec3*)(target + 0x48);
    diff->x -= pos->x;
    diff->y -= pos->y;
    diff->z -= pos->z;

    ForwardInWorld__6CActorCFv(&fwd, self);

    float zero = lbl_80281A00;
    float eps = *(const volatile float*)&lbl_80281A04;

    diff->y = zero;
    float sq1 = diff->x * diff->x + diff->z * diff->z;
    bool ok1 = (sq1 >= eps);
    if (ok1) {
        float inv = x_1oversqrt__Ff(sq1);
        diff->x *= inv;
        diff->z *= inv;
    }

    fwd.y = zero;
    float sq2 = fwd.x * fwd.x + fwd.z * fwd.z;
    bool ok2 = (sq2 >= eps);
    if (ok2) {
        float inv = x_1oversqrt__Ff(sq2);
        fwd.x *= inv;
        fwd.z *= inv;
    }

    float dot = diff->x * fwd.x + diff->y * fwd.y + diff->z * fwd.z;
    if (dot > lbl_8031EAE4)
        return 0;

    // Keep the two rejection paths separate in ProDG.
    do {} while (0);
    if (SignedDistanceToBoundary__7CRegionCFRC7vector3(__cl__Ct8safe_ptr1Z6CActor(sp), pos) < minVal)
        return 0;
    return 1;
}
}
