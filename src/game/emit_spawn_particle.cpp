typedef float ps_pair __attribute__((mode(PS)));

class CActor;
class CParticle;
class CEmit;
struct CParticleSystem;
struct matrix4;
struct vector3;

template <class T>
class safe_ptr {
public:
    unsigned int words[3];
};

struct CSpawnParticleVars {
    unsigned int unk00;
    unsigned int unk04;
    safe_ptr<CActor> actor; // +8
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;     // +28
};

struct matrix4 {
    union {
        float m[4][4];
        ps_pair ps[8];
    };
    void RotateX(float rad);
    void RotateY(float rad);
    void SetTranslation(const vector3&);
    inline matrix4() {}
    inline matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3,
                   ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
};

struct vector3 {
    float X, Y, Z;
    vector3() {}
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3(const vector3& v) : X(v.X), Y(v.Y), Z(v.Z) {}
    inline void Set(float x, float y, float z) { X = x; Y = y; Z = z; }
    float SquaredLength() const { return X*X + Y*Y + Z*Z; }
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.X-b.X, a.Y-b.Y, a.Z-b.Z); }
struct CParticleSystem { unsigned char pad00[0xA90]; matrix4 unkA90; };

struct CEmitShapeData { unsigned int unk00; float unk04, unk08, unk0C; unsigned int unk10; float unk14, unk18, unk1C, unk20; unsigned char pad24[0x18]; unsigned int unk3C, unk40; unsigned char pad44[0x08]; unsigned int unk4C, unk50, unk54; };

struct CEmitDef {
    unsigned char pad00[0x14];
    float unk14, unk18;
    unsigned char pad1C[0x14];
    float unk30;                // 0x30 (48)
    unsigned char pad34[0x08];
    void* unk3C;                // 0x3C (60) CEffect*
    vector3 unk40;
    unsigned char pad4C[0x2c];
    matrix4 unk78;              // 0x78 (120)
    unsigned int unkB8;
};

class CParticle {
public:
    unsigned char pad00[0x08];
    unsigned int flags;         // 0x08
    unsigned char pad0C[0x3C];
    CParticleSystem* unk48;     // 0x48 (72)
    unsigned char pad4C[0x2C];
    matrix4 unk78;
    unsigned char padB8[0x04];
    unsigned int unkBC;         // 0xBC (188)
    unsigned char padC0[0x104]; // -> _vptr at 0x1C4 (452)

    inline int HasFlag(unsigned int mask) const {
        return (flags & mask) ? 1 : 0;
    }

    virtual void v01();
    virtual void v02();
    virtual void SetPause(int);         // slot 3 -> offset 24 (0x18)
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual unsigned int GetCount();    // slot 16 -> offset 128 (0x80)
};

class CEmit : public CParticle {
public:
    unsigned char pad1C8[0x20];
    CEmitDef* unk1E8;           // 0x1E8 (488)
    unsigned char pad1EC[0x0C];
    unsigned int unk1F8;        // 0x1F8 (504)
    unsigned int unk1FC;        // 0x1FC (508)
    unsigned char pad200[0x0c];
    CEmitShapeData* unk20C;
};

float x_frand(float, float);

extern "C" {
    extern CSpawnParticleVars lbl_803081FC;
    extern int lbl_8030821C;
    void fn_8008DC94();
    void __t8safe_ptr1Z6CActor(safe_ptr<CActor>*);
    void fn_80226AA8(CSpawnParticleVars*);
    void fn_80152B44(void (*)(void));
    int fn_80234880(CEmitDef*, unsigned int);
    CParticle* Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
        void*, CParticleSystem*, float, int, const matrix4&, CParticle*, unsigned int, const CSpawnParticleVars*);
    int EmitOne__5CEmitFfiR7matrix4(CEmit*, float, int, const matrix4&);
}

