// CRealTimeProfiler and CSchizoRotation (0x800B680C-0x800B69FC).
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80267388[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802673B4[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
float x_asin__Ff(float);
float x_cos__Ff(float);
float x_atan2__Fff(float, float);
void* __nw__FUi(unsigned int);
}

struct vector3 {
    float x, y, z;
};
struct quaternion {
    float x, y, z, w;
};

// Only the shell of the profiler is left in the release.
class CRealTimeProfiler {};
extern "C" { CRealTimeProfiler* g_RealTimeProfiler; }

inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

extern "C" {
void ProfilerInstall() { g_RealTimeProfiler = new CRealTimeProfiler; }

void ProfilerRemove() {
    delete g_RealTimeProfiler;
    g_RealTimeProfiler = 0;
}

// The angles about x, y and z of a rotation: the quaternion becomes a matrix (row and column in the names) first.
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion& q) {
    float x2 = q.x + q.x;
    float y2 = q.y + q.y;
    float z2 = q.z + q.z;
    float xw = x2 * q.w;
    float yw = y2 * q.w;
    float zw = z2 * q.w;
    float xx = x2 * q.x;
    float xy = y2 * q.x;
    float xz = z2 * q.x;
    float yy = y2 * q.y;
    float yz = z2 * q.y;
    float zz = z2 * q.z;
    float m00 = 1.0f - (yy + zz);
    float m01 = zw + xy;
    float m11 = 1.0f - (xx + zz);
    float m12 = yz - xw;
    float m20 = xz + yw;
    vector3 angles;
    float sine = Clamp(m12, -1.0f, 1.0f);
    float m02 = xz - yw;
    float m22 = 1.0f - (xx + yy);
    angles.x = x_asin__Ff(-sine);
    float cosine = x_cos__Ff(angles.x);
    if (cosine > 0.0001f || cosine < -0.0001f) {
        angles.y = x_atan2__Fff(m20, m22);
        angles.z = x_atan2__Fff(m01, m11);
    } else {
        angles.z = x_atan2__Fff(m02, m00);
        angles.y = 0.0f;
    }
    return angles;
}
}
