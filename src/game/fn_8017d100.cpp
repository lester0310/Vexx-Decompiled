// Vexx (GJXP51) - Span Area 1: fn_8017d100
// Address: 0x8017D100 - 0x8017D548 (size 0x448)

struct vector3 {
    float x, y, z;
};

extern "C" {
int fn_80179810(void*, const vector3*, const float*);
void ForwardInWorld__6CActorCFv(vector3*, void*);
float x_sqrt__Ff(float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const vector3*, const vector3*, float);

extern float lbl_8031E3C4;
extern float lbl_8031E400;

int fn_8017D100(void* self, void* r4, void* r5) {
    void* p0 = *(void**)r4;
    if (p0 != 0 && (*(char*)((char*)p0 + 25) & 32) == 0) {
        return 0;
    }

    if (*(int*)((char*)self + 2220) == 2) {
        return 0;
    }

    int cond_r5 = 0;
    if ((*(int*)((char*)r5 + 64) & 128) != 0 && *(char*)((char*)r5 + 46) != 0 && *(void**)((char*)r5 + 164) == 0) {
        cond_r5 = 1;
    }

    int cond_self = 0;
    if ((*(int*)((char*)self + 64) & 128) != 0 && *(char*)((char*)self + 46) != 0 && *(void**)((char*)self + 164) == 0) {
        cond_self = 1;
    }

    if (cond_r5 == 0 || cond_self == 0) {
        return 0;
    }

    if ((*(int*)((char*)self + 52) & *(int*)((char*)r5 + 540)) == 0) {
        return 0;
    }

    int or_self = *(int*)((char*)self + 544) | *(int*)((char*)self + 548);
    if ((*(int*)((char*)r5 + 52) & or_self) != 0) {
        return 0;
    }

    int or_r5 = *(int*)((char*)r5 + 544) | *(int*)((char*)r5 + 548);
    if ((*(int*)((char*)self + 52) & or_r5) != 0) {
        return 0;
    }

    if ((*(int*)((char*)r5 + 68) & 2) != 0) {
        char* vtbl_r5 = *(char**)((char*)r5 + 608);
        char* adj_r5 = (char*)r5 + *(short*)(vtbl_r5 + 240);
        if ((*(int (**)(void*, void*))(vtbl_r5 + 244))(adj_r5, self) == 0) {
            return 0;
        }
    }

    if ((*(int*)((char*)self + 68) & 2) != 0) {
        char* vtbl_self = *(char**)((char*)self + 608);
        char* adj_self = (char*)self + *(short*)(vtbl_self + 240);
        if ((*(int (**)(void*, void*))(vtbl_self + 244))(adj_self, r5) == 0) {
            return 0;
        }
    }

    int flags30 = *(int*)((char*)r5 + 52);
    if ((flags30 & 32) != 0) {
        return 0;
    }
    if (*(void**)((char*)self + 3376) != 0) {
        return 0;
    }
    if ((flags30 & 2) == 0 && (flags30 & 256) == 0) {
        return 0;
    }
    if ((*(int*)((char*)r5 + 56) & 4) != 0) {
        return 0;
    }
    if (*(int*)((char*)self + 1980) != 0) {
        return 0;
    }

    float angleLimit = 0.174533f;
    const vector3* pDir = (const vector3*)((char*)r4 + 36);
    if (fn_80179810(self, pDir, &angleLimit) == 0) {
        return 0;
    }

    vector3 p8 = *(vector3*)((char*)self + 72);
    p8.y += lbl_8031E3C4;

    vector3 fwd;
    ForwardInWorld__6CActorCFv(&fwd, self);

    float len = x_sqrt__Ff(fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z);
    float scale = (len > 0.0f) ? (0.75f / len) : 0.0f;
    fwd.x *= scale;
    fwd.y *= scale;
    fwd.z *= scale;

    char collBuf[100];
    void* level = *(void**)((char*)self + 88);

    int r30 = 0;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, r4, self, 3, &p8, &fwd, 0.0f) != 0) {
        vector3 collNorm = *(vector3*)((char*)r4 + 36);
        float absNormY = (collNorm.y < 0.0f) ? -collNorm.y : collNorm.y;
        if (absNormY < lbl_8031E400) {
            r30 = 1;
        }
    }

    if (r30 == 0) {
        return 0;
    }

    float speedAngle = *(float*)((char*)self + 1320) * 0.0174533f;
    if (fn_80179810(self, pDir, &speedAngle) != 0) {
        return 1;
    }

    return 0;
}
}