static inline matrix4 MulAffinePS(const matrix4& a, const matrix4& b) {
    ps_pair a0_xy = a.ps[0], a0_zw = a.ps[1];
    ps_pair a1_xy = a.ps[2], a1_zw = a.ps[3];
    ps_pair a2_xy = a.ps[4], a2_zw = a.ps[5];
    ps_pair a3_xy = a.ps[6], a3_zw = a.ps[7];

    ps_pair b0_xy = b.ps[0], b0_zw = b.ps[1];
    ps_pair b1_xy = b.ps[2], b1_zw = b.ps[3];
    ps_pair b2_xy = b.ps[4], b2_zw = b.ps[5];
    ps_pair b3_xy = b.ps[6], b3_zw = b.ps[7];

    ps_pair r0_xy = __builtin_ps_madds0(a2_xy, b0_zw, __builtin_ps_madds1(a1_xy, b0_xy, __builtin_ps_muls0(a0_xy, b0_xy)));
    ps_pair r0_zw = __builtin_ps_madds0(a2_zw, b0_zw, __builtin_ps_madds1(a1_zw, b0_xy, __builtin_ps_muls0(a0_zw, b0_xy)));
    ps_pair r1_xy = __builtin_ps_madds0(a2_xy, b1_zw, __builtin_ps_madds1(a1_xy, b1_xy, __builtin_ps_muls0(a0_xy, b1_xy)));
    ps_pair r1_zw = __builtin_ps_madds0(a2_zw, b1_zw, __builtin_ps_madds1(a1_zw, b1_xy, __builtin_ps_muls0(a0_zw, b1_xy)));
    ps_pair r2_xy = __builtin_ps_madds0(a2_xy, b2_zw, __builtin_ps_madds1(a1_xy, b2_xy, __builtin_ps_muls0(a0_xy, b2_xy)));
    ps_pair r2_zw = __builtin_ps_madds0(a2_zw, b2_zw, __builtin_ps_madds1(a1_zw, b2_xy, __builtin_ps_muls0(a0_zw, b2_xy)));
    ps_pair r3_xy = __builtin_ps_madds0(a2_xy, b3_zw, __builtin_ps_madds1(a1_xy, b3_xy, __builtin_ps_madds0(a0_xy, b3_xy, a3_xy)));
    ps_pair r3_zw = __builtin_ps_madds0(a2_zw, b3_zw, __builtin_ps_madds1(a1_zw, b3_xy, __builtin_ps_madds0(a0_zw, b3_xy, a3_zw)));

    return matrix4(r0_xy, r0_zw, r1_xy, r1_zw, r2_xy, r2_zw, r3_xy, r3_zw);
}

int EmitOne__5CEmitFfiR7matrix4(CEmit* self, float time, int useMat, const matrix4& mat) {
    if (lbl_8030821C == 0) {
        CSpawnParticleVars* v = &lbl_803081FC;
        __t8safe_ptr1Z6CActor(&v->actor);
        fn_80226AA8(v);
        lbl_8030821C = 1;
        fn_80152B44(fn_8008DC94);
    }

    if (self->unk1E8->unk30 > 0.0f) {
        if (x_frand(0.0f, 1.0f) > self->unk1E8->unk30) {
            return 1;
        }
    }

    matrix4 spawnMat;
    int hasMat = 0;
    if (fn_80234880(self->unk1E8, 0x10) != 0) {
        if (useMat != 0) {
            spawnMat = MulAffinePS(self->unk1E8->unk78, mat);
        } else {
            spawnMat = self->unk1E8->unk78;
        }
        hasMat = 1;
    } else if (useMat != 0) {
        spawnMat = mat;
        hasMat = 1;
    }

    lbl_803081FC.unk1C = self->unkBC;
    CParticle* p = Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
        self->unk1E8->unk3C, self->unk48, time, hasMat, spawnMat, self, self->GetCount(), &lbl_803081FC);
    if (p == 0) {
        return 0;
    }

    p->flags |= 4;
    if (self->HasFlag(0x00010000)) {
        if (p->HasFlag(1)) {
            ((CEmit*)p)->SetPause(1);
        } else {
            p->SetPause(1);
        }
    }

    self->unk1FC++;
    self->unk1F8 = self->GetCount() + 1;
    return 1;
}


