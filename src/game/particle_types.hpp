#ifndef GAME_PARTICLE_TYPES_HPP
#define GAME_PARTICLE_TYPES_HPP

// The class table is linked from the retail data section, not emitted here.
#pragma interface
#include "game/safe_ptr.hpp"

// CParticle (0x800955A4 - 0x8009FFDC) and the parts of its neighbours that it uses.
// Class and method names come from the PS2 build's symbols; most member names are guesses from their use.

class CActor;
class CCollision;
class CEmit;
class CEmitSimple;
class CLevel;
class CMicrophone;
class CSwoosh;
class CSwooshSystem;
class CParticle;
class CParticleSystem;
struct matrix4;

float x_sqrt(float);
float x_1oversqrt(float);
float x_sin(float);
float x_cos(float);
float x_asin(float);
float x_acos(float);
float x_atan2(float, float);
float x_fmod(float, float);
float x_frand(float, float);
int x_rand();
float x_ModAngle(float);
void x_sincos(float, float&, float&) __asm__("x_sincos__FfRfRf");
void x_printf(const char*, ...) __asm__("x_printf__FPCce");
matrix4 Multiply(const matrix4&, const matrix4&) __asm__("fn_802213BC");

inline float Clamp(float low, float value, float high) {
    return value <= low ? low : (value >= high ? high : value);
}

inline bool IsNotOne(float value) { return value != 1.0f; }
// A random number from -range to range.
inline float Random(float range) { return x_frand(-range, range); }
inline float RandomAround(float middle, float range) { return middle + x_frand(-range, range); }
inline float Abs(float value) {
    if (value < 0.0f)
        return -value;
    return value;
}

struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
    float LengthSquared() const { return x * x + y * y; }
    float Length() const { return x_sqrt(LengthSquared()); }
    float Dot(const vector2& v) const { return x * v.x + y * v.y; }
    vector2 operator-() const { return vector2(-x, -y); }
};

inline float AngleBetween(const vector2& a, const vector2& b) {
    float lengths = a.Length() * b.Length();
    if (lengths == 0.0f)
        return 0.0f;
    float cosine = a.Dot(b) / lengths;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return x_acos(cosine);
}

struct radian3f {
    float x, y, z;
    radian3f() {}
    radian3f(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Copy(const vector3& v) { *this = v; }
    void Zero() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt(LengthSquared()); }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    bool Normalize() {
        float scale;
        float length = x * x + y * y + z * z;
        if (length >= 1e-7f) {
            scale = x_1oversqrt(length);
            *this *= scale;
            return true;
        }
        float bigX = x * 1000000.0f;
        float bigY = y * 1000000.0f;
        float bigZ = z * 1000000.0f;
        length = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (length >= 1e-7f) {
            scale = x_1oversqrt(length);
            x = bigX * scale;
            y = bigY * scale;
            z = bigZ * scale;
            return true;
        }
        return false;
    }
    void RotateX(float angle) {
        float s, c;
        x_sincos(angle, s, c);
        float oldY = y;
        y = c * y - s * z;
        z = c * z + s * oldY;
    }
    void RotateY(float angle) {
        float s, c;
        x_sincos(angle, s, c);
        float oldX = x;
        x = c * x + s * z;
        z = c * z - s * oldX;
    }
    void RotateZ(float angle) {
        float s, c;
        x_sincos(angle, s, c);
        float oldX = x;
        x = c * x - s * y;
        y = c * y + s * oldX;
    }
    void Rotate(const radian3f& angles) {
        RotateZ(angles.z);
        RotateX(angles.x);
        RotateY(angles.y);
    }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 operator-() const { return vector3(-x, -y, -z); }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
};

inline radian3f operator+(const radian3f& a, const radian3f& b) { return radian3f(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }
inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}


struct matrix4 {
    float m[4][4];

