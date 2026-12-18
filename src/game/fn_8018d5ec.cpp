// Vexx (GJXP51): fn_8018D5EC, 0x8018D5EC..0x8018EEA0 (6324 retail bytes).
// Paired-single (-mps-float) reconstruction following the engine matrix4/vector3 inlines.

typedef float ps_pair __attribute__((mode(PS)));

extern "C" {
float x_cos__Ff(float);
float x_sin__Ff(float);
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_1oversqrt__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
}

inline float x_abs(float a) { return (a < 0.0f ? (float)-a : a); }

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}

    inline bool Normalize() {
        float S;
        float L = X * X + Y * Y + Z * Z;
        if (L >= 1e-7f) {
            S = x_1oversqrt__Ff(L);
            X *= S; Y *= S; Z *= S;
            return true;
        }
        float x = X * 1000000.0f;
        float y = Y * 1000000.0f;
        float z = Z * 1000000.0f;
        L = x * x + y * y + z * z;
        if (L >= 1e-7f) {
            S = x_1oversqrt__Ff(L);
            X = x * S; Y = y * S; Z = z * S;
            return true;
        }
        return false;
    }
};

inline vector3 Cross(const vector3& V1, const vector3& V2) {
    return vector3(V1.Y * V2.Z - V1.Z * V2.Y,
                   V1.Z * V2.X - V1.X * V2.Z,
                   V1.X * V2.Y - V1.Y * V2.X);
}

struct quaternion {
    float X, Y, Z, W;
};

struct CSchizoRotation {
    static void BuildAngles(vector3* out, const quaternion* q);
};

extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);

struct matrix4 {
    union {
        float M[4][4];
        ps_pair ps[8];
    };

