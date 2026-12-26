// Camera actor, 0x800DCD78 - 0x800DDBA4.
// INFERRED: the member names. The class and most function names come from the PS2 build.
extern "C" {
float x_1oversqrt__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
}
inline float x_abs(float a) { return a < 0.0f ? (float)-a : a; }
struct vector3 {
    float X, Y, Z;
    vector3() {}
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    void Set(float x, float y, float z) { X = x; Y = y; Z = z; }
    void Zero() { X = Y = Z = 0.0f; }
    vector3& operator+=(const vector3& other) { X += other.X; Y += other.Y; Z += other.Z; return *this; }
    vector3& operator*=(float scale) { X *= scale; Y *= scale; Z *= scale; return *this; }
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = X * X + Y * Y + Z * Z;
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float x = X * 1e6f;
        float y = Y * 1e6f;
        float z = Z * 1e6f;
        square = x * x + y * y + z * z;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(x * scale, y * scale, z * scale);
            return 1;
        }
        return 0;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.X + b.X, a.Y + b.Y, a.Z + b.Z); }
struct quaternion { float X, Y, Z, W; };
struct matrix4 {
    float M[4][4];
    void Identity() {
        M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = M[2][0] = M[2][1] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    void SetTranslation(float x, float y, float z) { M[3][3] = 1.0f; M[3][0] = x; M[3][1] = y; M[3][2] = z; }
    void SetupEulerRotate(const vector3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.X, sx, cx);
        x_sincos__FfRfRf(angles.Y, sy, cy);
        x_sincos__FfRfRf(angles.Z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        M[0][0] = cy * cz + sy * sxsz;
        M[0][1] = cx * sz;
        M[0][2] = cy * sxsz - sy * cz;
        M[1][0] = sy * sxcz - sz * cy;
        M[1][1] = cx * cz;
        M[1][2] = sy * sz + sxcz * cy;
        M[2][0] = cx * sy;
        M[2][1] = -sx;
        M[2][2] = cx * cy;
        M[0][3] = M[1][3] = M[2][3] = 0.0f;
    }
    matrix4& operator*=(const matrix4& other);
    // Inverse of a matrix with rotation, scale and translation.
    bool InvertSRT() {
        matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;
        if (x_abs(Determinant) < 0.0001f)
            return false;
        Determinant = 1.0f / Determinant;
        M[0][0] = Determinant * c1;
        M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
        M[0][2] = Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
        M[0][3] = 0.0f;
        M[1][0] = -Determinant * c0;
        M[1][1] = Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
        M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
        M[1][3] = 0.0f;
        M[2][0] = Determinant * c2;
        M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
        M[2][2] = Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
        M[2][3] = 0.0f;
        M[3][0] = -(Src.M[3][0] * M[0][0] + Src.M[3][1] * M[1][0] + Src.M[3][2] * M[2][0]);
        M[3][1] = -(Src.M[3][0] * M[0][1] + Src.M[3][1] * M[1][1] + Src.M[3][2] * M[2][1]);
        M[3][2] = -(Src.M[3][0] * M[0][2] + Src.M[3][1] * M[1][2] + Src.M[3][2] * M[2][2]);
        M[3][3] = 1.0f;
        return true;
    }
};
extern "C" void fn_802213BC(matrix4* result, const matrix4* a, const matrix4* b);
inline matrix4& matrix4::operator*=(const matrix4& other) {
    matrix4 product;
    fn_802213BC(&product, this, &other);
    *this = product;
    return *this;
}
inline vector3 operator*(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.X + m.M[1][0] * v.Y + m.M[2][0] * v.Z + m.M[3][0],
                   m.M[0][1] * v.X + m.M[1][1] * v.Y + m.M[2][1] * v.Z + m.M[3][1],
                   m.M[0][2] * v.X + m.M[1][2] * v.Y + m.M[2][2] * v.Z + m.M[3][2]);
}