    void Identity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] =
            m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    void ScaleTranslation(float s) {
        m[3][0] *= s;
        m[3][1] *= s;
        m[3][2] *= s;
    }
    void PreMultiply(const matrix4& b) { *this = Multiply(b, *this); }
    matrix4& operator*=(const matrix4& b) {
        *this = Multiply(*this, b);
        return *this;
    }
    vector3 GetTranslation() const { return vector3(m[3][0], m[3][1], m[3][2]); }
    void SetTranslation(const vector3& v) {
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
    }
    void Translate(const vector3& v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    vector3 Transform(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0],
                       m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1],
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
    }
    void SetRotation(const radian3f& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos(angles.x, sx, cx);
        x_sincos(angles.y, sy, cy);
        x_sincos(angles.z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        m[0][0] = cy * cz + sy * sxsz;
        m[0][1] = cx * sz;
        m[0][2] = cy * sxsz - sy * cz;
        m[1][0] = sy * sxcz - sz * cy;
        m[1][1] = cx * cz;
        m[1][2] = sy * sz + sxcz * cy;
        m[2][0] = cx * sy;
        m[2][1] = -sx;
        m[2][2] = cx * cy;
        m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
    void GetAxes(vector3& xAxis, vector3& yAxis, vector3& zAxis) const {
        xAxis.x = m[0][0];
        xAxis.y = m[0][1];
        xAxis.z = m[0][2];
        yAxis.x = m[1][0];
        yAxis.y = m[1][1];
        yAxis.z = m[1][2];
        zAxis.x = m[2][0];
        zAxis.y = m[2][1];
        zAxis.z = m[2][2];
    }
    void PreScale(const vector3& s) {
        m[0][0] *= s.x;
        m[0][1] *= s.x;
        m[0][2] *= s.x;
        m[0][3] *= s.x;
        m[1][0] *= s.y;
        m[1][1] *= s.y;
        m[1][2] *= s.y;
        m[1][3] *= s.y;
        m[2][0] *= s.z;
        m[2][1] *= s.z;
        m[2][2] *= s.z;
        m[2][3] *= s.z;
    }
    void Scale(const vector3& s) {
        m[0][0] *= s.x;
        m[0][1] *= s.x;
        m[0][2] *= s.x;
        m[1][0] *= s.y;
        m[1][1] *= s.y;
        m[1][2] *= s.y;
        m[2][0] *= s.z;
        m[2][1] *= s.z;
        m[2][2] *= s.z;
    }
    void SetRows(const vector3& xAxis, const vector3& yAxis, const vector3& zAxis) {
        m[0][0] = xAxis.x;
        m[0][1] = xAxis.y;
        m[0][2] = xAxis.z;
        m[1][0] = yAxis.x;
        m[1][1] = yAxis.y;
        m[1][2] = yAxis.z;
        m[2][0] = zAxis.x;
        m[2][1] = zAxis.y;
        m[2][2] = zAxis.z;
    }
    radian3f GetRotation() const {
        float sine = m[2][1];
        if (sine > 1.0f)
            sine = 1.0f;
        if (sine < -1.0f)
            sine = -1.0f;
        float pitch = x_asin(-sine);
        float cosine = x_cos(pitch);
        float yaw, roll;
        if (cosine > 0.0001f || cosine < -0.0001f) {
            yaw = x_atan2(m[2][0], m[2][2]);
            roll = x_atan2(m[0][1], m[1][1]);
        } else {
            roll = x_atan2(m[0][2], m[0][0]);
            yaw = 0.0f;
        }
        radian3f rotation(pitch, yaw, roll);
        return rotation;
    }
};

struct x_color {
    unsigned char r, g, b, a;
    x_color() {}
    void SetAlpha(unsigned char alpha) { a = alpha; }
    x_color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) : r(r_), g(g_), b(b_), a(a_) {}
};

inline unsigned char Blend(unsigned char a, unsigned char b, float t) {
    float from = static_cast<float>(a);
    return static_cast<int>(from + t * (static_cast<float>(b) - from));
}
inline void BlendTo(x_color& c, x_color a, x_color b, float t) {
    c.SetAlpha(255);
    c.r = Blend(a.r, b.r, t);
    c.g = Blend(a.g, b.g, t);
    c.b = Blend(a.b, b.b, t);
}

