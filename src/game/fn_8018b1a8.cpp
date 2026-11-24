// Vexx (GJXP51), 0x8018B1A8–0x8018C828.
// Actor terrain alignment, local tilt/roll and pivot compensation.
// Recovered from retail instructions. NonMatching: scalar matrix products
// replace the retail paired-single products; compiler scheduling also differs.

struct B1A8Vector { float x, y, z; };
struct B1A8Matrix { float m[16]; };
struct B1A8Collision { unsigned int words[26]; };

extern "C" {
extern float lbl_8027C42C, lbl_8027C430, lbl_8027C434, lbl_8027C438;
extern float lbl_8027C43C, lbl_8027C440, lbl_8027C444, lbl_8027C448;
extern float lbl_8027C44C, lbl_8027C450;
int HasAnyModeFlags__6CActorCFi(void*, int);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, B1A8Collision&, const void*, int, const B1A8Vector&, const B1A8Vector&, float);
B1A8Vector FaceNormal__10CCollisionCFv(const B1A8Collision*);
void* Refresh__6CActorCFv(void*);
float x_MinAngleDiff__Fff(float, float);
float x_1oversqrt__Ff(float);
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_cos__Ff(float);
float x_sin__Ff(float);
}

static inline int B1A8Normalize(B1A8Vector& v) {
    float length = v.y*v.y + v.x*v.x + v.z*v.z;
    if (length >= lbl_8027C444) {
        float scale = x_1oversqrt__Ff(length);
        v.x *= scale; v.y *= scale; v.z *= scale;
        return 1;
    }
    float x = v.x*lbl_8027C448;
    float y = v.y*lbl_8027C448;
    float z = v.z*lbl_8027C448;
    length = y*y + x*x + z*z;
    if (length >= lbl_8027C444) {
        float scale = x_1oversqrt__Ff(length);
        v.x = x*scale; v.y = y*scale; v.z = z*scale;
        return 1;
    }
    return 0;
}

static inline void B1A8Identity(B1A8Matrix& a) {
    a.m[0] = a.m[5] = a.m[10] = a.m[15] = lbl_8027C430;
    a.m[1] = a.m[2] = a.m[3] = a.m[4] = lbl_8027C42C;
    a.m[6] = a.m[7] = a.m[8] = a.m[9] = lbl_8027C42C;
    a.m[11] = a.m[12] = a.m[13] = a.m[14] = lbl_8027C42C;
}

static inline void B1A8Rotation(B1A8Matrix& a, const B1A8Vector& axis, float angle) {
    float cosine = x_cos__Ff(angle);
    float sine = x_sin__Ff(angle);
    float one = lbl_8027C430;
    float xx = axis.x*axis.x;
    float yy = axis.y*axis.y;
    float zz = axis.z*axis.z;
    float xy = axis.x*axis.y*(one-cosine);
    float xz = axis.x*axis.z*(one-cosine);
    float yz = axis.y*axis.z*(one-cosine);
    float xs = axis.x*sine, ys = axis.y*sine, zs = axis.z*sine;
    a.m[0] = (one-xx)*cosine+xx;
    a.m[5] = (one-yy)*cosine+yy;
    a.m[10] = (one-zz)*cosine+zz;
    a.m[1] = xy+zs; a.m[4] = xy-zs;
    a.m[2] = xz-ys; a.m[8] = xz+ys;
    a.m[6] = yz+xs; a.m[9] = yz-xs;
    a.m[3] = a.m[7] = a.m[11] = lbl_8027C42C;
    a.m[12] = a.m[13] = a.m[14] = lbl_8027C42C;
    a.m[15] = one;
}

static inline B1A8Vector B1A8Point(const B1A8Matrix& a, const B1A8Vector& v) {
    B1A8Vector result;
    result.x = a.m[0]*v.x + a.m[4]*v.y + a.m[8]*v.z + a.m[12];
    result.y = a.m[1]*v.x + a.m[5]*v.y + a.m[9]*v.z + a.m[13];
    result.z = a.m[2]*v.x + a.m[6]*v.y + a.m[10]*v.z + a.m[14];
    return result;
}