    inline matrix4() {}
    inline matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3,
                   ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }

    inline void Identity() {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;

        M[0][0] =
        M[1][1] =
        M[2][2] =
        M[3][3] = 1.0f;
    }

    inline void ClearTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }

    inline void AddTranslate(const vector3& T) {
        M[3][0] += T.X;
        M[3][1] += T.Y;
        M[3][2] += T.Z;
    }

    inline vector3 GetTranslation() const {
        return vector3(M[3][0], M[3][1], M[3][2]);
    }

    inline vector3 RotateVector(const vector3& P) const {
        float px = P.X, py = P.Y, pz = P.Z;
        return vector3((M[0][0] * px) + (M[1][0] * py) + (M[2][0] * pz),
                       (M[0][1] * px) + (M[1][1] * py) + (M[2][1] * pz),
                       (M[0][2] * px) + (M[1][2] * py) + (M[2][2] * pz));
    }

    inline vector3 operator*(const vector3& V) const {
        return vector3(M[0][0] * V.X + M[1][0] * V.Y + M[2][0] * V.Z + M[3][0],
                       M[0][1] * V.X + M[1][1] * V.Y + M[2][1] * V.Z + M[3][1],
                       M[0][2] * V.X + M[1][2] * V.Y + M[2][2] * V.Z + M[3][2]);
    }

    inline bool Invert() {
        float a[4][8];
        int rows[4];
        for (int i = 0; i < 4; ++i) {
            rows[i] = i;
            for (int j = 0; j < 4; ++j) {
                a[i][j] = M[i][j];
                a[i][j + 4] = (i == j) ? 1.0f : 0.0f;
            }
        }
        for (int column = 0; column < 4; ++column) {
            int pivot = column;
            float largest = x_abs(a[rows[column]][column]);
            for (int row = column + 1; row < 4; ++row) {
                float value = x_abs(a[rows[row]][column]);
                if (largest < value) {
                    largest = value;
                    pivot = row;
                }
            }
            int saved = rows[column];
            rows[column] = rows[pivot];
            rows[pivot] = saved;
            float divisor = a[rows[column]][column];
            if (divisor == 0.0f)
                return false;
            a[rows[column]][column] = 1.0f;
            switch (column + 1) {
                case 1: a[rows[column]][1] /= divisor;
                case 2: a[rows[column]][2] /= divisor;
                case 3: a[rows[column]][3] /= divisor;
                case 4: a[rows[column]][4] /= divisor;
                case 5: a[rows[column]][5] /= divisor;
                case 6: a[rows[column]][6] /= divisor;
                case 7: a[rows[column]][7] /= divisor;
            }
            for (int row = column + 1; row < 4; ++row) {
                float multiplier = -a[rows[row]][column];
                if (multiplier != 0.0f) {
                    a[rows[row]][column] = 0.0f;
                    switch (column + 1) {
                        case 1: a[rows[row]][1] += multiplier * a[rows[column]][1];
                        case 2: a[rows[row]][2] += multiplier * a[rows[column]][2];
                        case 3: a[rows[row]][3] += multiplier * a[rows[column]][3];
                        case 4: a[rows[row]][4] += multiplier * a[rows[column]][4];
                        case 5: a[rows[row]][5] += multiplier * a[rows[column]][5];
                        case 6: a[rows[row]][6] += multiplier * a[rows[column]][6];
                        case 7: a[rows[row]][7] += multiplier * a[rows[column]][7];
                    }
                }
            }
        }
        for (int column = 3; column > 0; --column) {
            for (int row = column - 1; row >= 0; --row) {
                float multiplier = a[rows[row]][column];
                switch (column) {
                    case 1: a[rows[row]][1] -= multiplier * a[rows[column]][1];
                    case 2: a[rows[row]][2] -= multiplier * a[rows[column]][2];
                    case 3: a[rows[row]][3] -= multiplier * a[rows[column]][3];
                    case 4: a[rows[row]][4] -= multiplier * a[rows[column]][4];
                    case 5: a[rows[row]][5] -= multiplier * a[rows[column]][5];
                    case 6: a[rows[row]][6] -= multiplier * a[rows[column]][6];
                    case 7: a[rows[row]][7] -= multiplier * a[rows[column]][7];
                }
            }
        }
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                M[i][j] = a[rows[i]][j + 4];
        return true;
    }

    inline bool InvertSRT() {
        matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];

        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;

        if (x_abs(Determinant) < 0.0001f)
            return false;

        Determinant = 1.0f / Determinant;

        M[0][0] =  Determinant * c1;
        M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
        M[0][2] =  Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
        M[0][3] = 0.0f;

        M[1][0] = -Determinant * c0;
        M[1][1] =  Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
        M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
        M[1][3] = 0.0f;

        M[2][0] =  Determinant * c2;
        M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
        M[2][2] =  Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
        M[2][3] = 0.0f;

        M[3][0] = -(Src.M[3][0] * M[0][0] + Src.M[3][1] * M[1][0] + Src.M[3][2] * M[2][0]);
        M[3][1] = -(Src.M[3][0] * M[0][1] + Src.M[3][1] * M[1][1] + Src.M[3][2] * M[2][1]);
        M[3][2] = -(Src.M[3][0] * M[0][2] + Src.M[3][1] * M[1][2] + Src.M[3][2] * M[2][2]);
        M[3][3] = 1.0f;

        return true;
    }

    inline void SetupEulerRotate(const vector3& Angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(Angles.X, sx, cx);
        x_sincos__FfRfRf(Angles.Y, sy, cy);
        x_sincos__FfRfRf(Angles.Z, sz, cz);
        Identity();
        M[0][0] = cy * cz + sx * sy * sz;
        M[0][1] = cx * sz;
        M[0][2] = cy * sx * sz - sy * cz;
        M[1][0] = sy * sx * cz - cy * sz;
        M[1][1] = cx * cz;
        M[1][2] = sy * sz + cy * sx * cz;
        M[2][0] = cx * sy;
        M[2][1] = -sx;
        M[2][2] = cx * cy;
    }

    inline void SetupAxisRotate(float Angle, const vector3& Axis) {
        float cosq = x_cos__Ff(Angle);
        float sinq = x_sin__Ff(Angle);

        float cosq1 = 1.0f - cosq;
        float xsinq = Axis.X * sinq;
        float ysinq = Axis.Y * sinq;
        float zsinq = Axis.Z * sinq;

        float xx = Axis.X * Axis.X;
        float yy = Axis.Y * Axis.Y;
        float zz = Axis.Z * Axis.Z;

        float xy = Axis.X * Axis.Y;
        float yz = Axis.Y * Axis.Z;
        float xz = Axis.X * Axis.Z;

        M[0][0] = xx + ((1.0f - xx) * cosq);
        M[0][1] = xy * cosq1 + zsinq;
        M[0][2] = xz * cosq1 - ysinq;
        M[0][3] = 0.0f;

        M[1][0] = xy * cosq1 - zsinq;
        M[1][1] = yy + ((1.0f - yy) * cosq);
        M[1][2] = yz * cosq1 + xsinq;
        M[1][3] = 0.0f;

        M[2][0] = xz * cosq1 + ysinq;
        M[2][1] = yz * cosq1 - xsinq;
        M[2][2] = zz + ((1.0f - zz) * cosq);
        M[2][3] = 0.0f;

        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
        M[3][3] = 1.0f;
    }
};