struct x_flags {
    unsigned int bits;
    bool IsSet(unsigned int mask) const {
        bool set = true;
        if (!(bits & mask))
            set = false;
        return set;
    }
    void Set(unsigned int mask) { bits |= mask; }
    void Clear(unsigned int mask) { bits &= ~mask; }
    void Set(unsigned int mask, int on) {
        if (on)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

template <class T> struct Vector {
    int allocator;
    T* first;
    T* last;
    T* capacity;
    int size() const { return last - first; }
    T& operator[](int index) { return first[index]; }
};

// Event lists of a definition or actor.
struct CLink;
struct CLinks {
    int m_Words0[2];
    Vector<CLink*> m_Links;     // 8
};
class CGameClassAllocator {
public:
    static void* operator new(unsigned int size) __asm__("__nw__19CGameClassAllocatorUi");
    static void operator delete(void* block) __asm__("__dl__19CGameClassAllocatorPv");
};

class CSounds : public CGameClassAllocator {
public:
    int m_Words4[5];           // 4 (the empty base takes the first word)

    CSounds() __asm__("__ct__7CSoundsFv");
    ~CSounds();
    void Load(const void* info, int id, int own) __asm__("LoadSound__7CSoundsFRC10CSoundInfoii");
    void Update(const CMicrophone* microphone, const CParticle* particle) __asm__("Update__7CSoundsFPC11CMicrophonePC9CParticle");
};

struct x_std_PlacementNewDummy;

template <class T> struct ListNode {
    ListNode* next;
    ListNode* previous;
    T value;                    // 8
};
struct MatrixIterator {
    ListNode<matrix4>* position;
    matrix4& operator*() const { return position->value; }
    MatrixIterator& operator++() {
        position = position->next;
        return *this;
    }
    bool operator!=(const MatrixIterator& other) const {
        bool different = true;
        if (position == other.position)
            different = false;
        return different;
    }
};
struct Allocator {
    Allocator() {}
};
struct MatrixList {
    ListNode<matrix4>* head;
    int count;
    int m_Allocator;
    MatrixList(const Allocator& allocator = Allocator());
    ~MatrixList();
    MatrixIterator begin() __asm__("fn_80236944");
    MatrixIterator end() __asm__("fn_80236954");
    unsigned int size() const;
    void pop_back() __asm__("fn_802367A8");
    void push_front(const matrix4& matrix) __asm__("fn_8023681C");
};
// Earlier positions of a particle that is drawn several times.
struct CPrevList {
    MatrixList m_Matrices;
    int m_Words12[2];
    unsigned int m_Current;     // 20: number of the frame

    CPrevList() {}
};

// The velocity after a hit on a surface: the part along the normal turns round.
inline void Bounce(vector3& result, const vector3& velocity, const vector3& normal, float restitution, float friction) {
    vector3 along = normal * velocity.Dot(normal);
    vector3 across = velocity - along;
    along *= -restitution;
    across *= friction;
    result.Copy(along + across);
}

// The same as Bounce, by component. INFERRED: the two unused vectors. In BouncePhysics retail keeps their two slots on the stack and never writes them.
inline void BounceFast(vector3& result, const vector3& velocity, const vector3& normal, float restitution, float friction) {
    vector3 along, across;
    float dot = velocity.Dot(normal);
    float x = normal.x * dot;
    float y = normal.y * dot;
    float z = normal.z * dot;
    result.Copy(vector3(x * -restitution + (velocity.x - x) * friction, y * -restitution + (velocity.y - y) * friction, z * -restitution + (velocity.z - z) * friction));
}

vector3 ParticleGetActorVelocity(CActor* actor) __asm__("ParticleGetActorVelocity");

// Solves a * x * x + b * x + c = 0.
inline int QuadraticFormula(float a, float b, float c, float& first, float& second) {
    float square = b * b - 4.0f * a * c;
    if (square < 0.0f)
        return 0;
    float scale = 1.0f / (2.0f * a);
    b = -b;
    float root = x_sqrt(square);
    second = (b - root) * scale;
    first = (b + root) * scale;
    return 1;
}

// The matrix that follows the alignment of the parent.
struct CParentAlign {
    int m_IsReady;              // 0
    int m_IsFirst;              // 4
    vector3 m_LastPosition;     // 8
    int m_Word20;
    matrix4 m_Matrix;           // 24
    vector3 m_LastDirection;    // 88
    int m_Word100;

    CParentAlign() : m_IsReady(0), m_IsFirst(1) {}
    vector3 LastUp() const { return vector3(m_Matrix.m[1][0], m_Matrix.m[1][1], m_Matrix.m[1][2]); }
};

struct CPartDef;
struct CEmitDef;

// What an emitter gives to its particles: the actor that they follow.
struct CSpawnParticleVars {
    int m_PositionOnly;
    int m_Word4;
    safe_ptr<CActor> m_Actor;   // 8
    int m_HotPoint;             // 20
    int m_TrackingId;           // 24
    unsigned int m_GameSpecificData;    // 28

    CSpawnParticleVars() { Reset(); }
    void Reset() __asm__("fn_80226AA8");
    // Gives the place to follow. Returns 1 if it is a complete matrix.
    int Follow(vector3& position, matrix4& matrix) const __asm__("ParticleFollow__FPC18CSpawnParticleVarsR7vector3R7matrix4");
};

// All that is needed to make a particle.
struct CSpawnParticle {
    CPartDef* m_pDef;           // 0
    CEmitDef* m_pEmitDef;       // 4
    CEmit* m_pParent;           // 8
    CParticleSystem* m_pSystem; // 12
    float m_Time;               // 16
    float m_Delay;              // 20: before an emitter starts
    unsigned int m_EmitIndex;   // 24
    int m_HasMatrix;            // 28
    matrix4 m_Matrix;           // 32
    int m_Words96[2];
    int m_Bounces;              // 104
    CSpawnParticleVars m_Vars;  // 108
    int m_Word140;

    void Clear(float time);
    matrix4 Matrix() const { return m_Matrix; }
};

// A string that keeps its length in front of the characters.
struct x_string {
    const char* m_p;

    int length() const { return reinterpret_cast<const int*>(m_p)[-2]; }
    const char* c_str() const { return m_p; }
};

// The two corners of a part of a texture.
struct TextureRect {
    float left, top, right, bottom;
};

struct CPartDef {
    int m_Word0;
    const char* m_pName;        // 4
    unsigned int m_Priority;    // 8
    int m_PrevCount;            // 12: number of earlier positions that are drawn too
    unsigned int m_PrevStep;    // 16: frames between them
    float m_TimeScale;          // 20
    matrix4 m_Matrix;           // 24
    char m_Bytes88[12];
    radian3f m_Angles;          // 100
    char m_Bytes112[12];
    float m_Lifetime;           // 124
    vector3 m_Velocity;         // 128
    vector3 m_VelocityRandom;   // 140
    float m_MaxSpeed;           // 152: negative without a limit
    vector3 m_Force;            // 156
    radian3f m_Rotation;        // 168
    radian3f m_RotationSpeed;   // 180
    radian3f m_RotationAcceleration;    // 192
    radian3f m_RotationRandom;  // 204
    radian3f m_RotationSpeedRandom;     // 216
    float m_MaxRotationSpeed;   // 228: negative without a limit
    int m_DebugCount;           // 232: particles, counted by DePro_UpdateDebugAndProfileInfo
    char m_Bytes236[8];
    int m_ParticleCount;        // 244
    int m_Word248;
    float m_TimeScaleRandom;    // 252
    float m_LifetimeRandom;     // 256
    float m_GravityScale;       // 260
    float m_GravityScaleRandom; // 264
    float m_Drag;               // 268
    float m_Gravity;            // 272: 1 is the normal gravity
    float m_GravityRandom;      // 276
    int m_Count;                // 280: particles that share one object
    int m_AlignType;            // 284
    x_string m_SwooshName;      // 288
    int m_Word292;
    int m_FirstTexture;         // 296
    int m_TextureCount;         // 300
    vector3 m_StartScale;       // 304
    vector3 m_EndScale;         // 316: -1 when the scale is fixed
    vector3 m_ScaleRandom;      // 328
    int m_Word340;
    float m_FrameRate;          // 344
    float m_FrameRateRandom;    // 348
    float m_FadeOut;            // 352: seconds
    float m_FadeIn;             // 356: seconds
    int m_PlayType;             // 360
    int m_TexAlignType;         // 364
    int m_RenderFlags;          // 368
    int m_ColorPickType;        // 372
    int m_PulsePlayType;        // 376
    int m_ColorRampType;        // 380
    int m_RenderPriority;       // 384
    float m_PulseTime;          // 388
    x_color m_Colors[4];        // 392
    float m_PulseMiddle;        // 408
    float m_NearScale;          // 412
    float m_FarDistance;        // 416
    float m_NearDistance;       // 420
    float m_FarScale;           // 424
    float m_MinDistance;        // 428: squared
    float m_MaxDistance;        // 432: squared
    char m_Bytes436[8];
    void* m_pTexture;           // 444: of CParticleSystem::m_pTextures
    void* m_pGeometry;          // 448
    const char* m_TimeFormula;  // 452
    const char* m_XFormula;     // 456
    const char* m_YFormula;
    const char* m_ZFormula;
    const char* m_XRotFormula;  // 468
    const char* m_YRotFormula;
    const char* m_ZRotFormula;
    const char* m_XScaleFormula;        // 480
    const char* m_YScaleFormula;
    const char* m_ZScaleFormula;
    char m_Bytes492[16];
    const char* m_AlphaFormula; // 508
    float (*m_pTimeFunction)(); // 512
    float (*m_pXFunction)();    // 516
    float (*m_pYFunction)();
    float (*m_pZFunction)();
    float (*m_pXRotFunction)(); // 528
    float (*m_pYRotFunction)();
    float (*m_pZRotFunction)();
    float (*m_pXScaleFunction)();       // 540
    float (*m_pYScaleFunction)();
    float (*m_pZScaleFunction)();
    char m_Bytes552[12];
    float (*m_pAlphaFunction)();        // 564
    CLinks m_Links;             // 568
    unsigned int m_BaseTexture; // 592
    const struct TextureRect* m_pFrameRects;    // 596: the part of the texture of each frame of a simple particle
    int m_FrameShift;           // 600
    char m_Bytes604[20];
    float m_CollisionRadius;    // 624

    int IsSet(int flag) const __asm__("fn_802269FC");
    void ConsiderPossibleOldestParticle(CParticle* particle, float age) __asm__("ConsiderPossibleOldestParticle__8CPartDefFP9CParticlef");
    int HasNoPhysics() const { return !IsSet(0x1000); }
    vector3 Velocity() const { return m_Velocity; }
    vector3 VelocityRandom() const { return m_VelocityRandom; }
    vector3 Force() const { return m_Force; }
    radian3f Rotation() const { return m_Rotation; }
    radian3f RotationRandom() const { return m_RotationRandom; }
    radian3f RotationSpeed() const { return m_RotationSpeed; }
    radian3f RotationSpeedRandom() const { return m_RotationSpeedRandom; }
    radian3f RotationAcceleration() const { return m_RotationAcceleration; }
    int PulsePlayType() const { return m_PulsePlayType; }
    int ColorPickType() const { return m_ColorPickType; }
    int ColorRampType() const { return m_ColorRampType; }
    int PlayType() const { return m_PlayType; }
    float FrameRate() const { return m_FrameRate; }
    int LastFrame() const { return m_TextureCount - 1; }
    float FadeOut() const { return m_FadeOut; }
    float FadeIn() const { return m_FadeIn; }
    bool IsShared() const {
        bool shared = true;
        if (m_Count == 0)
            shared = false;
        return shared;
    }
};

extern CParticle* g_pFormulaParticle __asm__("_m_pParticle__23CParticleFormulaHandler");
extern float g_FormulaTime __asm__("_ActualTime__23CParticleFormulaHandler");
class CParticleFormulaHandler {
public:
    static void SetParticle(CParticle* particle, float time) {
        if (g_pFormulaParticle != particle || g_FormulaTime != time) {
            g_pFormulaParticle = particle;
            g_FormulaTime = time;
        }
    }
    static float Evaluate(const char* formula, int* used) __asm__("Evaluate__23CParticleFormulaHandlerFPCcPi");
};

class CParticleSystemMemory {
public:
    void Delete(CParticle* particle) __asm__("Delete__21CParticleSystemMemoryFP9CParticle");
    void Delete(CEmit* emitter) __asm__("Delete__21CParticleSystemMemoryFP5CEmit");
    void Delete(CEmitSimple* emitter) __asm__("Delete__21CParticleSystemMemoryFP11CEmitSimple");
    void* NewBuffer() __asm__("NewBuffer__21CParticleSystemMemoryFi");
    void DeleteBuffer(void* buffer) __asm__("DeleteBuffer__21CParticleSystemMemoryFPUci");
};

#include "game/collision_record.hpp"

struct CActorPhysics {
    char m_Bytes0[28];
    vector3 m_Velocity;         // 28
};

class CActor {
public:
    char m_Bytes0[72];
    vector3 m_Position;         // 72
    char m_Bytes84[192];
    CActorPhysics* m_pPhysics;  // 276
    char m_Bytes280[328];
    // 608: virtual table

    static const vector3 m_ZeroVector;
    const vector3& Velocity() const { return m_pPhysics ? m_pPhysics->m_Velocity : m_ZeroVector; }
    vector3 CopyOfPosition() const { return m_Position; }
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
    SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34)
#undef SLOT
    virtual int HitByParticle(CParticle* particle, CCollision* collision);     // +280

    int FindClosestBlockingCollisionFromSphere(CCollision& collision, const vector3& start, const vector3& move,
                                               float radius) const
        __asm__("FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f");
};
// Counts events for the debug screen.
struct CStatCounter {
    int m_Words0[6];
    int m_Count;                // 24

