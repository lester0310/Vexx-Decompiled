struct Vec3 {
    float x, y, z;
};

struct CCollision {
    char data[104];
};

extern "C" {
extern const float lbl_80280F40; // 0.0f
extern const float lbl_80280F44; // 0.5f
extern const float lbl_80280F48; // 4.0f
extern const float lbl_80280F4C; // 0.2f

void fn_8011531C();
void fn_801175B0(void* p, float cur, float a, float b);
int fn_801ACA04(void* self);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* sp);
Vec3 BackwardInWorld__6CActorCFv(const void* actor);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision& col, void* actor, int flags, const Vec3& pos, const Vec3& dir, float radius);
void fn_8011A308(void* self, int arg);
void fn_802153F8(int a, const Vec3* pos);

void fn_801AB574(char* self) {
    Vec3 v8;
    Vec3 v24;
    Vec3 bwd;
    Vec3 v56;
    CCollision col;
    Vec3 dir;
    char pad[4];

    fn_8011531C();
    fn_801175B0(self + 1984, *(float*)(self + 1984), lbl_80280F40, lbl_80280F44);

    if (fn_801ACA04(self) == 0) {
        fn_8011A308(self, 1);
        return;
    }

    void* sp = self + 1784;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(sp) == 0) {
        fn_8011A308(self, 1);
        return;
    }

    v8 = *(Vec3*)((char*)__opP6CActor__Ct8safe_ptr1Z6CActor(sp) + 72);
    bwd = BackwardInWorld__6CActorCFv(__opP6CActor__Ct8safe_ptr1Z6CActor(sp));
    v24.x = bwd.x * lbl_80280F48;
    v24.y = bwd.y * lbl_80280F48;
    v24.z = bwd.z * lbl_80280F48;
    v8.x += v24.x;
    v8.y += v24.y;
    v8.z += v24.z;

    v24 = *(Vec3*)((char*)__opP6CActor__Ct8safe_ptr1Z6CActor(sp) + 72);
    v56 = v8;

    void* act = __opP6CActor__Ct8safe_ptr1Z6CActor(sp);
    void* level = *(void**)(self + 88);

    dir.x = v56.x - v24.x;
    dir.y = v56.y - v24.y;
    dir.z = v56.z - v24.z;

    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, act, 3, v24, dir, lbl_80280F4C) != 0) {
        fn_8011A308(self, 1);
    } else {
        fn_802153F8(fn_801ACA04(self), &v8);
    }
}
}