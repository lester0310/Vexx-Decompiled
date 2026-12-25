struct vector3 {
    float X, Y, Z;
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
    float unk30;         // 0x30 (48)
    unsigned int unk34;         // 0x34 (52)
    unsigned char pad38[0x0C];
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

void ShapeCircle__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float theta, r;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    int isRandom = fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector3& size = *(const vector3*)&def->unk40;
    float outerR = size.X;
    float innerR = size.Z;
    float arcAngle = size.Y;

    if (numPts == 0) {
        float halfArc = arcAngle * 0.5f;
        theta = x_frand(-halfArc, halfArc);
        float u = x_frand(0.0f, 1.0f);
        r = (outerR - innerR) * (1.0f - u * u) + innerR;
    } else {
        if (count == 0) {
            float sumR = outerR + innerR;
            r = outerR - innerR;
            data->unk04 = x_sqrt((sumR * r * (arcAngle * 0.5f)) / (float)numPts);
            data->unk54 = 0;
            if (x_abs(data->unk04) < 0.0001f) {
                data->unk04 = 0.0001f;
            }
            data->unk60 = (unsigned int)((r / data->unk04) + 0.5f);
            data->unk60 = (data->unk60 != 0) ? data->unk60 : 1u;
            data->unk58 = numPts / data->unk60;
            data->unk58 = (data->unk58 != 0) ? data->unk58 : 1u;
            data->unk24 = -1.5707964f;
            data->unk34 = 0;
            data->unk2C = outerR;
            data->unk08 = arcAngle / (float)data->unk58;
        }
        if (isRandom != 0) {
            theta = data->unk08 * (float)(x_rand() % data->unk58);
            r = outerR - data->unk04 * (float)(x_rand() % data->unk60);
        } else {
            if (data->unk34 >= numPts) {
                data->unk2C = outerR;
                data->unk34 = 0;
                data->unk24 = -1.5707964f;
                data->unk54 = 0;
            }
            data->unk34++;
            theta = data->unk24;
            r = data->unk2C;
            if (data->unk54 < data->unk58 - 1) {
                data->unk54++;
                data->unk24 += data->unk08;
            } else {
                data->unk24 = -1.5707964f;
                data->unk54 = 0;
                data->unk2C -= data->unk04;
            }
        }
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->RotateZ(-1.5707964f);
        mat->SetTranslation(vector3(r, 0.0f, 0.0f));
        mat->RotateY(theta);
    } else {
        float s, c;
        x_sincos__FfRfRf(theta, s, c);
        mat->SetTranslation(vector3(r * c, 0.0f, r * s));
    }
}

void ShapeCylinder__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float r, theta, y;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector3& size = *(const vector3*)&def->unk40;
    float radius = size.X;
    float arc = size.Y;
    float height = size.Z;

    if (numPts == 0) {
        y = height * x_frand(0.0f, 1.0f);
        float halfArc = arc * 0.5f;
        theta = x_frand(-halfArc, halfArc);
        r = radius;
        if (self->unk1E8->unk04 == 12) {
            float u = x_frand(0.0f, 1.0f);
            r = r * (1.0f - u * u);
        }
    } else {
        if (count == 0) {
            if (def->unk04 == 12) {
                data->unk04 = x_pow((radius * radius * height * arc * 0.5f) / (float)numPts, 1.0f / 3.0f);
                data->unk58 = (unsigned int)((arc * (radius * 0.5f)) / data->unk04 + 0.5f);
            } else {
                data->unk04 = x_sqrt((radius * height * arc) / (float)numPts);
                data->unk58 = (unsigned int)((arc * radius) / data->unk04 + 0.5f);
            }
            data->unk58 = (data->unk58 != 0) ? data->unk58 : 1u;
            data->unk48 = (unsigned int)((height / data->unk04) + 0.5f);
            data->unk48 = (data->unk48 >= 2u) ? data->unk48 : 2u;
            data->unk60 = numPts / (data->unk58 * data->unk48);
            data->unk60 = (data->unk60 != 0) ? data->unk60 : 1u;
            data->unk08 = arc / (float)data->unk58;
            data->unk0C = height / (float)(data->unk48 - 1);
            data->unk10 = radius / (float)data->unk60;
            data->unk54 = 0;
            data->unk44 = 0;
            data->unk24 = -1.5707964f;
            data->unk20 = 0.0f;
            data->unk2C = radius;
        }
        if ((count % numPts) == 0) {
            data->unk54 = 0;
            data->unk44 = 0;
            data->unk24 = -1.5707964f;
            data->unk2C = radius;
            data->unk20 = 0.0f;
        }
        theta = data->unk24;
        r = data->unk2C;
        y = data->unk20;
        if (data->unk54 < data->unk58 - 1) {
            data->unk54++;
            data->unk24 += data->unk08;
        } else {
            data->unk24 = -1.5707964f;
            data->unk54 = 0;
            data->unk44++;
            if (data->unk44 < data->unk48) {
                data->unk20 += data->unk0C;
            } else {
                data->unk44 = 0;
                data->unk20 = 0.0f;
                if (self->unk1E8->unk04 == 12) {
                    data->unk2C -= data->unk10;
                }
            }
        }
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->RotateZ(-1.5707964f);
        mat->SetTranslation(vector3(r, y, 0.0f));
        mat->RotateY(theta);
    } else {
        float s, c;
        x_sincos__FfRfRf(theta, s, c);
        mat->SetTranslation(vector3(r * c, y, r * s));
    }
}