    void Add() { ++m_Count; }
};
extern CStatCounter g_AdvancedPriority0 __asm__("ParticlePriority0__18DebugEventCounters");
extern CStatCounter g_AdvancedPriority1 __asm__("ParticlePriority1__18DebugEventCounters");
extern CStatCounter g_AdvancedPriority2 __asm__("ParticlePriority2__18DebugEventCounters");
extern CStatCounter g_AdvancedPriority3 __asm__("ParticlePriority3__18DebugEventCounters");
extern CStatCounter g_AdvancedPriority4 __asm__("ParticlePriority4__18DebugEventCounters");
extern int g_SwooshesDisabled __asm__("g_CalculatingAutoBounds");
extern CParticle* g_pLastBounced __asm__("lbl_80308254");
inline float NoBounceTime() { return -1.0f; }
extern int g_IsFirstCollision __asm__("g_bFirstCollision");
extern int g_BounceCount __asm__("g_nPreviousBounces");
extern float g_BounceTime __asm__("g_fTimeSinceStartOfThisVector");

#include "game/level.hpp"

// One quad or model that is drawn at the end of the frame.
struct CRenderEntry {
    CRenderEntry* m_pNext;
    int m_Word4;
    matrix4 m_Matrix;           // 8
    x_color m_Color;            // 72
    vector2 m_Corners[4];       // 76
    CParticle* m_pParticle;     // 108
    unsigned int m_Flags;       // 112
    int m_Word116;
};
struct IndexList {
    void push_back(const int& index) __asm__("fn_80236960");
};
class CRenderParticleTable {
public:
    int m_Count;                        // 0
    Vector<CRenderEntry> m_Entries;     // 4
    IndexList m_Models;                 // 20
    CRenderEntry* NewEntry(int& index) {
        m_Entries[m_Count].m_Flags = 0;
        return &m_Entries[index = m_Count++];
    }
    bool IsFull() const { return static_cast<unsigned int>(m_Count + 2) >= m_Entries.size(); }
    void AttachEntry(int entry, int texture);
};

// The textures of all particles. INFERRED: the names.
struct CParticleTextures {
    int m_Words0[36];
    void** m_pFirst;            // 144
    void*& Texture(int index) { return m_pFirst[index]; }
};
class CParticleSystem {
public:
    int m_Word0;
    float m_TimeStep;           // 4
    float m_Time;               // 8
    int m_Words12[2];
    unsigned int m_MaxParticles;        // 20
    int m_Words24[2];
    unsigned int m_Particles;   // 32
    int m_Word36;
    int m_SimpleParticles;      // 40: particles without an object of their own
    int m_Word44;
    int m_Overflows;            // 48
    char m_Bytes52[12];
    float m_Gravity;            // 64
    int m_HidesParticles;       // 68: particles that cannot be seen are not updated
    int m_CullsEmitters;        // 72: emitters that cannot be seen do not emit
    int m_Words76[2];
    float m_MinAlpha;           // 84
    char m_Bytes88[16];
    void* m_pSwooshes;          // 104
    CParticleTextures* m_pTextures;     // 108
    CRenderParticleTable* m_pRenderTable;       // 112
    char m_Bytes116[2580];
    CLevel* m_pLevel;           // 2696
    int m_Word2700;
    matrix4 m_Camera;           // 2704
    int m_Advanced;             // 2768
    int m_Rendered;             // 2772
    int m_Word2776;
    int m_RenderedShared;       // 2780
    int m_DebugEmitters;        // 2784: counted by DePro_UpdateDebugAndProfileInfo
    char m_Bytes2788[14244];
    vector3 m_CollisionPoint;   // 17032
    char m_Bytes17044[8];
    float m_Planes[6][4];       // 17052
    int m_PlaneCount;           // 17148
    char m_Bytes17152[20];
    CActor* m_pHitActor;        // 17172
    char m_Bytes17176[296];
    CParticleSystemMemory* m_pMemory;   // 17472