extern "C" int CameraDistanceAcceptable__5CEmitFv(CEmit* self) {
    const matrix4& mA = self->unk48->unkA90;
    const matrix4& mB = self->unk78;
    float minDistSq = self->unk1E8->unk14;
    float maxDistSq = self->unk1E8->unk18;
    float ax = mA.m[3][0], ay = mA.m[3][1], az = mA.m[3][2];
    float bx = mB.m[3][0], by = mB.m[3][1], bz = mB.m[3][2];
    float distSq = (vector3(ax, ay, az) - vector3(bx, by, bz)).SquaredLength();
    if (distSq < minDistSq) return 0;
    if (self->unk1E8->unk18 != -1.0f && maxDistSq < distSq) return 0;
    return 1;
}

extern "C" { void x_sincos__FfRfRf(float, float&, float&); matrix4 fn_802213BC(const matrix4&, const matrix4&); }
int x_rand(void); int x_rand2(int,int); float x_sqrt(float); float x_atan2(float,float);
inline void matrix4::RotateX(float rad) {
    if (rad != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(rad, s, c);
        matrix4 rot;
        rot.m[0][1] = rot.m[0][2] = rot.m[0][3] =
        rot.m[1][0] = rot.m[1][3] =
        rot.m[2][0] = rot.m[2][3] =
        rot.m[3][0] = rot.m[3][1] = rot.m[3][2] = 0.0f;
        rot.m[0][0] = rot.m[3][3] = 1.0f;
        rot.m[1][1] = c;
        rot.m[2][1] = -s;
        rot.m[1][2] = s;
        rot.m[2][2] = c;
        *this = fn_802213BC(rot, *this);
    }
}

inline void matrix4::RotateY(float rad) {
    if (rad != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(rad, s, c);
        matrix4 rot;
        rot.m[0][1] = rot.m[0][3] = rot.m[1][0] = rot.m[1][2] = rot.m[1][3] =
        rot.m[2][1] = rot.m[2][3] = rot.m[3][0] = rot.m[3][1] = rot.m[3][2] = 0.0f;
        rot.m[1][1] = rot.m[3][3] = 1.0f;
        rot.m[0][0] = c;
        rot.m[2][0] = s;
        rot.m[0][2] = -s;
        rot.m[2][2] = c;
        *this = fn_802213BC(rot, *this);
    }
}


inline void matrix4::SetTranslation(const vector3& T) { m[3][0]=T.X; m[3][1]=T.Y; m[3][2]=T.Z; }
extern "C" void ShapeLine__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float x;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    int isRandom = fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;

    if (numPts == 0) {
        x = x_frand(0.0f, 1.0f) * def->unk40.X;
    } else {
        if (count == 0) {
            data->unk04 = def->unk40.X;
            if (numPts > 1) {
                data->unk04 /= (float)(numPts - 1);
            }
            data->unk54 = 0;
            data->unk18 = 0.0f;
        }
        if (isRandom != 0) {
            x = data->unk04 * (float)(x_rand() % numPts);
        } else {
            if (data->unk54 >= numPts) {
                data->unk54 = 0;
                data->unk18 = 0.0f;
            }
            x = data->unk18;
            data->unk54++;
            data->unk18 += data->unk04;
        }
    }
    mat->SetTranslation(vector3(x, 0.0f, 0.0f));
}

