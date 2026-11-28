struct vector3 {
    float x, y, z;
};

struct CCollision {
    char data[104];
};

struct CCollisionResponse {
    int data[7];
};

extern "C" {
extern const float lbl_8027A500; // 0.0f
extern const float lbl_8027A504; // 1.0f
extern const float lbl_8027A508; // 0.05f
extern const float lbl_8027A50C; // 0.8f
extern vector3 lbl_80309FDC;

unsigned int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_8017A820(void*, int);
void BackwardInWorld__6CActorCFv(vector3* out, void* self);
float x_sqrt__Ff(float);
void AddPhysics__6CActorFv(void*);
void FaceNormal__10CCollisionCFv(vector3* out, const CCollision* col);
int fn_80197078(void*, const vector3*);
int fn_8017DA74(void*, const CCollision*, void*);
void HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(void*, void*, const CCollision*, CCollisionResponse*);
void fn_8011A9FC(vector3* out, const CCollision* col);
void fn_80176224(void*, void*, const CCollision*, CCollisionResponse*);
int fn_80178C30(void*, const CCollision*);
int fn_80176FF4(void*, const CCollision*);
int fn_80174CA4(void*, void*, const CCollision*);

void fn_801766C0(char* self, char* actor2, CCollision* col, CCollisionResponse* resp) {
    *(int*)(self + 3004) += 1;
    int r25 = 1;
    int r28 = 0;

    int cond_self = 0;
    int s1 = (*(unsigned int*)(self + 64) & 128) != 0;
    if (s1 && *(unsigned char*)(self + 46) != 0 && *(void**)(self + 164) != 0) {
        cond_self = 1;
    }
    if (cond_self) {
        int cond_other = 0;
        int o1 = (*(unsigned int*)(actor2 + 64) & 128) != 0;
        if (o1 && *(unsigned char*)(actor2 + 46) != 0 && *(void**)(actor2 + 164) != 0) {
            cond_other = 1;
        }
        if (cond_other) {
            int c_and1 = (*(unsigned int*)(actor2 + 52) & *(unsigned int*)(self + 540)) != 0;
            if (c_and1) {
                int c_or1 = (*(unsigned int*)(self + 52) & (*(unsigned int*)(actor2 + 544) | *(unsigned int*)(actor2 + 548))) != 0;
                if (!c_or1) {
                    int c_or2 = (*(unsigned int*)(actor2 + 52) & (*(unsigned int*)(self + 544) | *(unsigned int*)(self + 548))) != 0;
                    if (!c_or2) {
                        int cb_cond = 1;
                        int s_cb_flag = (*(unsigned int*)(self + 68) & 2) != 0;
                        if (s_cb_flag) {
                            typedef int (*Callback)(void*, void*);
                            char* vt = *(char**)(self + 608);
                            short off = *(short*)(vt + 240);
                            Callback cb = *(Callback*)(vt + 244);
                            if (cb(self + off, actor2) == 0) cb_cond = 0;
                        }
                        if (cb_cond) {
                            int o_cb_flag = (*(unsigned int*)(actor2 + 68) & 2) != 0;
                            if (o_cb_flag) {
                                typedef int (*Callback)(void*, void*);
                                char* vt = *(char**)(actor2 + 608);
                                short off = *(short*)(vt + 240);
                                Callback cb = *(Callback*)(vt + 244);
                                if (cb(actor2 + off, self) != 0) r28 = 1;
                            } else {
                                r28 = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    if (r28 != 0) {
        *(int*)(self + 3008) += 1;
    }

    *(float*)(self + 14460) = lbl_8027A500;
    int r24 = 0;
    r28 = *(int*)((char*)col + 96);
    char** pArr = *(char***)(*(char**)(self + 164) + 12);
    char* elem = pArr[r28];
    if (elem[49] != 0) {
        int cond_other2 = 0;
        int o1 = (*(unsigned int*)(actor2 + 64) & 128) != 0;
        if (o1 && *(unsigned char*)(actor2 + 46) != 0 && *(void**)(actor2 + 164) != 0) {
            cond_other2 = 1;
        }
        if (cond_other2) {
            int cond_self2 = 0;
            int s1 = (*(unsigned int*)(self + 64) & 128) != 0;
            if (s1 && *(unsigned char*)(self + 46) != 0 && *(void**)(self + 164) != 0) {
                cond_self2 = 1;
            }
            if (cond_self2) {
                int c_and1 = (*(unsigned int*)(self + 52) & *(unsigned int*)(actor2 + 540)) != 0;
                if (c_and1) {
                    int c_or1 = (*(unsigned int*)(actor2 + 52) & (*(unsigned int*)(self + 544) | *(unsigned int*)(self + 548))) != 0;
                    if (!c_or1) {
                        int c_or2 = (*(unsigned int*)(self + 52) & (*(unsigned int*)(actor2 + 544) | *(unsigned int*)(actor2 + 548))) != 0;
                        if (!c_or2) {
                            int cb_cond = 1;
                            int o_cb_flag = (*(unsigned int*)(actor2 + 68) & 2) != 0;
                            if (o_cb_flag) {
                                typedef int (*Callback)(void*, void*);
                                char* vt = *(char**)(actor2 + 608);
                                short off = *(short*)(vt + 240);
                                Callback cb = *(Callback*)(vt + 244);
                                if (cb(actor2 + off, self) == 0) cb_cond = 0;
                            }
                            if (cb_cond) {
                                int s_cb_flag = (*(unsigned int*)(self + 68) & 2) != 0;
                                if (s_cb_flag) {
                                    typedef int (*Callback)(void*, void*);
                                    char* vt = *(char**)(self + 608);
                                    short off = *(short*)(vt + 240);
                                    Callback cb = *(Callback*)(vt + 244);
                                    if (cb(self + off, actor2) != 0) r24 = 1;
                                } else {
                                    r24 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) {
        char* cam = *(char**)(self + 88);
        char* p940 = *(char**)(cam + 940);
        char* vtbl = *(char**)(p940 + 608);
        short off = *(short*)(vtbl + 800);
        void (*fn)(void*, void*, void*) = *(void (**)(void*, void*, void*))(vtbl + 804);
        fn(p940 + off, self, actor2);
    }

    char* cam = *(char**)(self + 88);
    if (*(int*)(self + 2820) != *(int*)(cam + 392)) {
        *(float*)(self + 2816) = lbl_8027A500;
        *(float*)(self + 2812) = lbl_8027A504;
        *(int*)(self + 2820) = *(int*)(cam + 392);
    }
    *(float*)(self + 2824) = lbl_8027A508;

    void* sPtr = *(void**)(self + 324);
    int st = 0;
    if (sPtr != 0) {
        st = *(int*)sPtr;
    }
    if (st == 38 && actor2 != *(char**)(self + 14340)) {
        int r9 = (*(int*)(actor2 + 52) & 512) != 0;
        if (!r9) {
            fn_8017A820(self, 1);
            vector3 bwd;
            BackwardInWorld__6CActorCFv(&bwd, self);
            float len = x_sqrt__Ff(bwd.x * bwd.x + bwd.y * bwd.y + bwd.z * bwd.z);
            float inv;
            if (len <= lbl_8027A500) {
                inv = lbl_8027A500;
            } else {
                inv = lbl_8027A504 / len;
            }
            bwd.x *= inv;
            bwd.y *= inv;
            bwd.z *= inv;
            if (*(void**)(self + 276) == 0) {
                AddPhysics__6CActorFv(self);
            }
            float* phys = (float*)*(void**)(self + 276);
            phys[7] = bwd.x;
            phys[8] = bwd.y;
            phys[9] = bwd.z;
            return;
        }
    }

    vector3 normal;
    FaceNormal__10CCollisionCFv(&normal, col);
    if (fn_80197078(self, &normal) != 0) {
        char** pArr2 = *(char***)(*(char**)(self + 164) + 12);
        char* elem2 = pArr2[*(int*)((char*)col + 96)];
        if (elem2[49] != 0) {
            *(int*)(self + 2456) = 1;
        }
        if (fn_8017DA74(self, col, actor2) != 0) {
            return;
        }
    }

    HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(self, actor2, col, resp);

    if (r24 != 0) {
        vector3 v1;
        fn_8011A9FC(&v1, col);
        vector3* colNorm = (vector3*)((char*)col + 36);
        float dot = v1.x * colNorm->x + v1.y * colNorm->y + v1.z * colNorm->z;
        resp->data[6] = 1;
        vector3 scaledNorm;
        scaledNorm.x = colNorm->x * dot;
        scaledNorm.y = colNorm->y * dot;
        scaledNorm.z = colNorm->z * dot;
        v1.x -= scaledNorm.x;
        v1.y -= scaledNorm.y;
        v1.z -= scaledNorm.z;
        resp->data[3] = *(int*)&v1.x;
        resp->data[4] = *(int*)&v1.y;
        resp->data[5] = *(int*)&v1.z;
        resp->data[0] = 1;
    }

    if (r28 == 8) {
        fn_80176224(self, actor2, col, resp);
        return;
    }

    if (r28 >= 0 && r24 != 0) {
        if (r28 == 7) {
            *(int*)(self + 2468) = 1;
            if (fn_80178C30(self, col) != 0) {
                r25 = 0;
            }
        }
        if (r28 == 0) {
            if (*(int*)(self + 2896) == 0) {
                *(CCollision*)(self + 2900) = *col;
            } else {
                vector3 n1, n2;
                FaceNormal__10CCollisionCFv(&n1, col);
                FaceNormal__10CCollisionCFv(&n2, (CCollision*)(self + 2900));
                if (n1.y < n2.y) {
                    *(CCollision*)(self + 2900) = *col;
                }
            }
            *(int*)(self + 2896) += 1;
            r25 = 1;
        } else if (r28 == 3) {
            vector3* colNorm = (vector3*)((char*)col + 36);
            float dot = lbl_80309FDC.x * colNorm->x + lbl_80309FDC.y * colNorm->y + lbl_80309FDC.z * colNorm->z;
            if (dot > lbl_8027A50C) {
                goto check_cliff;
            }
        } else {
            void* stPtr = *(void**)(self + 324);
            int curSt = 0;
            if (stPtr != 0) {
                curSt = *(int*)stPtr;
            }
            if (curSt != 41 && fn_80176FF4(self, col) != 0) {
                char* vtbl = *(char**)(self + 608);
                short off = *(short*)(vtbl + 608);
                void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                fn(self + off, 98);
            }
        }
    } else if (r28 == 3) {
check_cliff:
        if (*(int*)((char*)col + 92) >= 0) {
            void* stPtr = *(void**)(self + 324);
            int curSt = 0;
            if (stPtr != 0) {
                curSt = *(int*)stPtr;
            }
            if (curSt != 38 && curSt != 39 && curSt != 40 && curSt != 41) {
                if (fn_80174CA4(self, actor2, col) != 0) {
                    r25 = 0;
                }
            }
        }
    }

    int final_r9 = 0;
    if (resp->data[0] != 0 && r25 != 0) {
        final_r9 = 1;
    }
    resp->data[0] = final_r9;
}
}
