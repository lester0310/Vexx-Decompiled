struct vector3 {
    float X, Y, Z;
    inline void Set(float x,float y,float z) { X=x; Y=y; Z=z; }
    vector3() {}
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3(const vector3& v) : X(v.X), Y(v.Y), Z(v.Z) {}
};

struct matrix4;
extern "C" {
    void x_sincos__FfRfRf(float, float&, float&);
    matrix4 fn_802213BC(const matrix4&, const matrix4&);
}

struct matrix4 {
    float M[4][4];
inline void RotateX(float rad) {
    if (rad != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(rad, s, c);
        matrix4 rot;
        rot.M[0][1] = rot.M[0][2] = rot.M[0][3] =
        rot.M[1][0] = rot.M[1][3] =
        rot.M[2][0] = rot.M[2][3] =
        rot.M[3][0] = rot.M[3][1] = rot.M[3][2] = 0.0f;
        rot.M[0][0] = rot.M[3][3] = 1.0f;
        rot.M[1][1] = c;
        rot.M[2][1] = -s;
        rot.M[1][2] = s;
        rot.M[2][2] = c;
        *this = fn_802213BC(rot, *this);
    }
}



    inline void RotateY(float rad) {
        if (rad != 0.0f) {
            float s, c;
            x_sincos__FfRfRf(rad, s, c);
            matrix4 rot;
            rot.M[0][1] = rot.M[0][3] = rot.M[1][0] = rot.M[1][2] = rot.M[1][3] =
            rot.M[2][1] = rot.M[2][3] = rot.M[3][0] = rot.M[3][1] = rot.M[3][2] = 0.0f;
            rot.M[1][1] = rot.M[3][3] = 1.0f;
            rot.M[0][0] = c;
            rot.M[2][0] = s;
            rot.M[0][2] = -s;
            rot.M[2][2] = c;
            *this = fn_802213BC(rot, *this);
        }
    }

    inline void RotateZ(float rad) {
        if (rad != 0.0f) {
            float s, c;
            x_sincos__FfRfRf(rad, s, c);
            matrix4 rot;
            rot.M[0][2] = rot.M[0][3] =
            rot.M[1][2] = rot.M[1][3] =
            rot.M[2][0] = rot.M[2][1] = rot.M[2][3] =
            rot.M[3][0] = rot.M[3][1] = rot.M[3][2] = 0.0f;
            rot.M[2][2] = rot.M[3][3] = 1.0f;
            rot.M[0][0] = c;
            rot.M[1][0] = -s;
            rot.M[0][1] = s;
            rot.M[1][1] = c;
            *this = fn_802213BC(rot, *this);
        }
    }

    inline void SetTranslation(const vector3& T) {
        M[3][0] = T.X;
        M[3][1] = T.Y;
        M[3][2] = T.Z;
    }
};

struct vector4 { float X,Y,Z,W; };
struct CEmitDef {
    unsigned int unk00;
    unsigned int unk04;         // 0x04 (shape type; 12 = solid cylinder)
    unsigned char pad08[0x38];
    vector4 unk40;              // 0x40 (64)
    unsigned char pad50[0x68];
    unsigned int unkB8;         // 0xB8 (184)
};

struct CEmitShapeData {
    unsigned int unk00;
    float unk04;                // 0x04
    float unk08;                // 0x08
    float unk0C;                // 0x0C
    float unk10;                // 0x10
    float unk14;                // 0x14
    float unk18;                // 0x18
    float unk1C;                // 0x1C
    float unk20;                // 0x20 (32)
    float unk24;                // 0x24 (36)
    float unk28;                // 0x28 (40)
    float unk2C;                // 0x2C (44)
    unsigned int unk30;         // 0x30 (48)
    unsigned int unk34;         // 0x34 (52)
    unsigned char pad38[0x04];
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;         // 0x44 (68)
    unsigned int unk48;         // 0x48 (72)
    unsigned int unk4C;         // 0x4C (76)
    unsigned int unk50;         // 0x50 (80)
    unsigned int unk54;         // 0x54 (84)
    unsigned int unk58;         // 0x58 (88)
    unsigned int unk5C;         // 0x5C (92)
    unsigned int unk60;         // 0x60 (96)
};