struct view { char field0[440]; };
struct CameraSettings { float value0; };
struct CGame {
    char field0[156];
    CameraSettings* settings;               // 156
    char fieldA0[20];
    float fieldOfView;                      // 180: degrees
};
struct CActor {
    char field0[50];
    unsigned char matrixDirty;              // 50
    char field33;
    unsigned int options;                   // 52
    char field38[16];
    vector3 position;                       // 72
    char field54[22];
    unsigned char field6A;                  // 106: set to 15 with new matrices
    char field6B[8];
    unsigned char field73;                  // 115
    char field74[128];
    int useQuaternion;                      // 244
    quaternion rotation;                    // 248
    vector3 angles;                         // 264
    char field114[52];
    matrix4 world;                          // 328
    matrix4 inverseWorld;                   // 392
    char field1C8[152];
    const void* methods;                    // 608
    int field264;
};
struct CCamera : CActor {
    view cameraView;                        // 616
    vector3 shake;                          // 1056
    float setting;                          // 1068
    int field430;                           // 1072
    vector3 field434;                       // 1076
    vector3 forward;                        // 1088
    int field44C;                           // 1100
    matrix4 viewToWorld;                    // 1104
    matrix4 worldToView;                    // 1168
};
extern "C" {
CActor* __ct__6CActorFv_800BA1C4(CActor*);
CActor* __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char*, const char*, const char*);
void __dt__6CActorFv(CActor*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void Update__6CActorFf(CActor*, float);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
view* __ct__4viewFv(view*);
void __dt__4viewFv(view*, int);
void SetZLimits__4viewff(view*, float nearZ, float farZ);
void SetXFOV__4viewf(view*, float angle);
void GetMatrix__C4viewP7matrix4(const view*, matrix4*);
void GetV2WMatrix__4viewFR7matrix4(view*, matrix4&);
void SetPosition__4viewQ24view6systemRC7vector3(view*, int system, const vector3&);
void HorizLookAt__4viewFQ24view6systemRC7vector3(view*, int system, const vector3&);
void SetLookAtPoint__7CCameraFRC7vector3(CCamera*, const vector3&);
extern CGame* _g_Game;
extern const char __vt__7CCamera[], m_dynamic_cast_info__7CCamera[];
extern vector3 m_ZAxis__6CActor;

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268684[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802686B0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802686CC[] = "Filename not saved in release builds.";

// 0x800DCD78 (356 bytes): Initialize__7CCameraFv
void Initialize__7CCameraFv(CCamera* self) {
    SetZLimits__4viewff(&self->cameraView, 0.1f, 2000.0f);
    SetXFOV__4viewf(&self->cameraView, _g_Game->fieldOfView * 0.017453292f);
    self->shake.Zero();
    self->options |= 0x1000;
    self->setting = _g_Game->settings->value0;
    self->field434.Set(0.0f, 0.0f, 0.0f);
    self->forward.Set(1.0f, 0.0f, 0.0f);
    self->viewToWorld.Identity();
    self->worldToView.Identity();
    self->field430 = 0;
    self->field73 = 1;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

inline vector3 Angles(const CActor* self) {
    if (self->useQuaternion)
        return BuildAngles__15CSchizoRotationFRC10quaternion(self->rotation);
    return self->angles;
}

// 0x800DCEDC (1476 bytes): RecomputeMatrices__7CCameraCFPC7matrix4
void RecomputeMatrices__7CCameraCFPC7matrix4(CCamera* self, const matrix4* parent) {
    matrix4 matrix;
    {
        vector3 angles = Angles(self);
        matrix.SetupEulerRotate(angles);
        const vector3& position = self->position;
        matrix.SetTranslation(position.X, position.Y, position.Z);
        if (parent == 0)
            self->world = matrix;
        else {
            self->world = *parent;
            self->world *= matrix;
        }
    }
    self->inverseWorld = self->world;
    self->inverseWorld.InvertSRT();
    SetPosition__4viewQ24view6systemRC7vector3(&self->cameraView, 0, self->position);
    self->field6A = 15;
    self->matrixDirty = 0;
}

// 0x800DD4A0 (1064 bytes): HandleLevelPreRender__7CCameraFv
void HandleLevelPreRender__7CCameraFv(CCamera* self) {
    GetMatrix__C4viewP7matrix4(&self->cameraView, &self->viewToWorld);
    self->worldToView = self->viewToWorld;
    self->worldToView.InvertSRT();
    self->forward = self->viewToWorld * m_ZAxis__6CActor;
    self->forward.Normalize();
}

// String of the inline functions that wait for a resource.
extern const char lbl_80268728[] = "Blocking on an async load for CRC=%x.\n";
// Not read by any code. INFERRED: it belongs to a function that the original linker removed.
extern const float lbl_80268750[] = {0.0f};

const char* dynamic_cast_info__7CCameraCFv() { return m_dynamic_cast_info__7CCamera; }
void ActorCrossedPortal__7CCameraFP6CActorP7CPortalP6CActor() {}

// 0x800DD8D8 (76 bytes): __ct__7CCameraFv
CCamera* __ct__7CCameraFv(CCamera* self) {
    __ct__6CActorFv_800BA1C4(self);
    self->methods = __vt__7CCamera;
    __ct__4viewFv(&self->cameraView);
    Initialize__7CCameraFv(self);
    return self;
}

// 0x800DD924 (76 bytes): __ct__7CCameraFPCcPCcPCc
CCamera* __ct__7CCameraFPCcPCcPCc(CCamera* self, const char* name, const char* type, const char* tag) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, tag);
    self->methods = __vt__7CCamera;
    __ct__4viewFv(&self->cameraView);
    Initialize__7CCameraFv(self);
    return self;
}

// 0x800DD970 (80 bytes): __dt__7CCameraFv
void __dt__7CCameraFv(CCamera* self, int flags) {
    self->methods = __vt__7CCamera;
    __dt__4viewFv(&self->cameraView, 2);
    __dt__6CActorFv(self, flags);
}

// 0x800DD9C0 (132 bytes): SetLookAtPoint__7CCameraFRC7vector3RC7vector3
void SetLookAtPoint__7CCameraFRC7vector3RC7vector3(CCamera* self, const vector3& position, const vector3& target) {
    SetPosition__6CActorFRC7vector3(self, position);
    SetPosition__4viewQ24view6systemRC7vector3(&self->cameraView, 0, position);
    SetLookAtPoint__7CCameraFRC7vector3(self, target + self->shake);
}

// 0x800DDA44 (104 bytes)
void SetLookAtPoint__7CCameraFRC7vector3(CCamera* self, const vector3& target) {
    HorizLookAt__4viewFQ24view6systemRC7vector3(&self->cameraView, 0, target + self->shake);
}

// 0x800DDAAC (152 bytes): AddCameraShake__7CCameraFff
void AddCameraShake__7CCameraFff(CCamera* self, float x, float y) {
    self->shake += WorldDirection__6CActorCFRC7vector3(self, vector3(x, y, 0.0f));
    SetPosition__4viewQ24view6systemRC7vector3(&self->cameraView, 0, self->position);
}

// 0x800DDB44 (28 bytes). Ends the shake.
void HandleLevelPostRender__7CCameraFv(CCamera* self) { self->shake.Zero(); }

// 0x800DDB60 (36 bytes)
void fn_800DDB60(CCamera* self, matrix4& matrix) { GetV2WMatrix__4viewFR7matrix4(&self->cameraView, matrix); }

// 0x800DDB84 (32 bytes)
void Update__7CCameraFf(CCamera* self, float time) { Update__6CActorFf(self, time); }

// Not read by any code. INFERRED: they belong to functions that the original linker removed.
extern const float lbl_8026875C[] = {0.0f, 1e8f};
}