    void RemoveListOne(CParticle* particle);
    int KillForPriority(int priority, int type, int wanted) __asm__("KillForPriority__15CParticleSystemFiii");
    int CheckPriorityBlockSpawning(int priority, int wanted) __asm__("CheckPriorityBlockSpawning__15CParticleSystemFii");
    // True if the sphere is completely behind one of the planes.
    int IsOutside(vector3 centre, float radius) const {
#define TEST_PLANE(n)                                                                                                  \
    if (m_PlaneCount <= n)                                                                                             \
        return 0;                                                                                                      \
    if (m_Planes[n][0] * centre.x + m_Planes[n][1] * centre.y + m_Planes[n][2] * centre.z + m_Planes[n][3] < -radius)  \
        return 1;
        TEST_PLANE(0)
        TEST_PLANE(1)
        TEST_PLANE(2)
        TEST_PLANE(3)
        TEST_PLANE(4)
        TEST_PLANE(5)
#undef TEST_PLANE
        return 0;
    }
};

struct CSpawnParticle;

struct x_bitset;
// Particles without physics, colour changes or children use only this part.
class CSimpleParticle {
public:
    float m_AnimationStart;     // 0
    int m_LastTexture;          // 4
    x_flags m_Flags;            // 8
    float m_SpawnTime;          // 12
    vector3 m_Position;         // 16
    float m_Roll;               // 28
    float m_RollSpeed;          // 32
    vector3 m_Velocity;         // 36
    vector3 m_Scale;            // 48
    x_color m_Color;            // 60
    float m_Float64;

