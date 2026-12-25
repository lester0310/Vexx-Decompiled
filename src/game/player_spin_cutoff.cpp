struct Vec3 {
    float x, y, z;
};

struct CCollision {
    int data[26];
};

extern "C" {
extern const Vec3 lbl_8031E3C0;
extern const Vec3 lbl_8031E3B4;
extern const float lbl_802A7A28;
extern const float lbl_8027BFB0;
extern const float lbl_8027BFB8;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, CCollision&, const void*, int, const Vec3&, const Vec3&, float);
void BackwardInWorld__6CActorCFv(Vec3*, const void*);
float x_sqrt__Ff(float);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(char*, Vec3*, int, float);

int CanStandFromCrouch__13CPlayerObjectFv(char* self) {
    CCollision hit;
    Vec3 delta;
    Vec3 back;
    Vec3* tmp;
    Vec3* out;
    delta.x = lbl_8031E3C0.x - lbl_8031E3B4.x;
    delta.y = lbl_8031E3C0.y - lbl_8031E3B4.y;
    delta.z = lbl_8031E3C0.z - lbl_8031E3B4.z;
    int blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 88), hit, self, 2, *(Vec3*)(self + 72), delta, lbl_802A7A28);
    if (blocked) {
        tmp = &back;
        BackwardInWorld__6CActorCFv(tmp, self);
        float speed = lbl_8027BFB0;
        float len = x_sqrt__Ff(back.x * back.x + back.y * back.y + back.z * back.z);
        // Reusing the pointer on the zero-length path keeps the argument move before the test.
        tmp = &back;
        out = tmp;
        float scale;
        if (len > 0.0f) {
            scale = speed / len;
        } else {
            scale = 0.0f;
            out = tmp;
        }
        back.x *= scale;
        back.y *= scale;
        back.z *= scale;
        SetVelocityOverride__13CPlayerObjectFRC7vector3fi(self, out, 1, lbl_8027BFB8);
    }
    return !blocked;
}
}
