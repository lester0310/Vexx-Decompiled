struct vector3 {
    float X, Y, Z;
    vector3() {}
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3(const vector3& v) : X(v.X), Y(v.Y), Z(v.Z) {}
    inline void Set(float x, float y, float z) { X = x; Y = y; Z = z; }
};

struct vector4 {
    float X, Y, Z, W;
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

struct CEmitDef {
    unsigned int unk00;
    unsigned int unk04;         // 0x04 (20 = solid pyramid)
    unsigned char pad08[0x38];
    vector4 unk40;              // 0x40 (64)
};

struct CEmit {
    unsigned char pad00[0x1E8];
    CEmitDef* unk1E8;           // 0x1E8 (488)
};

int x_rand2(int, int);
float x_frand(float, float);
float x_atan2(float, float);

extern "C" {
    int fn_80234880(CEmitDef*, unsigned int);
    void ShapePyramid__5CEmitFR7matrix4(CEmit*, matrix4*);
}

void ShapePyramid__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    const vector4& size = self->unk1E8->unk40;
    float baseR = size.X;
    float arc = size.Y;
    float height = size.Z;
    unsigned int numSides = (unsigned int)size.W;

    unsigned int side = (unsigned int)x_rand2(0, numSides - 1);
    float u = x_frand(0.0f, 1.0f);
    float y = height * (u * u);
    float sectorAngle = arc / (float)numSides;
    float rAtY = baseR * (1.0f - (y / height));
    vector3 pos;
    float p0x, x1, z1;

    if (self->unk1E8->unk04 == 20) {
        float s, c;
        x_sincos__FfRfRf(sectorAngle, s, c);
        p0x = rAtY;
        x1 = p0x * c;
        z1 = p0x * s;
        float a = x_frand(0.0f, 1.0f);
        float b = x_frand(0.0f, 1.0f);
        if (a + b > 1.0f) {
            a = 1.0f - a;
            b = 1.0f - b;
        }
        pos.Set(p0x * a + x1 * b, y, z1 * b);
    } else {
        float s, c;
        p0x = rAtY;
        x_sincos__FfRfRf(sectorAngle, s, c);
        float z0 = 0.0f;
        x1 = p0x * c;
        z1 = p0x * s;
        float t = x_frand(0.0f, 1.0f);
        pos.Set(p0x + t * (x1 - p0x), y, z0 + t * (z1 - z0));
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        if (self->unk1E8->unk04 == 20) {
            mat->RotateZ(-x_frand(0.0f, 3.1415927f));
            mat->RotateY(-x_atan2(pos.Z, pos.X));
        } else {
            mat->RotateZ(-x_frand(0.0f, 1.5707964f));
            mat->RotateY(-x_atan2(pos.Z, pos.X));
        }
    }

    mat->SetTranslation(pos);
    mat->RotateY((float)side * sectorAngle);
}