    CSimpleParticle() __asm__("__ct__15CSimpleParticleFv");
    ~CSimpleParticle();

    vector3 CopyOfPosition() const { return m_Position; }
    const vector3& Position() const { return m_Position; }
    const vector3& Scale() const { return m_Scale; }
    void SetScale(const vector3& scale) { m_Scale = scale; }
    const vector3& Velocity() const { return m_Velocity; }
    void SetVelocity(const vector3& v) { m_Velocity = v; }
    void SetPosition(const vector3& position) { m_Position = position; }
};

class CParticle : public CSimpleParticle {
public:
    enum Flag {
        IsParticle = 1,
        HasParent = 4,
        Bounces = 8,
        IsPlaced = 16,
        HasExtraMatrix = 32,
        HasLocalMatrix = 64,
        Follow = 0x80,
        DidPhysics = 0x100,
        WaitForChildren = 0x200,
        IsHeld = 0x400,
        FollowsActor = 0x800,
        FollowsParent = 0x1000,
        HitGround = 0x2000,
        Bounced = 0x4000,
        IsReady = 0x8000,
        RenderDisabled = 0x10000,
        IsScaled = 0x20000,
        ColorDone = 0x40000,
        AlphaDone = 0x80000,
        AnimationDone = 0x100000,
        PlaysBackwards = 0x200000,
        InTrigger = 0x400000,
        IsTransparent = 0x800000,
        HasExtraScale = 0x1000000,
        IsAlive = 0x40000000
    };