class CParticle {
public:
    unsigned char pad00[0x1C4];
    virtual void v01();
    virtual void v02();
    virtual void v03();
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
    virtual unsigned int GetCount();
};

class CEmit : public CParticle {
public:
    unsigned char pad1C8[0x20];
    CEmitDef* unk1E8;           // 0x1E8 (488)
    unsigned char pad1EC[0x20];
    CEmitShapeData* unk20C;     // 0x20C (524)
};

static inline float x_abs(float v) { return (v < 0.0f) ? -v : v; }

float x_frand(float, float);
int x_rand(void);
float x_sqrt(float);
float x_pow(float, float);

extern "C" {
    int fn_80234880(CEmitDef*, unsigned int);
    void ShapeCircle__5CEmitFR7matrix4(CEmit*, matrix4*);
    void ShapeCylinder__5CEmitFR7matrix4(CEmit*, matrix4*);
}


int x_rand2(int,int); float x_atan2(float,float); extern "C" { void ShapeEnagon__5CEmitFR7matrix4(CEmit*,matrix4*); void ShapeBox__5CEmitFR7matrix4(CEmit*,matrix4*); }

extern "C" { void ShapeBoxEdge__5CEmitFR7matrix4(CEmit*,matrix4*); int ShapeSphere__5CEmitFR7matrix4(CEmit*,matrix4*); }
void ShapeBoxEdge__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector3& size = *(const vector3*)&def->unk40;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    if (numPts == 0) {
        int face = x_rand() % 3;
        if (face == 0) {
            x = x_frand(-0.5f, 0.5f) * size.X;
            y = x_frand(-0.5f, 0.5f) * size.Y;
            if (x_rand2(0, 1) != 0) {
                z = size.Z * 0.5f;
            } else {
                z = -(size.Z * 0.5f);
            }
        } else if (face == 1) {
            x = x_frand(-0.5f, 0.5f) * size.X;
            if (x_rand2(0, 1) != 0) {
                y = size.Y * 0.5f;
            } else {
                y = -(size.Y * 0.5f);
            }
            z = x_frand(-0.5f, 0.5f) * size.Z;
        } else {
            if (x_rand2(0, 1) != 0) {
                x = size.X * 0.5f;
            } else {
                x = -(size.X * 0.5f);
            }
            y = x_frand(-0.5f, 0.5f) * size.Y;
            z = x_frand(-0.5f, 0.5f) * size.Z;
        }
    } else {
        if (count == 0) {
            float area = (size.Z * (size.X + size.Y) + size.X * size.Y) * 2.0f;
            data->unk04 = x_sqrt(area / (float)numPts);
            data->unk40 = (unsigned int)(size.X / data->unk04);
            data->unk40 = (data->unk40 >= 2u) ? data->unk40 : 2u;
            data->unk50 = (unsigned int)(size.Z / data->unk04);
            data->unk50 = (data->unk50 >= 2u) ? data->unk50 : 2u;
            data->unk48 = 2;
            data->unk08 = size.X / (float)(data->unk40 - 1);
        }
        if ((count % numPts) == 0) {
            data->unk3C = 0;
            data->unk44 = 0;
            data->unk4C = 0;
            data->unk18 = -(size.X * 0.5f);
            data->unk1C = -(size.Z * 0.5f);
            data->unk20 = -(size.Y * 0.5f);
            data->unk34 = 0;
        }
        switch (data->unk34) {
            case 0:
                x = data->unk18;
                y = data->unk20;
                z = data->unk1C;
                break;
            case 1:
                x = data->unk20;
                y = data->unk18;
                z = data->unk1C;
                break;
            case 2:
                x = data->unk18;
                y = data->unk1C;
                z = data->unk20;
                break;
        }
        data->unk3C++;
        if (data->unk3C < data->unk40) {
            data->unk18 += data->unk08;
        } else {
            data->unk3C = 0;
            data->unk18 = -(size.X * 0.5f);
            data->unk4C++;
            if (data->unk4C < data->unk50) {
                data->unk1C += data->unk08;
            } else {
                data->unk4C = 0;
                data->unk1C = -(size.Z * 0.5f);
                data->unk44++;
                if (data->unk44 == 2) {
                    data->unk44 = 0;
                    data->unk20 = -(size.Y * 0.5f);
                    data->unk34++;
                    if (data->unk34 == 1) {
                        data->unk40 = (unsigned int)(size.Y / data->unk04);
                        data->unk40 = (data->unk40 >= 2u) ? data->unk40 : 2u;
                        data->unk50 = (unsigned int)(size.Z / data->unk04);
                        data->unk50 = (data->unk50 >= 2u) ? data->unk50 : 2u;
                    } else {
                        data->unk40 = (unsigned int)(size.X / data->unk04);
                        data->unk40 = (data->unk40 >= 2u) ? data->unk40 : 2u;
                        data->unk50 = (unsigned int)(size.Y / data->unk04);
                        data->unk50 = (data->unk50 >= 2u) ? data->unk50 : 2u;
                    }
                } else {
                    switch (data->unk34) {
                        case 0: data->unk20 = size.Y * 0.5f; break;
                        case 1: data->unk20 = size.X * 0.5f; break;
                        case 2: data->unk20 = size.Z * 0.5f; break;
                    }
                }
            }
        }
    }

    vector3 pos(x, y, z);
    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->RotateX(x_frand(0.0f, 6.2831855f));
        mat->RotateY(x_frand(0.0f, 3.1415927f));
    }
    mat->SetTranslation(pos);
}