static inline B1A8Vector B1A8Direction(const B1A8Matrix& a, const B1A8Vector& v) {
    B1A8Vector result;
    result.x = a.m[0]*v.x + a.m[4]*v.y + a.m[8]*v.z;
    result.y = a.m[1]*v.x + a.m[5]*v.y + a.m[9]*v.z;
    result.z = a.m[2]*v.x + a.m[6]*v.y + a.m[10]*v.z;
    return result;
}

static inline B1A8Matrix B1A8Product(const B1A8Matrix& a, const B1A8Matrix& b) {
    B1A8Matrix result;
    for (int col=0; col<4; ++col) {
        for (int row=0; row<4; ++row) {
            result.m[col*4+row] = a.m[row]*b.m[col*4] +
                a.m[4+row]*b.m[col*4+1] + a.m[8+row]*b.m[col*4+2] +
                a.m[12+row]*b.m[col*4+3];
        }
    }
    return result;
}

static inline void B1A8Inverse(B1A8Matrix& a) {
    B1A8Matrix b = a;
    float c0 = b.m[5]*b.m[10]-b.m[6]*b.m[9];
    float c1 = b.m[4]*b.m[10]-b.m[6]*b.m[8];
    float c2 = b.m[4]*b.m[9]-b.m[5]*b.m[8];
    float determinant = b.m[0]*c0-b.m[1]*c1+b.m[2]*c2;
    float magnitude = determinant;
    if (magnitude < lbl_8027C42C) magnitude = -magnitude;
    if (magnitude < lbl_8027C44C) return;
    float reciprocal = lbl_8027C430/determinant;
    a.m[0] = reciprocal*c0;
    a.m[4] = -reciprocal*c1;
    a.m[8] = reciprocal*c2;
    a.m[1] = -reciprocal*(b.m[1]*b.m[10]-b.m[2]*b.m[9]);
    a.m[5] = reciprocal*(b.m[0]*b.m[10]-b.m[2]*b.m[8]);
    a.m[9] = -reciprocal*(b.m[0]*b.m[9]-b.m[1]*b.m[8]);
    a.m[2] = reciprocal*(b.m[1]*b.m[6]-b.m[2]*b.m[5]);
    a.m[6] = -reciprocal*(b.m[0]*b.m[6]-b.m[2]*b.m[4]);
    a.m[10] = reciprocal*(b.m[0]*b.m[5]-b.m[1]*b.m[4]);
    a.m[3] = a.m[7] = a.m[11] = lbl_8027C42C;
    a.m[15] = lbl_8027C430;
    a.m[12] = -(a.m[0]*b.m[12]+a.m[4]*b.m[13]+a.m[8]*b.m[14]);
    a.m[13] = -(a.m[1]*b.m[12]+a.m[5]*b.m[13]+a.m[9]*b.m[14]);
    a.m[14] = -(a.m[2]*b.m[12]+a.m[6]*b.m[13]+a.m[10]*b.m[14]);
}

static inline void B1A8Refresh(char* self) {
    if ((unsigned char)self[0x32]) {
        char* table = *(char**)(self+0x260);
        char* descriptor = table+0x308;
        char* adjusted = self+*(short*)descriptor;
        void* parent = *(void**)(self+0x7C);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(descriptor+4))(adjusted, refreshed);
        self[0x32] = 0;
    }
}

static inline B1A8Vector B1A8Forward(char* self) {
    B1A8Vector result;
    B1A8Refresh(self); result.x = *(float*)(self+0x168);
    B1A8Refresh(self); result.y = *(float*)(self+0x16C);
    B1A8Refresh(self); result.z = *(float*)(self+0x170);
    return result;
}