    CPartDef* m_pDef;           // 68
    CParticleSystem* m_pSystem; // 72
    CEmit* m_pParent;           // 76
    float m_Lifetime;           // 80
    unsigned int m_EmitIndex;   // 84
    float m_EmitFraction;       // 88: 0 to 1 over the particles that were emitted together
    float m_FrameRate;          // 92
    int m_Texture;              // 96
    float m_PulseRandom;        // 100
    unsigned char m_StartRed, m_StartGreen, m_StartBlue;        // 104
    unsigned char m_EndRed, m_EndGreen, m_EndBlue;              // 107
    short m_Generation;         // 110: number of particles above this one
    float m_PulseStart;         // 112
    int m_Word116;
    matrix4 m_Base;             // 120
    int m_LastFrame;            // 184
    unsigned int m_GameSpecificData;    // 188
    float m_GravityScale;       // 192
    float m_Gravity;            // 196
    vector3 m_NewPosition;      // 200
    vector3 m_Force;            // 212
    radian3f m_Rotation;        // 224
    float m_Float236;
    float m_Float240;
    vector3 m_Move;             // 244: the part of the move that is still to do
    float m_TimeScale;          // 256
    float m_Age;                // 260
    float m_EffectiveTime;      // 264: age after the time scale and formula, -1 when it must be made again
    vector3 m_ExtraScale;       // 268
    void* m_pSwoosh;            // 280
    matrix4* m_pSharedMatrix;   // 284
    matrix4 m_ExtraMatrix;      // 288
    matrix4 m_LocalMatrix;      // 352
    CPrevList* m_pPrevList;     // 416
    CParticle* m_pPrevRoot;     // 420
    CParticle* m_pNextRoot;     // 424
    CParticle* m_pPrevPriority; // 428
    CParticle* m_pNextPriority; // 432
    CParticle* m_pPrevRender;   // 436
    CParticle* m_pNextRender;   // 440
    CSounds* m_pSounds;         // 444
    CParentAlign* m_pParentAlign; // 448
    // 452: virtual table

    CParticle();
    virtual ~CParticle();
    virtual void SetGameSpecificData(unsigned int data);
    virtual void SetRenderDisabled(int disabled);
    virtual void TellActorWeDied();
    virtual void DePro_UpdateDebugAndProfileInfo();
    virtual void Validate();
    virtual int DePro_GetTypeOfParticle();
    virtual void Virtual64(int* simpleParticles, int* particles, int* emitters, int* simpleEmitters);  // counts them
    virtual void Render();
    virtual void Advance(float time);
    virtual void Remove();
    virtual void Delete();
    virtual void CheckRemove();
    virtual void Spawn(const CSpawnParticle& spawn);
    virtual int GetChildCount();
    virtual int GetEmittedCount();
    virtual CActor* GetActorFromRoot() const;
    virtual CActor* GetActor();
    virtual int IsFollowingActor();
    virtual void LoadSound(const void* info, int id);
    virtual void SetSounds(CSounds* sounds);

    void RemoveParticleReferences();
    int ClipToCollisionSurface();
    void UpdateEffectiveTime();
    void UpdateAlpha();
    void UpdateColor();
    int AdvanceColorSingle(float time, int first, int second, int third);
    void UpdateScale();
    void AdvancePhysics(float time, const matrix4* base, const vector3* offset);
    int SetNewPhyPos(float time);
    void BounceEvent(const CCollision* collision, float a, float b);
    void BouncePhysics(const CCollision* collision, float a, float b, float& c);
    void AdvanceBaseNotFollow(int& changed);
    void AdvanceBaseFollow(int& changed, const matrix4& base);
    void AdvanceBaseFollowActor(int& changed);
    void SetupAnimation();
    void UpdateAnimation();
    void ApplyFormulas(CPartDef* def, matrix4& matrix);
    unsigned int CountSiblings() const;
    void Place(const vector3& position, const radian3f& angles, float scale);
    void Setup_ParentAlign();
    void AlignDirection();
    int CollideNonBounce();
    void KillButWaitForChildren();
    int Direction(vector3& direction);
    void SetEmitIndex(unsigned int index);
    void AddVelocity(const vector3& velocity);
    void SetIsAlive(int alive);
    void TellSwooshWeDied();
    vector2 Rotate2D(float x, float y, float s, float c);
    void Align(matrix4& result, const matrix4& base);
    void AlignCamera(matrix4& result, const matrix4& base);
    void AlignAxis(matrix4& result, const matrix4& base);
    void AlignCameraUp(matrix4& result, const matrix4& base);
    void AlignFlat(matrix4& result, const matrix4& base);
    void AlignFlatDown(matrix4& result, const matrix4& base);
    void AlignBase(matrix4& result, const matrix4& base);
    void AlignParent1(matrix4& result, const matrix4& base);
    void AlignParent2(matrix4& result, const matrix4& base);
    void AlignWorld(matrix4& result, const matrix4& base);
    void AlignDefault(matrix4& result, const matrix4& base);
    vector3 CameraPosition() const;
    CLevel* Level() const;
    void RotateZ(matrix4& result, float angle);
    void RotateY(matrix4& result, float angle);
    int GetTrackingId() const;
    void SetTrackingId(int id);
    CParticle* GetRoot() const;
    void RenderOne(matrix4& matrix);