int ShapeSphere__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float phi, theta, r;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    int flag8 = fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector3& size = *(const vector3*)&def->unk40;

    if (numPts == 0) {
        float halfArc = size.Y * 0.5f;
        phi = x_frand(-halfArc, halfArc);
        theta = x_frand(0.0f, 3.1415927f);
        float u = x_frand(0.0f, 1.0f);
        r = size.X * (1.0f - u * u * u);
    } else {
        float radius = size.X;
        float arc = size.Y;
        if (count == 0) {
            data->unk04 = x_pow((radius * radius * radius * (2.0f / 3.0f) * arc) / (float)numPts, 1.0f / 3.0f);
            data->unk10 = x_atan2(data->unk04, radius * 0.5f);
            data->unk58 = (unsigned int)((arc * 0.5f) / data->unk10);
            data->unk48 = (unsigned int)(6.2831855f / data->unk10);
            data->unk58 = (data->unk58 != 0) ? data->unk58 : 1u;
            data->unk48 = (data->unk48 != 0) ? data->unk48 : 1u;
            data->unk08 = (arc * 0.5f) / (float)data->unk58;
            data->unk0C = 6.2831855f / (float)data->unk48;
        }
        if (flag8 == 0 && (count % numPts) == 0) {
            data->unk2C = radius;
            data->unk28 = 0.0f;
            data->unk24 = -arc * 0.5f;
            data->unk54 = 0;
            data->unk44 = 0;
        }
        phi = data->unk24;
        r = data->unk2C;
        theta = data->unk28;
        if (!(x_abs(phi) < 0.0001f) && !(x_abs(x_abs(phi) - 3.1415927f) < 0.0001f) && data->unk44 < data->unk48 - 1) {
            data->unk44++;
            data->unk28 += data->unk0C;
        } else {
            data->unk28 = 0.0f;
            data->unk44 = 0;
            if (data->unk54 < data->unk58) {
                data->unk54++;
                data->unk24 += data->unk08;
            } else {
                data->unk54 = 0;
                data->unk24 = -arc * 0.5f;
                data->unk2C -= data->unk04;
            }
        }
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->SetTranslation(vector3(0.0f, r, 0.0f));
        mat->RotateX(phi);
        mat->RotateY(theta);
        if (flag8 != 0) {
            if (x_abs(size.Y - 6.2831855f) < 0.0001f) {
                mat->RotateX(x_frand(0.0f, 3.1415927f));
            }
        }
    } else {
        float s, c;
        x_sincos__FfRfRf(phi, s, c);
        vector3 pos(0.0f, r * c, r * s);
        x_sincos__FfRfRf(theta, s, c);
        mat->SetTranslation(vector3(pos.Z * s, pos.Y, pos.Z * c));
    }

    return 0;
}

