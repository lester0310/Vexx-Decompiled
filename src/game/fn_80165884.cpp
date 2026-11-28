// Vexx (GJXP51) - Span Area 1: fn_80165884
// Address: 0x80165884 - 0x80165FB0 (size 0x72C)
// Symbol: fn_80165884 (fn_80165884)

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* lbl_802A7D00;
extern const float lbl_80276F94; // 0.0f
extern const float lbl_80276F98; // 0.5f
extern const float lbl_80276F9C; // 3.0f
extern const float lbl_80276FA0; // 1e-25f
extern const double lbl_80276FA8; // 4.5036e+15 (176)
extern const float lbl_80276FB0; // 1e-07f
extern const float lbl_80276FB4; // 1e+06f
extern const float lbl_80276FB8; // 1.0f
extern const Vec3 lbl_8031D0CC;

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
float fn_801CC9CC(void*, int);
float fn_801CCA40(void*, int);
void ForwardInWorld__6CActorCFv(Vec3*, void*);
float x_1oversqrt__Ff(float);
float* fn_0x8022DBB4(float*, const float*);
void AddPhysics__6CActorFv(void*);
void* YAxis__6CLevelFv();
int fn_800D54B4(void*, void*);
void fn_80182870(void*);

static inline bool NormalizeVec(Vec3& v) {
    float lenSq = v.y * v.y + v.x * v.x + v.z * v.z;
    if (lenSq >= lbl_80276FB0) {
        float inv = x_1oversqrt__Ff(lenSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
        return true;
    } else {
        float sx = v.y * lbl_80276FB4;
        float sy = v.x * lbl_80276FB4;
        float sz = v.z * lbl_80276FB4;
        float lenSq2 = sx * sx + sy * sy + sz * sz;
        if (lenSq2 >= lbl_80276FB0) {
            float inv = x_1oversqrt__Ff(lenSq2);
            v.x = sy * inv;
            v.y = sx * inv;
            v.z = sz * inv;
            return true;
        }
    }
    return false;
}

void fn_80165884(char* self, char* target, char* attacker, void* r6) {
    char* r30 = 0;
    if (target != 0) {
        char* vtbl = *(char**)(target + 608);
        char* adj = target + *(short*)(vtbl + 8);
        void* info = (*(void* (**)(void*))(vtbl + 12))(adj);
        int isHierarchy = 0;
        if (info == &lbl_802A7D00) {
            isHierarchy = 1;
        } else if (info != 0) {
            void* baseInfo = *(void**)info;
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7D00, baseInfo) != 0) {
                isHierarchy = 1;
            }
        }
        if (isHierarchy != 0) {
            r30 = target;
        }
    }

    int isPlayer = (r30 != 0) ? 1 : 0;
    float f0_12 = *(float*)(self + 12);
    float zero = lbl_80276F94;
    float f27 = f0_12;
    if (f0_12 != zero) {
        f27 = zero;
    }
    float f0_16 = *(float*)(self + 16);
    float f28 = f0_16;
    if (f0_16 != zero) {
        f28 = zero;
    }

    if (isPlayer != 0) {
        float mult1 = fn_801CC9CC(r30, *(int*)(self + 32));
        f27 *= mult1;
        float mult2 = fn_801CCA40(r30, *(int*)(self + 32));
        f28 *= mult2;

        char* p324 = *(char**)(r30 + 324);
        int modeVal = (p324 != 0) ? *(int*)p324 : 0;
        if (modeVal == 10) {
            int count = *(int*)(r30 + 1140) + 1;
            Vec3 fwd;
            ForwardInWorld__6CActorCFv(&fwd, attacker);
            fwd.y = zero;
            float sq = fwd.x * fwd.x + fwd.z * fwd.z;
            if (sq >= lbl_80276FA0) {
                float inv = x_1oversqrt__Ff(sq);
                fwd.x *= inv;
                fwd.z *= inv;
            }
            float mult = (float)count * lbl_80276F98;
            float limit = lbl_80276F9C;
            float clamped = *fn_0x8022DBB4(&mult, &limit);
            fwd.x *= clamped;
            fwd.y *= clamped;
            fwd.z *= clamped;

            if (*(void**)(target + 276) == 0) {
                AddPhysics__6CActorFv(target);
            }
            char* phys = *(char**)(target + 276);
            *(Vec3*)(phys + 28) = fwd;

            if (*(void**)(target + 276) == 0) {
                AddPhysics__6CActorFv(target);
            }
            char* phys2 = *(char**)(target + 276);
            Vec3* yaxis = (Vec3*)YAxis__6CLevelFv();
            Vec3 imp;
            imp.x = yaxis->x * f28;
            imp.y = yaxis->y * f28;
            imp.z = yaxis->z * f28;
            *(float*)(phys2 + 28) += imp.x;
            *(float*)(phys2 + 32) += imp.y;
            *(float*)(phys2 + 36) += imp.z;
            *(char*)(target + 110) = 1;
            return;
        }
    }

    if (f27 == zero && f28 == zero) {
        return;
    }

    if (*(void**)(target + 276) == 0) {
        AddPhysics__6CActorFv(target);
    }
    char* phys = *(char**)(target + 276);
    *(float*)(phys + 28) = zero;
    *(float*)(phys + 32) = zero;
    *(float*)(phys + 36) = zero;

    if (f27 != zero) {
        int r3_val = *(int*)(self + 20);
        if (attacker == 0 && r3_val <= 3 && r3_val >= 0) {
            r3_val = 3;
        }

        Vec3 dir;
        switch (r3_val) {
        case 0: {
            Vec3 fwd;
            ForwardInWorld__6CActorCFv(&fwd, attacker);
            dir = fwd;
            break;
        }
        case 1: {
            Vec3 fwd;
            ForwardInWorld__6CActorCFv(&fwd, attacker);
            dir = fwd;
            if (fn_800D54B4(attacker, target + 72) == 0) {
                dir.x = -dir.x;
                dir.y = -dir.y;
                dir.z = -dir.z;
            }
            break;
        }
        case 2: {
            Vec3 diff;
            diff.x = *(float*)(target + 72) - *(float*)(attacker + 72);
            diff.y = *(float*)(target + 76) - *(float*)(attacker + 76);
            diff.z = *(float*)(target + 80) - *(float*)(attacker + 80);
            dir = diff;
            if (!NormalizeVec(dir)) {
                dir = lbl_8031D0CC;
            }
            break;
        }
        case 3: {
            Vec3 diff;
            diff.x = *(float*)(target + 72) - *(float*)r6;
            diff.y = *(float*)(target + 76) - *((float*)r6 + 1);
            diff.z = *(float*)(target + 80) - *((float*)r6 + 2);
            dir = diff;
            if (!NormalizeVec(dir)) {
                dir = lbl_8031D0CC;
            }
            break;
        }
        default: {
            dir.x = lbl_80276FB8;
            dir.y = zero;
            dir.z = zero;
            break;
        }
        }

        if (*(void**)(target + 276) == 0) {
            AddPhysics__6CActorFv(target);
        }
        char* p = *(char**)(target + 276);
        Vec3 imp;
        imp.x = dir.x * f27;
        imp.y = dir.y * f27;
        imp.z = dir.z * f27;
        *(float*)(p + 28) += imp.x;
        *(float*)(p + 32) += imp.y;
        *(float*)(p + 36) += imp.z;
    }

    if (f28 != zero) {
        if (*(void**)(target + 276) == 0) {
            AddPhysics__6CActorFv(target);
        }
        char* p = *(char**)(target + 276);
        Vec3* yaxis = (Vec3*)YAxis__6CLevelFv();
        Vec3 imp;
        imp.x = yaxis->x * f28;
        imp.y = yaxis->y * f28;
        imp.z = yaxis->z * f28;
        *(float*)(p + 28) += imp.x;
        *(float*)(p + 32) += imp.y;
        *(float*)(p + 36) += imp.z;
    }

    *(char*)(target + 110) = 1;
    if ((*(int*)(target + 52) & 8) != 0) {
        fn_80182870(target);
    }
}
}
