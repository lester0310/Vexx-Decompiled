
struct Vector3F {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A6E8;
extern const float lbl_8027A6EC;
extern const float lbl_8031E404;
extern const Vector3F m_ZeroVector__6CActor;

int InFallingMode__13CPlayerObjectCFv(void*);
float x_sqrt__Ff(float);
void FaceNormal__10CCollisionCFv(Vector3F*, const void*);
int fn_8017C96C(void*, const void*);
int fn_80199054(void*, const void*);
int fn_80179810(void*, const void*, float*);

int fn_8017CC58(char* self, char* coll, char* other) {
    char* mat = *(char**)(coll + 52);
    unsigned int mflags = *(unsigned int*)(mat + 52);
    int cond1 = (mflags & 2) != 0;
    if (!cond1) {
        int cond2 = (mflags & 256) != 0;
        if (!cond2) {
            return 0;
        }
    }

    Vector3F v = *(Vector3F*)(self + 2136);
    float f31 = lbl_8027A6E8;
    int r25 = 1;
    char* mesh = *(char**)(coll + 0);
    if (mesh != 0) {
        r25 = ((*(unsigned char*)(mesh + 25) & 32) == 0);
    }

    int r26 = 0;
    int o_cond = (*(unsigned int*)(other + 52) & 32) != 0;
    if (o_cond || *(int*)(other + 2124) != 0) {
        r26 = 1;
    } else if (InFallingMode__13CPlayerObjectCFv(self)) {
        char* p144 = *(char**)(self + 324);
        float f13 = (p144 != 0) ? *(float*)(p144 + 16) : f31;
        if (f13 > *(float*)(self + 748)) {
            r26 = 1;
        }
    }

    if (!r26) {
        int st_cond = 0;
        if (*(float*)(self + 1444) != f31) {
            st_cond = 1;
        } else if (*(float*)(self + 1448) != f31) {
            st_cond = 1;
        }
        if (st_cond) {
            r26 = 1;
        } else if (x_sqrt__Ff(v.x * v.x + v.y * v.y + v.z * v.z) < *(float*)(self + 756)) {
            r26 = 1;
        } else {
            int d30_cond = (*(void**)(self + 3376) != 0);
            if (d30_cond) {
                r26 = 1;
            } else {
                char* floor = *(char**)(self + 276);
                const Vector3F* fvec = floor ? (const Vector3F*)(floor + 28) : &m_ZeroVector__6CActor;
                float fy = fvec->y;
                if (fy < f31) fy = -fy;
                if (fy > *(float*)(self + 760)) {
                    r26 = 1;
                } else {
                    Vector3F fnorm;
                    FaceNormal__10CCollisionCFv(&fnorm, coll);
                    float ny = fnorm.y;
                    if (ny < f31) ny = -ny;
                    if (ny < lbl_8031E404) {
                        r26 = 1;
                    } else {
                        int r27 = 0;
                        int cond_other = 0;
                        int co1 = (*(unsigned int*)(other + 64) & 128) != 0;
                        if (co1 && *(unsigned char*)(other + 46) != 0) {
                            if (*(void**)(other + 164) != 0) {
                                cond_other = 1;
                            }
                        }
                        if (cond_other) {
                            int cond_self = 0;
                            int cs1 = (*(unsigned int*)(self + 64) & 128) != 0;
                            if (cs1 && *(unsigned char*)(self + 46) != 0) {
                                if (*(void**)(self + 164) != 0) {
                                    cond_self = 1;
                                }
                            }
                            if (cond_self) {
                                int c_and1 = (*(unsigned int*)(self + 52) & *(unsigned int*)(other + 540)) != 0;
                                if (c_and1) {
                                    int c_or1 = (*(unsigned int*)(other + 52) & (*(unsigned int*)(self + 544) | *(unsigned int*)(self + 548))) != 0;
                                    if (!c_or1) {
                                        int c_or2 = (*(unsigned int*)(self + 52) & (*(unsigned int*)(other + 544) | *(unsigned int*)(other + 548))) != 0;
                                        if (!c_or2) {
                                            int cb_cond = 1;
                                            int o_cb_flag = (*(unsigned int*)(other + 68) & 2) != 0;
                                            if (o_cb_flag) {
                                                typedef int (*Callback)(void*, void*);
                                                char* vt = *(char**)(other + 608);
                                                short off = *(short*)(vt + 240);
                                                Callback cb = *(Callback*)(vt + 244);
                                                if (cb(other + off, self) == 0) cb_cond = 0;
                                            }
                                            if (cb_cond) {
                                                int s_cb_flag = (*(unsigned int*)(self + 68) & 2) != 0;
                                                if (s_cb_flag) {
                                                    typedef int (*Callback)(void*, void*);
                                                    char* vt = *(char**)(self + 608);
                                                    short off = *(short*)(vt + 240);
                                                    Callback cb = *(Callback*)(vt + 244);
                                                    if (cb(self + off, other) == 0) cb_cond = 0;
                                                }
                                                if (cb_cond) {
                                                    r27 = 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (!r27) {
                            r26 = 1;
                        } else if (*(unsigned int*)(self + 2464) > 9) {
                            if (!r25) {
                                r26 = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    if (r26) {
        return 0;
    }

    if (!fn_8017C96C(self, coll)) {
        return 0;
    }

    if (fn_80199054(self, coll)) {
        return 0;
    }

    Vector3F slide = *(Vector3F*)(coll + 36);
    Vector3F* vec5c0 = (Vector3F*)(self + 1472);
    float dot1 = slide.x * vec5c0->x + slide.y * vec5c0->y + slide.z * vec5c0->z;
    if (dot1 > lbl_8027A6E8) {
        return 0;
    }

    float dot2 = slide.x * v.x + slide.y * v.y + slide.z * v.z;
    if (dot2 >= lbl_8027A6E8) {
        return 0;
    }

    float arg5 = *(float*)(self + 752) * lbl_8027A6EC;
    if (fn_80179810(self, coll, &arg5)) {
        return 1;
    }
    return 0;
}
}