float x_atan2(float,float);
extern "C" { void ShapeCone__5CEmitFR7matrix4(CEmit*,matrix4*); void ShapeConic__5CEmitFR7matrix4(CEmit*,matrix4*); }
void ShapeCone__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float theta, r, y;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    fn_80234880(self->unk1E8, 8);
    CEmitDef* def = self->unk1E8;
    const vector4& size = def->unk40;
    float baseR = size.X;
    float arc = size.Y;
    float height = size.Z;

    if (numPts == 0) {
        float u = x_frand(0.0f, 1.0f);
        y = height * (u * u);
        float halfArc = arc * 0.5f;
        theta = x_frand(-halfArc, halfArc);
        float rAtY = baseR * (1.0f - (y / height));
        if (self->unk1E8->unk04 == 14) {
            float v = x_frand(0.0f, 1.0f);
            r = rAtY * (1.0f - v * v);
        } else {
            r = rAtY;
        }
    } else {
        if (count == 0) {
            if (def->unk04 == 14) {
                data->unk04 = x_pow((baseR * baseR * (1.0f / 3.0f) * height * arc * 0.5f) / (float)numPts, 1.0f / 3.0f);
                data->unk60 = (unsigned int)((baseR * 0.5f) / data->unk04);
            } else {
                float slant = x_sqrt(baseR * baseR + height * height);
                data->unk04 = x_sqrt((baseR * slant * (arc * 0.5f)) / (float)numPts);
                data->unk60 = 1;
            }
            data->unk60 = (data->unk60 != 0) ? data->unk60 : 1u;
            data->unk48 = (unsigned int)(height / data->unk04);
            data->unk48 = (data->unk48 >= 2u) ? data->unk48 : 2u;
            data->unk58 = numPts / (data->unk60 * data->unk48);
            data->unk58 = (data->unk58 != 0) ? data->unk58 : 1u;
            data->unk08 = arc / (float)data->unk58;
            data->unk0C = height / (float)(data->unk48 - 1);
            data->unk10 = baseR / (float)data->unk60;
        }
        if ((count % numPts) == 0) {
            data->unk54 = 0;
            data->unk44 = 0;
            data->unk24 = -1.5707964f;
            data->unk20 = 0.0f;
            data->unk2C = baseR;
            data->unk30 = baseR;
        }
        theta = data->unk24;
        r = data->unk2C;
        y = data->unk20;
        if (data->unk54 < data->unk58 - 1) {
            data->unk54++;
            data->unk24 += data->unk08;
        } else {
            data->unk24 = -1.5707964f;
            data->unk54 = 0;
            data->unk44++;
            if (data->unk44 < data->unk48) {
                data->unk20 += data->unk0C;
            } else {
                data->unk44 = 0;
                data->unk20 = 0.0f;
                if (self->unk1E8->unk04 == 14) {
                    data->unk30 -= data->unk10;
                }
            }
            data->unk2C = data->unk30 * (1.0f - (data->unk20 / height));
        }
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->RotateZ(-x_atan2(height, baseR));
        mat->SetTranslation(vector3(r, y, 0.0f));
        mat->RotateY(theta);
    } else {
        float s, c;
        x_sincos__FfRfRf(theta, s, c);
        mat->SetTranslation(vector3(r * c, y, r * s));
    }
}

void ShapeConic__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    const vector4& size = self->unk1E8->unk40;
    float bottomR = size.X;
    float topR = size.W;
    float height = size.Z;
    float arcAngle = size.Y;
    float ratio;
    int flipped;

    if (topR <= bottomR) {
        ratio = topR / bottomR;
        flipped = 0;
    } else {
        ratio = bottomR / topR;
        flipped = 1;
    }

    float t = x_pow(x_frand(0.0f, 1.0f), 2.0f - ratio);
    if (flipped != 0) {
        t = 1.0f - t;
    }

    float y = height * t;
    float halfArc = arcAngle * 0.5f;
    float theta = x_frand(-halfArc, halfArc);
    float rAtY = bottomR - (y / height) * (bottomR - topR);
    float r;
    if (self->unk1E8->unk04 == 16) {
        float u = x_frand(0.0f, 1.0f);
        r = rAtY * (1.0f - u * u);
    } else {
        r = rAtY;
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->RotateZ(-x_atan2(height, bottomR - topR));
        mat->SetTranslation(vector3(r, y, 0.0f));
        mat->RotateY(theta);
    } else {
        float s, c;
        x_sincos__FfRfRf(theta, s, c);
        mat->SetTranslation(vector3(r * c, y, r * s));
    }
}