inline matrix4 operator*(const matrix4& a, const matrix4& b) {
    return matrix4(
        __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
        __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
        __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
        __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
        __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
        __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
        __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
        __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7])))
    );
}

struct CActor {
    char pad0[88]; void* level;
    char pad92[100]; float height;
    char pad196[48]; int quaternionActive;
    quaternion quat; vector3 angles;
    char pad276[52]; matrix4 transform;
    char pad392[3376]; matrix4 result;
};

struct CCollision {
    char storage[160];
};

extern "C" {
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, CCollision*, const CActor*, int, const vector3*, const vector3*, float);
void FaceNormal__10CCollisionCFv(vector3*, const CCollision*);
}

extern "C" matrix4* fn_8018D5EC(const matrix4* input, int unused4, int unused5, int mode, CActor* actor) {
    matrix4 product = actor->transform * (*input);
    vector3 offset = actor->transform.RotateVector(vector3(0.0f, actor->height, 0.0f));
    product.AddTranslate(offset);
    matrix4 productCopy = product;
    vector3 position = productCopy.GetTranslation();

    vector3 angles;
    if (mode == 51) {
        angles = vector3(62.0f, -40.0f, 56.0f);
    } else {
        angles = vector3(-118.0f, 8.0f, 36.0f);
    }
    angles.X *= 0.017453292f;
    angles.Y *= 0.017453292f;
    angles.Z *= 0.017453292f;

    matrix4 basis;
    basis.Identity();
    basis.SetupEulerRotate(angles);
    matrix4 invBasis = basis;
    invBasis.Invert();

    vector3 axis = invBasis * vector3(0.0f, 1.0f, 0.0f);
    vector3 actorAngles;
    if (actor->quaternionActive) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&actorAngles, &actor->quat);
    } else {
        actorAngles = actor->angles;
    }

    matrix4 yaw;
    yaw.SetupAxisRotate(actorAngles.Y, axis);
    matrix4 correction;
    correction = yaw * basis;

    CCollision collision;
    vector3 upOff(0.0f, 0.3f, 0.0f);
    vector3 origin(position.X + upOff.X, position.Y + upOff.Y, position.Z + upOff.Z);
    vector3 down(0.0f, -1.0f, 0.0f);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            actor->level, &collision, actor, 3, &origin, &down, 0.05f)) {
        vector3 normal;
        FaceNormal__10CCollisionCFv(&normal, &collision);
        vector3 tangent(-normal.Z, 0.0f, normal.X);
        float length = x_sqrt__Ff(tangent.X * tangent.X + tangent.Y * tangent.Y + tangent.Z * tangent.Z);
        if (length > 0.0001f) {
            tangent.Normalize();
            tangent = Cross(tangent, normal);
            tangent.Normalize();
            matrix4 invCorrection = correction;
            invCorrection.InvertSRT();
            axis = invCorrection * vector3(-normal.Z, 0.0f, normal.X);
            float tilt = -x_atan2__Fff(tangent.Y, x_sqrt__Ff(tangent.X * tangent.X + tangent.Z * tangent.Z));
            matrix4 rotation;
            rotation.SetupAxisRotate(tilt, axis);
            correction = rotation * correction;
        }
    }

    actor->result = product;
    actor->result.InvertSRT();
    actor->result = correction * actor->result;
    return &actor->result;
}