extern "C" void ShapeRect__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float x, z;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    int isRandom = fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector3& size = def->unk40;

    if (numPts == 0) {
        x = x_frand(-0.5f, 0.5f) * size.X;
        z = x_frand(-0.5f, 0.5f) * size.Z;
    } else {
        if (count == 0) {
            data->unk04 = x_sqrt((size.X * size.Z) / (float)numPts);
            data->unk3C = 0;
            data->unk4C = 0;
            data->unk40 = (unsigned int)(size.X / data->unk04);
            data->unk50 = (unsigned int)(size.Z / data->unk04);
            data->unk18 = -(size.X * 0.5f);
            data->unk1C = -(size.Z * 0.5f);
            float stepX = size.X;
            if (data->unk40 != 1) {
                stepX /= (float)(data->unk40 - 1);
            }
            data->unk08 = stepX;
            float stepZ = size.Z;
            if (data->unk50 != 1) {
                stepZ /= (float)(data->unk50 - 1);
            }
            data->unk0C = stepZ;
            data->unk54 = 0;
        }
        if (isRandom != 0) {
            x = data->unk18 + data->unk08 * (float)(x_rand() % data->unk40);
            z = data->unk1C + data->unk0C * (float)(x_rand() % data->unk40);
        } else {
            if (data->unk54 >= numPts) {
                data->unk54 = 0;
                data->unk3C = 0;
                data->unk4C = 0;
                data->unk18 = -(size.X * 0.5f);
                data->unk1C = -(size.Z * 0.5f);
            }
            x = data->unk18;
            z = data->unk1C;
            data->unk3C++;
            data->unk54++;
            if (data->unk3C < data->unk40) {
                data->unk18 += data->unk08;
            } else {
                data->unk3C = 0;
                data->unk18 = -(size.X * 0.5f);
                data->unk4C++;
                if (data->unk4C < data->unk50) {
                    data->unk1C += data->unk0C;
                }
            }
        }
    }
    mat->SetTranslation(vector3(x, 0.0f, z));
}


int x_rand2(int, int);
float x_atan2(float, float);
extern "C" void ShapeRectEdge__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeRectEdge__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float x, z;
    vector3 pos;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    int isRandom = fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector3& size = def->unk40;

    if (numPts == 0) {
        int side = x_rand2(0, 1);
        if (size.X > x_frand(0.0f, size.X + size.Z)) {
            x = x_frand(-0.5f, 0.5f) * size.X;
            z = size.Z * 0.5f;
            if (side == 0) {
                z = -z;
            }
        } else {
            x = size.X * 0.5f;
            if (side == 0) {
                x = -x;
            }
            z = x_frand(-0.5f, 0.5f) * size.Z;
        }
    } else {
        if (count == 0) {
            data->unk20 = (size.X + size.Z) * 2.0f;
            data->unk04 = data->unk20 / (float)numPts;
            data->unk14 = 0.0f;
            data->unk18 = -(size.X * 0.5f);
            data->unk1C = -(size.Z * 0.5f);
            data->unk54 = 0;
        }
        if (isRandom != 0) {
            data->unk14 = (float)(x_rand() % numPts) * data->unk04;
        } else if (data->unk54 >= numPts) {
            data->unk54 = 0;
            data->unk14 = 0.0f;
        }
        if (data->unk14 < size.X) {
            x = data->unk14;
            z = 0.0f;
        } else if (data->unk14 < size.X + size.Z) {
            x = size.X;
            z = data->unk14 - size.X;
        } else if (data->unk14 < size.X + size.Z + size.X) {
            x = (size.X + size.Z + size.X) - data->unk14;
            z = size.Z;
        } else {
            z = data->unk20 - data->unk14;
            x = 0.0f;
        }
        float nextT = data->unk14 + data->unk04;
        data->unk54++;
        data->unk14 = nextT;
        z += data->unk1C;
        x += data->unk18;
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        float yaw = x_atan2(x - size.X * 0.5f, z - size.Z * 0.5f);
        mat->RotateX(1.5707964f);
        mat->RotateY(yaw);
    }
    pos.Set(x, 0.0f, z);
    mat->SetTranslation(pos);
}