    bool Is(Flag flag) const { return m_Flags.IsSet(flag); }
    int Texture() {
        if (!Is(AnimationDone))
            UpdateAnimation();
        return m_Texture;
    }
    void SetColor(unsigned char r, unsigned char g, unsigned char b) {
        m_Color.r = r;
        m_Color.g = g;
        m_Color.b = b;
    }
    void SetNewPosition(const vector3& position) { m_NewPosition = position; }
    void SetForce(const vector3& force) { m_Force = force; }
    void SetExtraMatrix(const matrix4& matrix) { m_ExtraMatrix = matrix; }
    void StopMoving() {
        m_Move.Zero();
        m_Velocity.Zero();
        m_Force.Zero();
        m_Gravity = 0.0f;
        m_Float236 = 0.0f;
        m_Float240 = 0.0f;
        m_RollSpeed = 0.0f;
    }
    const vector3& NewPosition() const { return m_NewPosition; }
    const matrix4& Base() const { return m_Base; }
    const vector3& Force() const { return m_Force; }
    void SetAngles(const radian3f& angles) { m_Rotation = angles; }
    void SetMove(const vector3& move) { m_Move = move; }
    const radian3f& Angles() const { return m_Rotation; }
    CParticleSystem* System() const { return m_pSystem; }
    CRenderParticleTable* RenderTable() const { return m_pSystem->m_pRenderTable; }
    int AbsoluteTexture(const CPartDef* def) { return def->m_BaseTexture + Texture(); }
    void SetAge(float age) {
        m_Age = age;
        if (m_Age < 0.0f)
            m_Age = 0.0f;
        m_EffectiveTime = -1.0f;
    }
    // How far the particle fell because of gravity alone.
    float FallDistance(float age) const {
        float distance = m_Gravity * 0.5f;
        distance *= age;
        distance *= age;
        return distance;
    }
    float Lifetime() const { return m_Lifetime; }
    float EffectiveTime() {
        if (m_EffectiveTime < 0.0f)
            UpdateEffectiveTime();
        return m_EffectiveTime;
    }
#define EVALUATE_FORMULA(what)                                                                                         \
    float EvaluateFormula##what() {                                                                                    \
        CParticleFormulaHandler::SetParticle(this, m_Age);                                                                                          \
        int used;                                                                                                      \
        if (m_pDef->m_p##what##Function)                                                                               \
            return m_pDef->m_p##what##Function();                                                                      \
        return CParticleFormulaHandler::Evaluate(m_pDef->m_##what##Formula, &used);                                    \
    }
    EVALUATE_FORMULA(Time)
    EVALUATE_FORMULA(Alpha)
    EVALUATE_FORMULA(XScale)
    EVALUATE_FORMULA(YScale)
    EVALUATE_FORMULA(ZScale)
    EVALUATE_FORMULA(XRot)
    EVALUATE_FORMULA(YRot)
    EVALUATE_FORMULA(ZRot)
    EVALUATE_FORMULA(X)
    EVALUATE_FORMULA(Y)
    EVALUATE_FORMULA(Z)
#undef EVALUATE_FORMULA
};

class CGame {
public:
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");
};
struct CDebug {
    void Print(int level, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

extern "C" {
extern CGame* _g_Game;
extern CDebug lbl_80309C00;
void SwooshWeDied__FP13CSwooshSystemP7CSwoosh(void* system, void* swoosh);
void* SwooshNew__FP13CSwooshSystemPCcP7vector3PfP7vector3fP6CActor(void* system, const char* name, const vector3* position,
                                                                     const float* angle, const vector3* scale, float time,
                                                                     CActor* actor) __asm__("SwooshNew__FP13CSwooshSystemPCcP7vector3PfP7vector3fP6CActor");
void Trigger__6CLinksFsR6CLevelP9CParticlePCv(CLinks* links, short cause, CLevel* level, CParticle* particle, const void* data);
}

#endif
