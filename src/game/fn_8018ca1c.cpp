// Vexx (GJXP51), 0x8018CA1C-0x8018D5EC.
// Actor local tilt correction. Recovered from retail Gekko instructions.
// NonMatching: scalar matrix products replace inlined paired-single products.

struct CA1CVector { float x, y, z; };
struct CA1CMatrix { float m[16]; };

extern "C" {
extern float lbl_8027C458, lbl_8027C460, lbl_8027C464, lbl_8027C468, lbl_8027C45C;
void* Refresh__6CActorCFv(void*);
float x_1oversqrt__Ff(float);
float x_cos__Ff(float);
float x_sin__Ff(float);
}

static inline int CA1CNormalize(CA1CVector& v) {
    float length = v.y*v.y + v.x*v.x + v.z*v.z;
    if (length >= lbl_8027C464) {
        float scale = x_1oversqrt__Ff(length);
        v.x *= scale; v.y *= scale; v.z *= scale;
        return 1;
    }
    float x = v.x*lbl_8027C468;
    float y = v.y*lbl_8027C468;
    float z = v.z*lbl_8027C468;
    length = y*y + x*x + z*z;
    if (length >= lbl_8027C464) {
        float scale = x_1oversqrt__Ff(length);
        v.x = x*scale; v.y = y*scale; v.z = z*scale;
        return 1;
    }
    return 0;
}

static inline void CA1CIdentity(CA1CMatrix& a) {
    a.m[0] = a.m[5] = a.m[10] = a.m[15] = lbl_8027C460;
    a.m[1] = a.m[2] = a.m[3] = a.m[4] = lbl_8027C458;
    a.m[6] = a.m[7] = a.m[8] = a.m[9] = lbl_8027C458;
    a.m[11] = a.m[12] = a.m[13] = a.m[14] = lbl_8027C458;
}

static inline void CA1CRotation(CA1CMatrix& a, const CA1CVector& axis, float angle) {
    float cosine = x_cos__Ff(angle);
    float sine = x_sin__Ff(angle);
    float one = lbl_8027C460;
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
    a.m[3] = a.m[7] = a.m[11] = lbl_8027C458;
    a.m[12] = a.m[13] = a.m[14] = lbl_8027C458;
    a.m[15] = one;
}

static inline CA1CVector CA1CPoint(const CA1CMatrix& a, const CA1CVector& v) {
    CA1CVector result;
    result.x = a.m[0]*v.x + a.m[4]*v.y + a.m[8]*v.z + a.m[12];
    result.y = a.m[1]*v.x + a.m[5]*v.y + a.m[9]*v.z + a.m[13];
    result.z = a.m[2]*v.x + a.m[6]*v.y + a.m[10]*v.z + a.m[14];
    return result;
}

static inline CA1CVector CA1CDirection(const CA1CMatrix& a, const CA1CVector& v) {
    CA1CVector result;
    result.x = a.m[0]*v.x + a.m[4]*v.y + a.m[8]*v.z;
    result.y = a.m[1]*v.x + a.m[5]*v.y + a.m[9]*v.z;
    result.z = a.m[2]*v.x + a.m[6]*v.y + a.m[10]*v.z;
    return result;
}

static inline CA1CMatrix CA1CProduct(const CA1CMatrix& a, const CA1CMatrix& b) {
    CA1CMatrix result;
    for (int col=0; col<4; ++col) {
        for (int row=0; row<4; ++row) {
            result.m[col*4+row] = a.m[row]*b.m[col*4] +
                a.m[4+row]*b.m[col*4+1] + a.m[8+row]*b.m[col*4+2] +
                a.m[12+row]*b.m[col*4+3];
        }
    }
    return result;
}

static inline void CA1CInverse(CA1CMatrix& a) {
    CA1CMatrix b = a;
    float c0 = b.m[5]*b.m[10]-b.m[6]*b.m[9];
    float c1 = b.m[4]*b.m[10]-b.m[6]*b.m[8];
    float c2 = b.m[4]*b.m[9]-b.m[5]*b.m[8];
    float determinant = b.m[0]*c0-b.m[1]*c1+b.m[2]*c2;
    float magnitude = determinant;
    if (magnitude < lbl_8027C458) magnitude = -magnitude;
    if (magnitude < lbl_8027C45C) return;
    float reciprocal = lbl_8027C460/determinant;
    a.m[0] = reciprocal*c0;
    a.m[4] = -reciprocal*c1;
    a.m[8] = reciprocal*c2;
    a.m[1] = -reciprocal*(b.m[1]*b.m[10]-b.m[2]*b.m[9]);
    a.m[5] = reciprocal*(b.m[0]*b.m[10]-b.m[2]*b.m[8]);
    a.m[9] = -reciprocal*(b.m[0]*b.m[9]-b.m[1]*b.m[8]);
    a.m[2] = reciprocal*(b.m[1]*b.m[6]-b.m[2]*b.m[5]);
    a.m[6] = -reciprocal*(b.m[0]*b.m[6]-b.m[2]*b.m[4]);
    a.m[10] = reciprocal*(b.m[0]*b.m[5]-b.m[1]*b.m[4]);
    a.m[3] = a.m[7] = a.m[11] = lbl_8027C458;
    a.m[15] = lbl_8027C460;
    a.m[12] = -(a.m[0]*b.m[12]+a.m[4]*b.m[13]+a.m[8]*b.m[14]);
    a.m[13] = -(a.m[1]*b.m[12]+a.m[5]*b.m[13]+a.m[9]*b.m[14]);
    a.m[14] = -(a.m[2]*b.m[12]+a.m[6]*b.m[13]+a.m[10]*b.m[14]);
}

static inline void CA1CRefresh(char* self) {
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

extern "C" CA1CMatrix* fn_8018CA1C(char* self, const CA1CMatrix& orientation,
                                   const CA1CMatrix& base) {
    CA1CMatrix rotation = orientation;
    rotation.m[12] = rotation.m[13] = rotation.m[14] = lbl_8027C458;
    CA1CMatrix& output = *(CA1CMatrix*)(self+0xEB8);
    output = rotation;
    CA1CInverse(output);

    CA1CMatrix roll;
    CA1CIdentity(roll);
    CA1CVector axis;
    axis.x = axis.y = lbl_8027C458;
    axis.z = lbl_8027C460;
    CA1CRefresh(self);
    axis = CA1CDirection(*(CA1CMatrix*)(self+0x148), axis);
    axis = CA1CPoint(output, axis);
    CA1CNormalize(axis);
    CA1CRotation(roll, axis, *(float*)(self+0x3868));

    CA1CMatrix tilt;
    CA1CIdentity(tilt);
    CA1CVector normal = *(CA1CVector*)(self+0x3858);
    axis.x = -normal.z;
    axis.y = lbl_8027C458;
    axis.z = normal.x;
    axis = CA1CPoint(output, axis);
    CA1CNormalize(axis);
    CA1CRotation(tilt, axis, -*(float*)(self+0x3864));
    tilt = CA1CProduct(tilt, roll);
    output = base;
    output = CA1CProduct(output, tilt);
    return &output;
}