extern "C" B1A8Matrix* fn_8018B1A8(char* self, const B1A8Matrix& orientation,
                                  const B1A8Matrix& base) {
    B1A8Vector normal;
    normal.x = normal.z = lbl_8027C42C;
    normal.y = lbl_8027C430;
    float blend = lbl_8027C434;
    if (!HasAnyModeFlags__6CActorCFi(self, 0x400000)) {
        if (*(int*)(self+0x3844)) {
            B1A8Collision collision;
            B1A8Vector downward;
            downward.x = downward.z = lbl_8027C42C;
            downward.y = lbl_8027C440;
            blend = lbl_8027C438;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    *(void**)(self+0x58), collision, self, 3,
                    *(B1A8Vector*)(self+0x48), downward, lbl_8027C43C))
                normal = FaceNormal__10CCollisionCFv(&collision);
        } else {
            normal = *(B1A8Vector*)(self+0x98C);
        }
    }
    B1A8Vector smoothed = *(B1A8Vector*)(self+0x3858);
    smoothed.x += x_MinAngleDiff__Fff(normal.x, smoothed.x)*blend;
    smoothed.y += x_MinAngleDiff__Fff(normal.y, smoothed.y)*blend;
    smoothed.z += x_MinAngleDiff__Fff(normal.z, smoothed.z)*blend;
    B1A8Normalize(smoothed);
    *(B1A8Vector*)(self+0x3858) = smoothed;

    B1A8Matrix inverse = orientation;
    inverse.m[12] = inverse.m[13] = inverse.m[14] = lbl_8027C42C;
    B1A8Matrix* output = (B1A8Matrix*)(self+0xEB8);
    *(float*)(self+0x3864) = lbl_8027C42C;
    B1A8Vector axis;
    axis.x = -smoothed.z; axis.y = lbl_8027C42C; axis.z = smoothed.x;
    if (!B1A8Normalize(axis)) {
        *output = base;
        return output;
    }
    B1A8Vector tangent;
    tangent.x = axis.y*smoothed.z-axis.z*smoothed.y;
    tangent.y = axis.z*smoothed.x-axis.x*smoothed.z;
    tangent.z = axis.x*smoothed.y-axis.y*smoothed.x;
    B1A8Normalize(tangent);
    *output = inverse;
    B1A8Inverse(*output);
    float tilt = -x_atan2__Fff(tangent.y,
        x_sqrt__Ff(tangent.z*tangent.z+tangent.x*tangent.x));
    *(float*)(self+0x3864) = tilt;
    B1A8Matrix rotation;
    B1A8Identity(rotation);
    B1A8Rotation(rotation, axis, tilt);
    if (*(float*)(self+0x3878) != lbl_8027C42C) {
        B1A8Vector forward = B1A8Forward(self);
        B1A8Normalize(forward);
        B1A8Matrix roll;
        B1A8Identity(roll);
        B1A8Rotation(roll, forward, *(float*)(self+0x3878));
        rotation = B1A8Product(rotation, roll);
    }
    B1A8Vector pivot;
    pivot.x = pivot.z = lbl_8027C42C; pivot.y = lbl_8027C450;
    B1A8Vector displacement = B1A8Point(rotation, pivot);
    displacement.y -= lbl_8027C450;
    displacement = B1A8Direction(*output, displacement);
    B1A8Identity(rotation);
    B1A8Vector localAxis = B1A8Point(*output, axis);
    B1A8Normalize(localAxis);
    B1A8Rotation(rotation, localAxis, *(float*)(self+0x3864));
    if (*(float*)(self+0x3878) != lbl_8027C42C) {
        B1A8Vector forward = B1A8Forward(self);
        forward = B1A8Point(*output, forward);
        B1A8Normalize(forward);
        B1A8Matrix roll;
        B1A8Identity(roll);
        B1A8Rotation(roll, forward, *(float*)(self+0x3878));
        rotation = B1A8Product(rotation, roll);
    }
    rotation.m[12] = displacement.x;
    rotation.m[13] = displacement.y;
    rotation.m[14] = displacement.z;
    *output = base;
    *output = B1A8Product(rotation, *output);
    return output;
}
