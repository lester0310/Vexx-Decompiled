// Vexx (GJXP51) - Span Area 1: fn_8017f34c
// Address: 0x8017F34C - 0x8017F78C (size 0x440)

struct vector3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];
};

extern "C" {
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const vector3*, const vector3*, float);
void* Refresh__6CActorCFv(void*);

extern int lbl_8031D0E4;
extern vector3 lbl_8031D0D8;
extern int lbl_8031D0F4;
extern vector3 lbl_8031D0E8;
extern int lbl_8031D104;
extern vector3 lbl_8031D0F8;
extern int lbl_8031D114;
extern vector3 lbl_8031D108;
extern int lbl_8031D124;
extern vector3 lbl_8031D118;
extern int lbl_8031D134;
extern vector3 lbl_8031D128;

static inline void DispatchRefresh(void* actor) {
    if (*(char*)((char*)actor + 50) != 0) {
        char* vtbl = *(char**)((char*)actor + 608);
        void* r = *(void**)((char*)actor + 124);
        void* refresh_obj = 0;
        if (r != 0) {
            refresh_obj = Refresh__6CActorCFv(r);
        }
        short off = *(short*)(vtbl + 776);
        char* adj = (char*)actor + off;
        (*(void (**)(void*, void*))(vtbl + 780))(adj, refresh_obj);
        *(char*)((char*)actor + 50) = 0;
    }
}

static inline void TransformPoint(vector3* out, const matrix4* mat, const vector3* pt) {
    float x = pt->x * mat->m[0][0] + pt->y * mat->m[1][0] + pt->z * mat->m[2][0] + mat->m[3][0];
    float y = pt->x * mat->m[0][1] + pt->y * mat->m[1][1] + pt->z * mat->m[2][1] + mat->m[3][1];
    float z = pt->x * mat->m[0][2] + pt->y * mat->m[1][2] + pt->z * mat->m[2][2] + mat->m[3][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

int fn_8017F34C(void* self) {
    if (lbl_8031D0E4 == 0) {
        lbl_8031D0E4 = 1;
        lbl_8031D0D8.x = 0.0f;
        lbl_8031D0D8.y = 0.0f;
        lbl_8031D0D8.z = 0.0f;
    }

    if (lbl_8031D0F4 == 0) {
        lbl_8031D0F4 = 1;
        lbl_8031D0E8.x = 0.0f;
        lbl_8031D0E8.y = 1.6f;
        lbl_8031D0E8.z = 0.0f;
    }

    if (lbl_8031D104 == 0) {
        lbl_8031D104 = 1;
        lbl_8031D0F8.x = 0.0f;
        lbl_8031D0F8.y = 0.8f;
        lbl_8031D0F8.z = -0.3f;
    }

    if (lbl_8031D114 == 0) {
        lbl_8031D114 = 1;
        lbl_8031D108.x = 0.0f;
        lbl_8031D108.y = 0.8f;
        lbl_8031D108.z = 0.0f;
    }

    if (lbl_8031D124 == 0) {
        lbl_8031D124 = 1;
        lbl_8031D118.x = 0.0f;
        lbl_8031D118.y = 0.9f;
        lbl_8031D118.z = 0.0f;
    }

    if (lbl_8031D134 == 0) {
        lbl_8031D134 = 1;
        lbl_8031D128.x = 0.0f;
        lbl_8031D128.y = 0.0f;
        lbl_8031D128.z = -0.4f;
    }

    vector3 p112 = *(vector3*)((char*)self + 72);
    char collBuf[100];
    void* level = *(void**)((char*)self + 88);

    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, collBuf, self, 3, &p112, &lbl_8031D0E8, 0.15f) != 0) {
        return 0;
    }

    DispatchRefresh(self);

    const matrix4* mat = (const matrix4*)((char*)self + 328);
    vector3 pTrans;
    TransformPoint(&pTrans, mat, &lbl_8031D0F8);

    p112.x += pTrans.x;
    p112.y += pTrans.y;
    p112.z += pTrans.z;

    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, collBuf, self, 3, &p112, &pTrans, 0.15f) != 0) {
        return 0;
    }

    vector3 v128;
    v128.x = *(float*)((char*)self + 72) + lbl_8031D118.x;
    v128.y = *(float*)((char*)self + 76) + lbl_8031D118.y;
    v128.z = *(float*)((char*)self + 80) + lbl_8031D118.z;

    p112 = v128;

    DispatchRefresh(self);

    vector3 pTrans2;
    TransformPoint(&pTrans2, (const matrix4*)((char*)self + 328), &lbl_8031D128);

    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, collBuf, self, 3, &p112, &v128, 0.15f) != 0) {
        return 0;
    }

    return 1;
}
}
