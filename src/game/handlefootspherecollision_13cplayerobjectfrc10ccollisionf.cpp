
struct vector3 {
    float x, y, z;
};

struct CCollision {
    char data[104];
};

struct CDamageInfo {
    char data[36];
};

extern "C" {
extern const float lbl_8027A690; // 0.0f
extern const float lbl_8027A694; // 0.5f
extern const float lbl_8027A698; // -0.001f
extern const float lbl_8027A69C; // 1e-07f
extern const float lbl_8027A6A0; // 1e+06f
extern const float lbl_8027A6A4; // 1.0f
extern const float lbl_8027A6A8; // 4.0f
extern const float lbl_8027A6AC; // 3.0f
extern const float lbl_8027A6B0; // 2.0f
extern const float lbl_802A7A20; // 0.3f
extern float lbl_8031E400;
extern float lbl_8031E3AC;
extern int lbl_8031D470[];

int SlidesOnSurface__13CPlayerObjectCFRC10CCollision(void* self, const CCollision* col);
int InGroundWalkingMode__13CPlayerObjectCFv(void* self);
void ForwardInWorld__6CActorCFv(vector3* out, void* self);
int WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(void* self, const CCollision* col);
void fn_8017C5CC(void* self, const CCollision* col, float f1);
int CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(void* self, CCollision* col);
int InFallingMode__13CPlayerObjectCFv(void* self);
void AddPhysics__6CActorFv(void* self);
void fn_80197A34(void* self);
void SetPosition__6CActorFRC7vector3(void* self, const vector3* pos);
void fn_80197548(void* self, float f1);
float x_1oversqrt__Ff(float);
void fn_8016A2E8(void* self, int, const vector3*);
void fn_80189D38(void* self);
void fn_8016AF80(void* self);
void fn_8017A918(void* self);
int fn_8017AC60(void* self, const CCollision* col);
void fn_8017AD40(void* self, const CCollision* col);
void __11CDamageInfofi(CDamageInfo* self, float amount, int type);

int HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf(char* self, const CCollision& col, float f1) {
    CCollision localCol = col;
    int r26 = 1;
    int r28 = 1;
    int slides = SlidesOnSurface__13CPlayerObjectCFRC10CCollision(self, &localCol);
    *(int*)(self + 2132) = slides;

    int* statePtr = *(int**)(self + 324);
    int state = 0;
    if (statePtr != 0) {
        state = *statePtr;
    }
    if (state == 86 || state == 87) {
        return 1;
    }

    vector3 normal = *(vector3*)((char*)&localCol + 36);
    float absY = normal.y;
    if (absY < lbl_8027A690) {
        absY = -absY;
    }

    int cond10 = 0;
    if (absY < lbl_8031E400 && slides == 0) {
        cond10 = 1;
    }

    if (cond10 != 0) {
        if (InGroundWalkingMode__13CPlayerObjectCFv(self) != 0) {
            if (*(int*)(self + 3360) != 0) {
                localCol = *(CCollision*)(self + 2248);
            } else {
                vector3 fwd;
                ForwardInWorld__6CActorCFv(&fwd, self);
                vector3 colNormal = *(vector3*)((char*)&col + 36);
                float dot = colNormal.x * fwd.x + colNormal.y * fwd.y + colNormal.z * fwd.z;
                if (dot > lbl_8027A690) {
                    if (CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, &localCol) == 0) {
                        return 0;
                    }
                } else if (WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(self, &localCol) != 0) {
                    fn_8017C5CC(self, &localCol, f1);
                    if (CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, &localCol) == 0) {
                        return 0;
                    }
                } else {
                    if (CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, &localCol) != 0) {
                        localCol = *(CCollision*)(self + 2248);
                    } else {
                        return 0;
                    }
                }
            }
        } else if (InFallingMode__13CPlayerObjectCFv(self) != 0) {
            void* sPtr = *(void**)(self + 324);
            float f16 = sPtr ? *(float*)((char*)sPtr + 16) : lbl_8027A690;
            if (f16 < lbl_8027A694 && *(float*)(self + 2140) < lbl_8027A698) {
                localCol = *(CCollision*)(self + 2248);
                r28 = 1;
                char* vtbl = *(char**)(self + 608);
                short off = *(short*)(vtbl + 608);
                void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                fn(self + off, 1);
                if (*(void**)(self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                float* phys = (float*)*(void**)(self + 276);
                phys[7] = lbl_8027A690;
                phys[8] = lbl_8027A690;
                phys[9] = lbl_8027A690;
                *(int*)(self + 3360) = r28;
            } else if (*(int*)((char*)&col + 92) >= 0) {
                if (CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, &localCol) == 0) {
                    return 0;
                }
            } else {
                return 0;
            }
        } else if (*(int*)((char*)&col + 92) >= 0) {
            if (CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, &localCol) == 0) {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        *(int*)(self + 3360) = 0;
    }

    *(CCollision*)(self + 2248) = localCol;
    CCollision* r28_col = (CCollision*)(self + 2248);

    statePtr = *(int**)(self + 324);
    int s = 0;
    if (statePtr != 0) {
        s = *statePtr;
    }
    if (s == 33 || s == 34 || s == 35) {
        fn_80197A34(self);
        vector3 pos = *(vector3*)((char*)&col + 24);
        float dy = lbl_8031E3AC;
        if (dy < lbl_8027A690) {
            dy = -dy;
        }
        pos.y += (dy + lbl_802A7A20);
        SetPosition__6CActorFRC7vector3(self, &pos);
        char* vtbl = *(char**)(self + 608);
        short off = *(short*)(vtbl + 608);
        void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
        fn(self + off, 129);
        *(int*)(self + 2220) = 0;
        // loop lbl_8031D470
        float f1_arg = 0.0f;
        for (int i = 0; i < 194; i++) {
            if (lbl_8031D470[i * 5] == 33) {
                f1_arg = *(float*)((char*)&lbl_8031D470[i * 5] + 4);
                break;
            }
        }
        fn_80197548(self, f1_arg);
        *(int*)(self + 2668) = 0;
    }

    if (*(int*)(self + 2128) == 0) {
        if (*(int*)(self + 2132) != 0) {
            localCol = *r28_col;
            *(CCollision**)(self + 2244) = r28_col;
            vector3 normal2 = *(vector3*)((char*)self + 2284);
            *(vector3*)(self + 2368) = normal2;
            vector3* pNorm = (vector3*)(self + 2368);
            float lenSq = pNorm->x * pNorm->x + pNorm->y * pNorm->y + pNorm->z * pNorm->z;
            if (lenSq >= lbl_8027A69C) {
                float inv = x_1oversqrt__Ff(lenSq);
                pNorm->x *= inv;
                pNorm->y *= inv;
                pNorm->z *= inv;
            } else {
                float scale = lbl_8027A6A0;
                float sx = pNorm->x * scale;
                float sy = pNorm->y * scale;
                float sz = pNorm->z * scale;
                float lenSq2 = sx * sx + sy * sy + sz * sz;
                if (lenSq2 >= lbl_8027A69C) {
                    float inv = x_1oversqrt__Ff(lenSq2);
                    pNorm->x = sx * inv;
                    pNorm->y = sy * inv;
                    pNorm->z = sz * inv;
                }
            }

            *(float*)(self + 2352) = lbl_8027A6A4;
            char* colObj80 = *(char**)((char*)r28_col + 80);
            if (colObj80 != 0 && *(float*)(colObj80 + 16) >= lbl_8027A690) {
                *(float*)(self + 2352) = *(float*)(colObj80 + 16);
            } else {
                char* colObj52 = *(char**)((char*)r28_col + 52);
                if (colObj52 != 0) {
                    char* phys = *(char**)(colObj52 + 276);
                    if (phys != 0) {
                        *(float*)(self + 2352) = *(float*)(phys + 20);
                    } else {
                        *(float*)(self + 2352) = lbl_8027A690;
                    }
                } else {
                    *(float*)(self + 2352) = lbl_8027A6A4;
                }
            }

            fn_8016A2E8(self, 0, (vector3*)(self + 2368));
            fn_80189D38(self);
            r26 = 0;
        } else {
            void* st = *(void**)(self + 324);
            int curSt = st ? *(int*)st : 0;
            switch (curSt) {
                case 32: {
                    char* vtbl = *(char**)(self + 608);
                    short off = *(short*)(vtbl + 608);
                    void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                    fn(self + off, 86);
                    break;
                }
                case 33:
                case 34:
                case 35:
                    fn_8016AF80(self);
                    break;
                case 11:
                case 28:
                case 29:
                case 30:
                case 37:
                case 61:
                case 84:
                case 92:
                case 98:
                case 110:
                    fn_8017A918(self);
                    break;
                case 71:
                case 73:
                case 56:
                case 85: {
                    char* vtbl = *(char**)(self + 608);
                    short off = *(short*)(vtbl + 608);
                    void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                    fn(self + off, 1);
                    break;
                }
                default:
                    break;
            }
            r26 = 0;
        }
    } else {
        if (*(int*)(self + 2132) != 0) {
            fn_80189D38(self);
        } else {
            void* st = *(void**)(self + 324);
            int curSt = st ? *(int*)st : 0;
            if (curSt == 11 || curSt == 30 || (curSt >= 33 && curSt <= 35) || curSt == 37 || curSt == 84) {
                fn_80197A34(self);
                fn_8017A918(self);
            } else if (fn_8017AC60(self, &col) != 0) {
                fn_8017AD40(self, &col);
            }
        }
    }

    if (r28 != 0) {
        *(CCollision*)(self + 2248) = localCol;
        *(CCollision**)(self + 2244) = r28_col;
        vector3 normal2 = *(vector3*)((char*)self + 2284);
        *(vector3*)(self + 2368) = normal2;
        vector3* pNorm = (vector3*)(self + 2368);
        float lenSq = pNorm->x * pNorm->x + pNorm->y * pNorm->y + pNorm->z * pNorm->z;
        if (lenSq >= lbl_8027A69C) {
            float inv = x_1oversqrt__Ff(lenSq);
            pNorm->x *= inv;
            pNorm->y *= inv;
            pNorm->z *= inv;
        } else {
            float scale = lbl_8027A6A0;
            float sx = pNorm->x * scale;
            float sy = pNorm->y * scale;
            float sz = pNorm->z * scale;
            float lenSq2 = sx * sx + sy * sy + sz * sz;
            if (lenSq2 >= lbl_8027A69C) {
                float inv = x_1oversqrt__Ff(lenSq2);
                pNorm->x = sx * inv;
                pNorm->y = sy * inv;
                pNorm->z = sz * inv;
            }
        }

        *(float*)(self + 2352) = lbl_8027A6A4;
        char* colObj80 = *(char**)((char*)r28_col + 80);
        if (colObj80 != 0 && *(float*)(colObj80 + 16) >= lbl_8027A690) {
            *(float*)(self + 2352) = *(float*)(colObj80 + 16);
        } else {
            char* colObj52 = *(char**)((char*)r28_col + 52);
            if (colObj52 != 0) {
                char* phys = *(char**)(colObj52 + 276);
                if (phys != 0) {
                    *(float*)(self + 2352) = *(float*)(phys + 20);
                } else {
                    *(float*)(self + 2352) = lbl_8027A690;
                }
            } else {
                *(float*)(self + 2352) = lbl_8027A6A4;
            }
        }

        *(int*)(self + 2124) = 1;
    }

    if (*(int*)(self + 2124) != 0) {
        float f12 = *(float*)(self + 644);
        if (f12 > lbl_8027A690 && (*(int*)(self + 64) & 8192) == 0 && *(float*)(self + 14448) < *(float*)(self + 812)) {
            if (f12 >= lbl_8027A6A4) {
                float dmg = lbl_8027A6A4;
                if (f12 >= lbl_8027A6A8) {
                    dmg = lbl_8027A6A8;
                } else if (f12 >= lbl_8027A6AC) {
                    dmg = lbl_8027A6AC;
                } else if (f12 >= lbl_8027A6B0) {
                    dmg = lbl_8027A6B0;
                }
                CDamageInfo dinfo;
                __11CDamageInfofi(&dinfo, dmg, 1);
                char* vtbl = *(char**)(self + 608);
                short off = *(short*)(vtbl + 472);
                void (*fn)(void*, CDamageInfo*, int) = *(void (**)(void*, CDamageInfo*, int))(vtbl + 476);
                fn(self + off, &dinfo, 1);
            }
        }
    }

    return r26;
}
}
