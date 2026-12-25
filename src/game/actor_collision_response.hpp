#ifndef GAME_ACTOR_COLLISION_RESPONSE_HPP
#define GAME_ACTOR_COLLISION_RESPONSE_HPP

// CActor and its parts, as the unit actor_collision_response uses them.
// The class names and most function names are from the PS2 build. INFERRED: the member names. A name such as m_item8 or Slot12
// only tells the place: the byte offset, or the number of the virtual function.

extern "C" {
float x_cos__Ff(float);
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_ModAngle__Ff(float angle);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
int x_memcmp__FPCvT0i(const void* a, const void* b, int size);
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetAll(float value) { x = y = z = value; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    vector3& operator*=(const vector3& v) {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }
    vector3 operator-() const { return vector3(-x, -y, -z); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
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
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = LengthSquared();
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float bigX = x * 1e6f;
        float bigY = y * 1e6f;
        float bigZ = z * 1e6f;
        square = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(bigX * scale, bigY * scale, bigZ * scale);
            return 1;
        }
        return 0;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& v, float s) { return vector3(v.x * s, v.y * s, v.z * s); }
inline vector3 operator/(const vector3& a, const vector3& b) { return vector3(a.x / b.x, a.y / b.y, a.z / b.z); }
inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline int operator!=(const vector3& a, const vector3& b) {
    int isDifferent = 1;
    if (a.x == b.x && a.y == b.y)
        isDifferent = a.z != b.z;
    return isDifferent;
}
inline bool operator==(const vector3& a, const vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
inline float Absolute(float value) { return value < 0.0f ? (float)-value : value; }

struct sphere {
    vector3 m_center;
    float m_radius;
    void Zero() __asm__("Zero__6sphereFv");
};
struct quaternion {
    float x, y, z, w;

    quaternion() {}
    quaternion(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    // Three angles
    quaternion(const vector3& angles) : x(0.0f), y(0.0f), z(0.0f), w(1.0f) { SetAngles(angles); }
    // An angle around an axis
    quaternion(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
    void SetAngles(const vector3& angles) __asm__("__ct__10quaternionFRC7radian3");
    float Length() const __asm__("Length__10quaternionCFv");
    void Normalize() {
        float scale = 1.0f / Length();
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
    }
    quaternion operator*(const quaternion& q) const {
        quaternion result;
        result.w = w * q.w - x * q.x - y * q.y - z * q.z;
        result.x = w * q.x + x * q.w + y * q.z - z * q.y;
        result.y = w * q.y + y * q.w + z * q.x - x * q.z;
        result.z = w * q.z + z * q.w + x * q.y - y * q.x;
        return result;
    }
};

struct matrix4 {
    float M[4][4];

    void Identity() {
        M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = M[2][0] = M[2][1] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    void ClearTranslation() {
        M[0][3] = M[1][3] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[3][3] = 1.0f;
    }
    void SetTranslation(const vector3& v) {
        M[3][0] = v.x;
        M[3][1] = v.y;
        M[3][2] = v.z;
    }
    void Scale(const vector3& scale) {
        M[0][0] *= scale.x;
        M[0][1] *= scale.y;
        M[0][2] *= scale.z;
        M[1][0] *= scale.x;
        M[1][1] *= scale.y;
        M[1][2] *= scale.z;
        M[2][0] *= scale.x;
        M[2][1] *= scale.y;
        M[2][2] *= scale.z;
        M[3][0] *= scale.x;
        M[3][1] *= scale.y;
        M[3][2] *= scale.z;
    }
    void SetupEulerRotate(const vector3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.x, sx, cx);
        x_sincos__FfRfRf(angles.y, sy, cy);
        x_sincos__FfRfRf(angles.z, sz, cz);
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
        ClearTranslation();
    }
    void SetupRotate(const quaternion& q) {
        float x2 = 2.0f * q.x, y2 = 2.0f * q.y, z2 = 2.0f * q.z;
        float xw = x2 * q.w, yw = y2 * q.w, zw = z2 * q.w;
        float xx = x2 * q.x, xy = y2 * q.x, xz = z2 * q.x;
        float yy = y2 * q.y, yz = z2 * q.y, zz = z2 * q.z;
        M[0][0] = 1.0f - (yy + zz);
        M[1][0] = xy - zw;
        M[2][0] = xz + yw;
        M[0][1] = xy + zw;
        M[1][1] = 1.0f - (xx + zz);
        M[2][1] = yz - xw;
        M[0][2] = xz - yw;
        M[1][2] = yz + xw;
        M[2][2] = 1.0f - (xx + yy);
        M[3][0] = M[3][1] = M[3][2] = M[0][3] = M[1][3] = M[2][3] = 0.0f;
        M[3][3] = 1.0f;
    }
    inline matrix4& operator*=(const matrix4& other);
    inline void PreMultiply(const matrix4& other);
    void Rotate(const vector3& v, vector3& out) const {
        float x = v.x, y = v.y, z = v.z;
        out.x = M[0][0] * x + M[1][0] * y + M[2][0] * z;
        out.y = M[0][1] * x + M[1][1] * y + M[2][1] * z;
        out.z = M[0][2] * x + M[1][2] * y + M[2][2] * z;
    }
    void Transform(const vector3& v, vector3& out) const {
        float x = v.x, y = v.y, z = v.z;
        out.x = M[0][0] * x + M[1][0] * y + M[2][0] * z + M[3][0];
        out.y = M[0][1] * x + M[1][1] * y + M[2][1] * z + M[3][1];
        out.z = M[0][2] * x + M[1][2] * y + M[2][2] * z + M[3][2];
    }
    vector3 Translation() const { return vector3(M[3][0], M[3][1], M[3][2]); }
    // Inverse of a matrix with rotation, scale and translation.
    bool InvertSRT() {
        matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;
        if (Absolute(Determinant) < 0.0001f)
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
inline void matrix4::PreMultiply(const matrix4& other) {
    matrix4 product;
    fn_802213BC(&product, &other, this);
    *this = product;
}

class CActor;
class CCollision;
class CMesh;

// Takes the first word of a class that has it as base
class CGameClassAllocator {
public:
    static void* operator new(unsigned int size) __asm__("__nw__19CGameClassAllocatorUi");
    static void operator delete(void* object) __asm__("__dl__19CGameClassAllocatorPv");
};

namespace x_std {
const float& min(const float& a, const float& b) __asm__("fn_0x8022DBB4");
const float& max(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");

class string {
public:
    string() : m_data(m_EmptyData) {}
    string(const string& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    unsigned int size() const { return reinterpret_cast<const unsigned int*>(m_data)[-2]; }
    bool empty() const { return size() == 0; }
    const char* c_str() const { return m_data; }
    ~string() {
        if (m_data != m_EmptyData)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    string& operator=(const string& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");

private:
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    char* m_data;
    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
};

template <class T>
struct vector {
    unsigned int size() const { return m_last - m_first; }
    bool empty() const { return size() == 0; }
    T& operator[](int i) { return m_first[i]; }
    const T& operator[](int i) const { return m_first[i]; }

    int m_allocator;
    T* m_first;
    T* m_last;
    T* m_end;
};
}

// Owns an object made with new.
template <class T>
class OwnedPtr {
public:
    OwnedPtr() : m_object(0) {}
    ~OwnedPtr() { delete m_object; }
    int IsSet() const { return m_object ? 1 : 0; }
    bool IsNull() const { return m_object == 0; }
    // The negation of IsNull as its own function: the compiler keeps two more instructions for it until the loop pass.
    bool IsValid() const { return !IsNull(); }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }
    T& operator*() const { return *m_object; }
    operator T*() const { return m_object; }
    void Set(T* object) {
        delete m_object;
        m_object = object;
    }
    T* Release() {
        T* object = m_object;
        m_object = 0;
        return object;
    }

private:
    T* m_object;
};

// x_std::safe_ptr<CActor>: becomes 0 when the actor is deleted
class ActorRef {
public:
    ActorRef() __asm__("__t8safe_ptr1Z6CActor");
    ~ActorRef() __asm__("_._t8safe_ptr1Z6CActor");
    ActorRef& operator=(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
    int IsSet() const { return m_words[2] ? 1 : 0; }
    bool IsNull() const { return m_words[2] == 0; }
    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");

private:
    void* m_words[3];
};
// The head of the list of the references to an actor
class SafePtrTarget {
public:
    SafePtrTarget() : m_previous(this), m_next(this) {}
    ~SafePtrTarget();

private:
    void* m_previous;
    void* m_next;
};

struct CPhysics {
    int m_word0;
    float m_mass;        // 4
    float m_inverseMass; // 8
    float m_gravity;     // 12
    float m_maxSpeed;    // 16
    float m_friction;    // 20
    float m_elasticity;  // 24
    vector3 m_velocity;  // 28
    vector3 m_force;     // 40
    vector3 m_lastForce; // 52

    // A larger mass means: cannot be moved
    static float InfiniteMass() { return 1e30f; }
    int HasMass() const { return m_mass > 0.0f && m_mass < InfiniteMass(); }
    void Accelerate(float time) {
        m_velocity.x += m_force.x * time * m_inverseMass;
        m_velocity.y += m_force.y * time * m_inverseMass;
        m_velocity.z += m_force.z * time * m_inverseMass;
        m_lastForce = m_force;
        m_force.SetAll(0.0f);
    }
    void SetMass(float mass) __asm__("SetMass__13CBasicPhysicsFf");
    void CorrectSpeed() __asm__("CorrectSpeed__13CBasicPhysicsFv");
};
class CFloatingPhysics : public CGameClassAllocator {
public:
    float m_value4;  // 4
    char pad8[12];
    float m_depth;   // 20
    float m_value24; // 24
};
class CAngularPhysics : public CGameClassAllocator {
public:
    int IsEmpty() const __asm__("IsEmpty__15CAngularPhysicsCFv");

    vector3& EditTorque() { return m_torque; }

    void Update(const vector3& angles, float time) __asm__("Update__15CAngularPhysicsFRC7radian3f");

    vector3 m_inertia;  // 4: 0 for an axis that does not turn
    char pad16[48];
    vector3 m_spin;     // 64
    vector3 m_torque;   // 76
};
// The functions of the current mode of an actor
struct ModeStep {
    int (*m_function)(CActor*);
};
struct ModeState {
    char pad0[12];
    void (*m_update)(CActor*); // 12
};
struct ModeInfo {
    char pad0[12];
    unsigned int m_flags; // 12
    int HasFlag(int flag) const { return (m_flags & flag) ? 1 : 0; }
};
class CActorMode {
public:
    static void operator delete(void* object) __asm__("__dl__10CActorModeFPv");

    char pad0[8];
    ModeState* m_state;     // 8
    ModeInfo* m_info;       // 12
    float m_time;           // 16
    ModeStep* m_firstStep;  // 20
    ModeStep* m_step;       // 24
};
class CLinks {
public:
    ~CLinks();
};
class CActorDrawInfo {
public:
    ~CActorDrawInfo();
    int IsEmpty() const __asm__("IsEmpty__14CActorDrawInfoCFv");
};
class CActorUpdateInfo {
public:
    CActorUpdateInfo();
    int m_words[3];
};
class CActorMotion : public CGameClassAllocator {
public:
    int HasFlag(int flag) const { return (m_flags & flag) ? 1 : 0; }

    int m_flags;     // 4
    int m_words8[7];
    float m_speed;   // 36
    float m_value40; // 40
    int m_words44[3];
};
class CMicrophone;
class CSounds {
public:
    void Update(const CMicrophone* microphone, CActor* actor) __asm__("Update__7CSoundsFPC11CMicrophoneP6CActor");
    ~CSounds();
};
class CActorHealth : public CGameClassAllocator {
public:
    float m_health; // 4
};
struct TimerVector : x_std::vector<float> {
    bool IsEmpty() const { return m_last <= m_first; }
    ~TimerVector();
};
class CActorTimers : public CGameClassAllocator {
public:
    float m_hold;         // 4
    float m_hide;         // 8
    float m_time;         // 12
    TimerVector m_timers; // 16
};
class CRegion {
public:
    void ApplyTo(CActor& actor, float time, vector3& gravity, float scale) __asm__("ApplyTo__7CRegionFR6CActorfR7vector3f");
};
// x_std::list<safe_ptr<CActor> >
class ActorList {
public:
    struct Node {
        Node* m_next;
        Node* m_previous;
        ActorRef m_actor; // 8
    };
    struct iterator {
        Node* m_node;
        ActorRef& operator*() const { return m_node->m_actor; }
        iterator& operator++() {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return m_node != other.m_node; }
    };
    int size() const __asm__("size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    // The variable arguments are only for the calling convention of the retail code.
    iterator begin(...) __asm__("begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    iterator end(...) __asm__("SetThickness__4CFogPc"); // the linker merged both
};
class CActorAssociates {
public:
    ~CActorAssociates();
    char pad0[4];
    ActorRef m_carrier;    // 4
    ActorRef m_actor16;    // 16
    CActor* m_nextPassenger;  // 28: of the same carrier
    CActor* m_firstPassenger; // 32
    char pad36[24];
    ActorList m_regions;   // 60
};
class CActorActivity {
public:
    int m_word0;
    int m_isActive; // 4
    float m_value8;
    float m_value12;
    float m_value16;
    int m_item20;   // 20
    char pad24[44];
    int m_count68;  // 68

    void Consider(const CCollision& collision) __asm__("Consider__11CGroundInfoFRC10CCollision");
};
class CPathFollower {
public:
    int m_isOn; // 0
    char pad4[20];
    int m_node;    // 24
    int m_segment; // 28
    char pad32[20];
    // 52: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    virtual ~CPathFollower();
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12)
    virtual int IsMoving() const;       // 13
    SLOT(14) SLOT(15) SLOT(16) SLOT(17)
    virtual void Stop(int);             // 18
    SLOT(19)
    virtual void Leave(CActor* actor);  // 20
    SLOT(21)
    virtual void Update(CActor* actor, float time, const vector3* offset); // 22
#undef SLOT
};
class CBounceBehaviour {
public:
    int Bounce(CActor& actor, CActor& target, const CCollision& collision) __asm__("Bounce__16CBounceBehaviourFR6CActorR6CActorRC10CCollision");
    int BounceConst(CActor& actor, CActor& target, const CCollision& collision) const __asm__("Bounce__16CBounceBehaviourCFR6CActorR6CActorRC10CCollision");
    int IsReady() const { return m_timeLeft <= 0.0f; }
    int Targets(int kinds) const { return (kinds & m_targetKinds) ? 1 : 0; }

    char pad0[96];
    int m_targetKinds; // 96
    char pad100[12];
    float m_timeLeft; // 112
};
class CDamageBehaviour {
public:
    int DoesDamageTo(const CActor& target) const __asm__("DoesDamageTo__16CDamageBehaviourCFRC6CActor");
    void Apply(CActor& actor, CActor& target, float time) __asm__("Apply__16CDamageBehaviourFR6CActorR6CActorf");
};
class CPlatformBehaviour {
public:
    int Sags() const { return m_sagType ? 1 : 0; }
    int HasTipType() const { return m_tipType ? 1 : 0; }
    int HasWord188() const { return m_word188 ? 1 : 0; }
    float TipX() const { return m_tipX; }
    float TipZ() const { return m_tipZ; }
    int Tips() const { return HasTipType() || HasWord188(); }

    int m_isHeld;        // 0
    int m_word4;
    vector3 m_position;  // 8
    vector3 m_angles;    // 20
    char pad32[32];
    vector3 m_start;     // 64
    int m_sagType;       // 76
    char pad80[36];
    float m_sag;         // 116
    char pad120[12];
    int m_tipType;       // 132
    char pad136[36];
    float m_tipZ;        // 172
    char pad176[12];
    int m_word188;       // INFERRED: also about tipping
    char pad192[36];
    float m_tipX;        // 228
};
// Turns an actor from its movement
class CAutoSpin {
public:
    void Update(CActor& actor, float time, const vector3& movement) __asm__("Update__9CAutoSpinFR6CActorfRC7vector3");
    int HasWord4() const { return m_word4 ? 1 : 0; }
    int HasWord20() const { return m_word20 ? 1 : 0; }
    int HasWord36() const { return m_word36 ? 1 : 0; }

    int m_word0;
    int m_word4;
    char pad8[12];
    int m_word20;
    char pad24[12];
    int m_word36;
};
// Turns an actor around an axis
struct CRotor {
    vector3 m_axis;
    float m_speed; // 12
};
class CActorSpecialties {
public:
    ~CActorSpecialties();
    int Reduce() __asm__("Reduce__17CActorSpecialtiesFv");
    void RemoveFollower() {
        delete m_follower;
        m_follower = 0;
    }
    vector3* TurnTimes() const { return m_turnTimes; }
    CAutoSpin* AutoSpin() const { return m_autoSpin; }
    CActorActivity* Item8() const { return m_item8; }
    CActorActivity* GroundInfo() const { return m_groundInfo; }
    int HasGroundInfo() const { return m_groundInfo ? 1 : 0; }
    CPathFollower* Follower() const { return m_follower; }
    CPlatformBehaviour* Platform() const { return m_platform; }
    CBounceBehaviour* Bouncer() const { return m_bouncer; }
    CDamageBehaviour* Damager() const { return m_damager; }

    int m_word0;
    vector3* m_turnTimes;          // 4: the time of one turn around each axis, or 0
    CActorActivity* m_item8;       // 8
    CActorActivity* m_groundInfo;  // 12
    char pad16[16];
    CRotor* m_rotor;               // 32
    CPathFollower* m_follower;     // 36
    CFloatingPhysics* m_object40;  // INFERRED: a value at 4 is all that is known
    CBounceBehaviour* m_bouncer;   // 44
    CDamageBehaviour* m_damager;   // 48
    char pad52[8];
    int m_path;                    // 60: the identifier
    char pad64[8];
    CPlatformBehaviour* m_platform; // 72
    CAutoSpin* m_autoSpin;          // 76
};
class CMachineConnection {
public:
    ~CMachineConnection();
    char pad0[208];
    ActorRef m_driver; // 208
};
struct ConnectionVector : x_std::vector<CMachineConnection*> {
    void pop_back() __asm__("sym_pop_back_connection");
    CMachineConnection*& back() { return *(m_last - 1); }
    bool IsEmpty() const { return m_last <= m_first; }
    int HasItems() const { return m_last > m_first; }
};
class CActorChannelConnections {
public:
    ~CActorChannelConnections();
    int m_word0;
    ActorRef m_holder; // 4
    ConnectionVector m_word16;      // 16
    ConnectionVector m_connections; // 32
};
class CPath;
class CPaths {
public:
    CPath* PathWithId(int id) const __asm__("PathWithId__6CPathsCFi");
};
class CActorTypeInfo {
public:
    char pad0[176];
    vector3 m_scale;    // 176
    char pad188[40];
    x_std::string m_name228;
};
// Walks through the links of an actor that react to an event
class CLinkCauseIterator {
public:
    CLinkCauseIterator() : m_links(0), m_current(0) {}

private:
    const CLinks* m_links;
    short m_cause;
    int m_word8;
    const void* m_current; // 12
};
class CTimeEvents {
public:
    ~CTimeEvents();
    void UpdateAnimationEvents(CActor& actor, int animation, float from, float to) __asm__("sym_UpdateAnimationEvents");
};
class CLevel;
class CPendingLinkEvents {
public:
    ~CPendingLinkEvents();
    void Update(CLevel* level, float time, CActor* actor) __asm__("Update__18CPendingLinkEventsFfR6CLevelP6CActor");
    bool IsEmpty() const { return m_last <= m_first; }

    int m_word0;
    char* m_first;
    char* m_last;
};
class CPendingObject480 {
public:
    ~CPendingObject480();
    void Update(float time) __asm__("Update__21CRechargingLinkCausesFf");
    bool IsEmpty() const { return m_last <= m_first; }

    int m_word0;
    char* m_first;
    char* m_last;
};
class CActorJoystickInfo {
public:
    ~CActorJoystickInfo();
    char pad0[8];
    int m_player;       // 8
    int m_updateNumber; // 12
};

class CCollisionOctree;
struct OctreeHolder {
    int m_word0;
    CCollisionOctree* m_octree; // 4
};
class COctreeSource {
public:
    char pad0[72];
    // 72: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual OctreeHolder* Holder(int number); // 4
};
class CMesh {
public:
    char pad0[88];
    // 88: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1)
    virtual int Animation() const;     // 20
    SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31)
    virtual int HasEnded() const;      // 32
    SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38)
    virtual void GetSphere(sphere& out) const; // 39
#undef SLOTS
#undef SLOT
};
class CActorGeometry {
public:
    CMesh* Mesh() const { return m_mesh; }
    OctreeHolder* Holder() const { return m_source->Holder(m_number); }

    int m_word0;
    CMesh* m_mesh;           // 4
    int m_word8;
    int m_number;            // 12
    COctreeSource* m_source; // 16
    char pad20[16];
    int m_word36;
    char pad40[12];
    // 52: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Advance(float* from, float* to); // 3
};

class CCollisionPart {
public:
    struct Attributes {
        vector3 m_offset;            // 0
        vector3 m_vector12;          // 12
        unsigned short m_half24;     // 24
        unsigned short m_half26;     // 26
        unsigned char m_byte28;      // 28
        unsigned char m_flags;       // 29
        int m_word32;                // 32
        x_std::string m_name;        // 36
    };
    int HasFlag(int flag) const { return (m_attributes.m_flags & flag) ? 1 : 0; }

    int m_word0;
    Attributes m_attributes; // 4
    char pad44[5];
    unsigned char m_isSolid;   // 49
    char pad50[2];
    // 52: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh(); // 3
};
class COctreeCollisionPart : public CCollisionPart, public CGameClassAllocator {
public:
    COctreeCollisionPart(const CCollisionOctree* octree);
};
class CCollisionGeometry {
public:
    ~CCollisionGeometry();
    CCollisionPart* AddPart(CCollisionPart* part) __asm__("AddPart__18CCollisionGeometryFP14CCollisionPart");

    int m_word0;
    float m_radius;                         // 4
    x_std::vector<CCollisionPart*> m_parts; // 8
};

class CMaterial {
public:
    char pad0[16];
    float m_friction;            // 16: negative when the actor decides
    char pad20[16];
    CBounceBehaviour* m_bouncer; // 36
    int m_word40;
    // 44: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void HandleTouch(CActor* target, CActor* source); // 3
};
class CCollision {
public:
    vector3 LeftOverMovement() const __asm__("LeftOverMovement__10CCollisionCFv");
    vector3 UnitTangent() const __asm__("UnitTangent__10CCollisionCFv");
    vector3 FaceNormal() const __asm__("FaceNormal__10CCollisionCFv");
    void GetLeftOverMovement(vector3& movement) const __asm__("GetLeftOverMovement__10CCollisionCFR7vector3");

    char pad0[20];
    float m_fraction;       // 20
    vector3 m_touchPoint;   // 24
    vector3 m_normal;       // 36
    CActor* m_source;       // 48
    CActor* m_target;       // 52
    vector3 m_start;        // 56
    vector3 m_movement;     // 68
    CMaterial* m_material;  // 80
    int m_materialTypes;    // 84
    int m_targetVertex;     // 88
    int m_targetEdge;       // 92
    int m_sourcePart;       // 96
    int m_targetPart;       // 100
};
class CCollisionResponse {
public:
    int m_movesLeft; // 0
    int m_flag;      // 4
};

class CLevel {
public:
    const CMicrophone* Microphone(int number) const __asm__("Microphone__6CLevelCFi");

    char pad0[52];
    vector3 m_gravity;       // 52
    float m_friction;        // 64
    float m_elasticity;      // 68
    char pad72[136];
    CPaths* m_paths;         // 208
    char pad212[180];
    int m_updateNumber;      // 392
    char pad396[40];
    const CCollision* m_collision; // 436: that is handled now
};
struct CameraSettings {
    char pad0[32];
    float m_value32;
    float m_value36;
    float m_value40;
};
struct CPauseInfo {
    char pad0[8];
    int m_players; // 8: one bit for each
    int HasPlayer(int player) const { return m_players & (1 << player); }
};
struct CGame {
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");

    char pad0[132];
    float m_timeStep;           // 132
    char pad136[20];
    CameraSettings* m_settings; // 156
    char pad160[52];
    CPauseInfo* m_pause;        // 212
};
extern CGame* _g_Game;

// A rotation as angles or as a quaternion
struct CSchizoRotation {
    CSchizoRotation() : m_isQuaternion(0) { m_angles.Set(0.0f, 0.0f, 0.0f); }
    static vector3 BuildAngles(const quaternion& rotation) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");
    vector3 Angles() const {
        if (m_isQuaternion)
            return BuildAngles(m_quaternion);
        return m_angles;
    }

    // Changes a quaternion to angles first.
    vector3& EditAngles() {
        if (m_isQuaternion) {
            m_isQuaternion = 0;
            m_angles = BuildAngles(m_quaternion);
        }
        return m_angles;
    }
    void SetAngles(float x, float y, float z) { EditAngles().Set(x, y, z); }
    quaternion CopyOfQuaternion() const { return m_quaternion; }

    void Set(const quaternion& rotation) {
        m_isQuaternion = 1;
        m_quaternion = rotation;
    }
    int IsQuaternion() const { return m_isQuaternion; }
    void CopyAngles(vector3& angles) const { angles = m_angles; }
    quaternion Quaternion() const {
        if (m_isQuaternion)
            return m_quaternion;
        return quaternion(m_angles);
    }

    int m_isQuaternion;      // 0
    quaternion m_quaternion; // 4
    vector3 m_angles;        // 20
};

// The actors that belong to an actor
class CChildren {
public:
    CChildren() : m_first(0), m_last(0), m_count(0) {}
    void clear(bool deletes) __asm__("clear__41CInlineList_6CActor_18CActorSiblingLinks_Fb");
    unsigned int Count() const { return m_count; }
    CActor* First() const { return m_count ? m_first : 0; }

    CActor* m_first;
    CActor* m_last;
    int m_count;
};
struct UpdateFunctions {
    struct Allocator {
        Allocator() {}
    };
    struct Item {
        int m_priority;
        void (*m_function)(CActor&, float);
    };
    UpdateFunctions(const Allocator& allocator = Allocator());
    ~UpdateFunctions();
    Item* begin() const { return m_first; }
    Item* end() const { return m_last; }

    int m_word0;
    Item* m_first; // 4
    Item* m_last;  // 8
    int m_word12;
};
struct OwnedParticles {
    struct Allocator {
        Allocator() {}
    };
    OwnedParticles(const Allocator& allocator = Allocator());
    ~OwnedParticles();
    int m_words[5];
};

// Memory for the collisions of one update
class CCollisionSubspace {
public:
    struct Pool {
        Pool() {
            m_first = m_memory;
            m_next = m_memory;
            m_end = m_first + sizeof(m_memory);
        }
        char* m_first;
        char* m_next;
        char* m_end;
        char m_memory[4000];
    };
    char m_bounds[24];
    Pool m_pool; // 24
};

class CActor : public SafePtrTarget {
public:
    typedef void (*UpdateFunction)(CActor&, float);
    enum MatrixFlags { kScaled = 1, kRotated = 2, kOriented = 4, kMoved = 8 };

    void Initialize();
    vector3 WorldPosition(const vector3& position) const;
    vector3 UnscaledWorldPosition(const vector3& position) const;
    vector3 UnscaledWorldDirection(const vector3& direction) const;
    void GetWorldPosition(vector3& position) const;
    vector3 WorldDirection(const vector3& direction) const;
    vector3 LocalPosition(const vector3& position) const;
    vector3 UnscaledLocalPosition(const vector3& position) const;
    vector3 LocalDirection(const vector3& direction) const;
    vector3 UnscaledLocalDirection(const vector3& direction) const;
    vector3 XAxisInWorld() const;
    vector3 YAxisInWorld() const;
    vector3 ZAxisInWorld() const;
    void AddComplexCollisionGeometry();
    CActor* Child(unsigned int number) const __asm__("fn_800D2A54");
    void SetObjectToWorld(const matrix4& matrix);
    void SetHideTime(float time);
    void UpdatePath(float time);
    void Begin();
    void ReduceMemory();
    void SetupUpdateFunctions();
    void Setup();
    void Update(float time);
    int ShouldBeCarriedBy(const CActor& other, const CCollision& collision) const;
    void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);
    int HandleCollisionFromActor(CActor& other, const CCollision& collision);

    void SetActorTypeInfo(const CActorTypeInfo* info) __asm__("SetActorTypeInfo__6CActorFPC14CActorTypeInfo");
    void SetCarrier(CActor* carrier) __asm__("SetCarrier__6CActorFP6CActor");
    void GetShoved(const vector3& movement, CActor* source, const vector3* normal) __asm__("GetShoved__6CActorFRC7vector3P6CActorPC7vector3");
    void RemoveAllPassengers() __asm__("RemoveAllPassengers__6CActorFv");
    void RemoveAllRegions() __asm__("fn_800D6524");
    void SetParent(CActor* parent) __asm__("fn_800D18A0");
    void SetInventory(void* inventory) __asm__("SetInventory__6CActorFP10CInventory");
    void RemoveChannelDriver(const CActor* driver) __asm__("RemoveChannelDriver__6CActorFPC6CActor");
    void ResetModeInfo() __asm__("ResetModeInfo__6CActorFv");
    void ForceRefresh() __asm__("ForceRefresh__6CActorFv");
    void ResetScale() __asm__("ResetScale__6CActorFv");
    void SetCollision(float radius, int sphere) __asm__("SetCollision__6CActorFfi");
    void RefreshCollisionGeometry() __asm__("RefreshCollisionGeometry__6CActorFv");
    void SetPosition(const vector3& position) __asm__("SetPosition__6CActorFRC7vector3");
    void SuppressParticles(int suppress) __asm__("SuppressParticles__6CActorFi");
    void AddPublicSetting(int setting) __asm__("AddPublicSetting__6CActorFQ26CActor17PublicSettingType");
    void CreateModeTableLookup() __asm__("CreateModeTableLookup__6CActorFv");
    const char* GeometryFileName() const __asm__("GeometryFileName__6CActorCFv");
    int HasState(int state) const __asm__("fn_800D2358");
    int IsLive() const { return !HasState(0x4000) && m_isActive; }
    void UseGroundInfo(int use) __asm__("UseGroundInfo__6CActorFi");
    void UseItem8(int use) __asm__("UseStep__6CActorFi");
    int FindCause(short cause, CLinkCauseIterator& links) const __asm__("FindFirstCause__6CActorCFsR18CLinkCauseIterator");
    void Hold(float time) __asm__("Hold__6CActorFf");
    void RemovePassenger(CActor* passenger) __asm__("RemovePassenger__6CActorFP6CActor");
    void MoveWithStepping(CCollisionSubspace& subspace) __asm__("MoveWithStepping__6CActorFR18CCollisionSubspace");
    void MoveWithoutStepping(CCollisionSubspace& subspace) __asm__("MoveWithoutStepping__6CActorFR18CCollisionSubspace");
    void SetCollides(int collides) __asm__("SetCollides__6CActorFi");
    void Turn(const quaternion* rotation, const vector3* angles, CCollisionSubspace* subspace, int, CCollision* collision, int)
        __asm__("Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi");
    void AddAssociates() __asm__("AddAssociates__6CActor");
    void UpdateChildren(float time) __asm__("UpdateChildren__6CActorFf");
    void UpdateConnections(float time) __asm__("DriveMachineParts__6CActorFf");
    void UpdateRegions(CCollisionSubspace& subspace) __asm__("CheckRegions__6CActorFR18CCollisionSubspace");
    void AddTimers() __asm__("AddTimers__6CActorFv");
    void AddPhysics() __asm__("AddPhysics__6CActorFv");
    void SetUpdateGridPlacement() __asm__("SetUpdateGridPlacement__6CActorFv");
    void SetRenderGridPlacement() __asm__("SetRenderGridPlacement__6CActorFv");
    void SetGridPlacements() __asm__("SetGridPlacements__6CActorFv");
    void RefreshWorldSphere() __asm__("RefreshWorldSphere__6CActorFv");
    void AddUpdateFunction(int priority, UpdateFunction function) __asm__("AddUpdateFunction__6CActorFiPFR6CActorf_v");
    void Release() __asm__("Release__6CActorFv");
    int GroundInfoIsActive() const __asm__("GroundInfoIsActive__6CActorCFv");
    int JoystickTest1() const __asm__("JoystickIsActive__6CActorCFv");
    int JoystickTest2() const __asm__("JoysticksAreActive__6CActorCFv");
    int JoystickTest3() const __asm__("InUseJoysticksAreActive__6CActorCFv");
    const matrix4* Refresh() const __asm__("Refresh__6CActorCFv");
    CCollisionGeometry* Collision() const { return m_collision.Get(); }
    static const vector3 m_ZeroVector __asm__("m_ZeroVector__6CActor");
    static vector3 CopyOfZeroVector() { return m_ZeroVector; }
    struct Totals {
        int m_count, m_highest;
    };
    static Totals m_TotalCount __asm__("m_TotalCount__6CActor");

    void RefreshMatrices() const {
        if (m_isMatrixOld) {
            RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
            m_isMatrixOld = 0;
        }
    }
    const matrix4& ObjectToWorld() const {
        RefreshMatrices();
        return m_world;
    }
    const matrix4& WorldToObject() const {
        RefreshMatrices();
        return m_inverseWorld;
    }
    int HasKind(int kind) const { return (m_kinds & kind) ? 1 : 0; }
    int HasFlag(int flag) const { return (m_flags & flag) ? 1 : 0; }
    int HasOption(int option) const { return (m_options & option) ? 1 : 0; }
    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector; }
    vector3& EditVelocity() {
        if (!m_physics)
            AddPhysics();
        return m_physics->m_velocity;
    }
    CActorTimers& EditTimers() {
        if (m_timers.IsNull())
            AddTimers();
        return *m_timers;
    }
    void SetActive(int active) {
        int old = m_isActive;
        m_isActive = active;
        if (active != old) {
            if (active)
                SuppressParticles(0);
            else
                SuppressParticles(1);
        }
        if (m_timers.IsSet())
            EditTimers().m_hide = !active ? -1.0f : 0.0f;
        SetUpdateGridPlacement();
        SetRenderGridPlacement();
    }
    int IsHeld() const { return m_timers.IsSet() && m_timers->m_hold != 0.0f; }
    CActor* Holder() const { return m_connections.Get() ? static_cast<CActor*>(m_connections->m_holder) : 0; }
    CActor* Actor16() const { return m_associates.Get() ? static_cast<CActor*>(m_associates->m_actor16) : 0; }
    CActor* CheckedCarrier() const { return !m_associates.IsNull() ? static_cast<CActor*>(m_associates->m_carrier) : 0; }
    CActor* Carrier() const { return m_associates.Get() ? static_cast<CActor*>(m_associates->m_carrier) : 0; }
    ModeState* State() const { return m_mode.Get() ? m_mode->m_state : 0; }
    vector3& EditMove() { return m_move; }
    CMesh* Mesh() const { return m_geometry ? m_geometry->Mesh() : 0; }
    void UpdateTimeEvents(float from, float to) {
        CMesh* mesh = Mesh();
        m_timeEvents->UpdateAnimationEvents(*this, mesh->Animation(), from, to);
    }
    CPathFollower* PathFollower() const { return m_specialties.Get() ? m_specialties->Follower() : 0; }
    // These test the pointer through IsNull. The compiled code tells the spellings apart.
#define PART(type, name, member) \
    type* name() const { return m_specialties.IsNull() ? 0 : m_specialties->member; }
    PART(CPathFollower, CheckedPathFollower, m_follower)
    PART(CActorActivity, Item8, m_item8)
    PART(CPlatformBehaviour, CheckedPlatform, m_platform)
    PART(CBounceBehaviour, CheckedBouncer, m_bouncer)
    PART(CDamageBehaviour, CheckedDamager, m_damager)
    PART(vector3, TurnTimes, m_turnTimes)
    PART(CRotor, Rotor, m_rotor)
    PART(CFloatingPhysics, CheckedObject40, m_object40)
    PART(CPathFollower, NestedCheckedPathFollower, Follower())
#undef PART
    void SetMass(float mass) {
        if (!m_physics)
            AddPhysics();
        m_physics->SetMass(mass);
    }
    float FloatingValue24() const {
        if (m_floating.Get())
            return m_floating->m_value24;
        return 0.0f;
    }
    void SetScale(const vector3& scale) {
        m_scale.x = x_std::max(scale.x, 0.01f);
        m_scale.y = x_std::max(scale.y, 0.01f);
        m_scale.z = x_std::max(scale.z, 0.01f);
        m_isMatrixOld |= kScaled;
        RefreshWorldSphere();
    }
    float Friction() const { return m_physics ? m_physics->m_friction : 0.0f; }
    float Elasticity() const { return m_physics ? m_physics->m_elasticity : 0.0f; }
    float Mass() const { return m_physics ? m_physics->m_mass : 0.0f; }
    int HasMass() const { return m_physics && m_physics->HasMass(); }
    int Spins() const { return m_angularPhysics.IsSet(); }
    // More than five times as heavy as the other
    int Dominates(const CActor& other) const {
        int result;
        if (HasMass())
            result = other.HasMass() && HasFlag(512) && Mass() >= other.Mass() * 5.0f;
        else
            result = other.HasMass();
        return result;
    }
    int IsSolid() const { return HasFlag(128) && m_isActive && m_collision.IsSet(); }
    int CollidesWith(CActor& other) {
        return IsSolid() && other.IsSolid() && other.HasKind(m_mask540) && !HasKind(other.m_mask544 | other.m_word548) &&
               !other.HasKind(m_mask544 | m_word548) && (!HasOption(2) || AllowsCollision(&other)) &&
               (!other.HasOption(2) || other.AllowsCollision(this));
    }
    int IsUpdated() const { return !IsHeld() && (m_flags & 0x8000); }
    float Weight() const {
        if (HasMass())
            return Mass() * m_physics->m_gravity;
        return 0.0f;
    }
    CActor* FirstPassenger() const { return m_associates.Get() ? m_associates->m_firstPassenger : 0; }
    CActor* NextPassenger() const { return m_associates.IsValid() ? m_associates->m_nextPassenger : 0; }
    const vector3& Position() const { return m_sphere.m_center; }
    void MoveTo(const vector3& position) {
        m_isMatrixOld |= kMoved;
        m_sphere.m_center = position;
        SetGridPlacements();
    }
    CActorAssociates& EditAssociates() {
        if (!m_associates.Get())
            AddAssociates();
        return *m_associates;
    }
    int IsImmovable() const { return !m_physics || m_physics->m_inverseMass == 0.0f; }
    int IsMovable() const { return !IsHeld() && !IsImmovable(); }
    ModeInfo* CheckedModeInfo() const { return m_mode.IsNull() ? 0 : m_mode->m_info; }
    int ModeHasFlag(int flag) const { return CheckedModeInfo() && CheckedModeInfo()->HasFlag(flag); }
    int Falls() const { return (m_flags & 4) && (!Mesh() || !ModeHasFlag(2)); }
    int HasGroundInfo() const { return m_specialties.IsSet() && m_specialties->HasGroundInfo(); }
    int IsOnGround() const { return m_specialties.IsSet() && m_specialties->HasGroundInfo() && GroundInfoIsActive(); }
    int RegionCount() const { return m_associates.Get() ? m_associates->m_regions.size() : 0; }
    vector3* GetTurnTimes() const { return m_specialties.Get() ? m_specialties->TurnTimes() : 0; }
    int IsInvisible() const { return m_geometry ? m_geometry->m_word36 : GeometryFileName()[0] == 0; }
    int PathIdentifier() const { return m_specialties.IsNull() ? 0 : m_specialties->m_path; }
    CActorActivity* GroundInfo() const { return m_specialties.Get() ? m_specialties->GroundInfo() : 0; }
    CAutoSpin* AutoSpin() const { return m_specialties.Get() ? m_specialties->AutoSpin() : 0; }
    CActorActivity* FindGroundInfo() const { return !m_specialties.IsNull() ? m_specialties->GroundInfo() : 0; }
    CActorActivity* CheckedGroundInfo() const { return m_specialties.IsNull() ? 0 : m_specialties->m_groundInfo; }
    CActorActivity* EditItem8() const { return m_specialties.Get() ? m_specialties->Item8() : 0; }
    CPlatformBehaviour* Platform() const { return m_specialties.Get() ? m_specialties->m_platform : 0; }
    CBounceBehaviour* Bouncer() const { return m_specialties.Get() ? m_specialties->m_bouncer : 0; }
    CBounceBehaviour* NestedBouncer() const { return !m_specialties.IsNull() ? m_specialties->Bouncer() : 0; }
    CDamageBehaviour* NestedDamager() const { return m_specialties.Get() ? m_specialties->Damager() : 0; }
    CDamageBehaviour* Damager() const { return m_specialties.Get() ? m_specialties->m_damager : 0; }

    // 8
    char pad8[24];
    CActor* m_nextSibling;       // 32
    char pad36[4];
    unsigned char m_byte40, m_byte41;
    short m_half42, m_half44;
    unsigned char m_isActive;    // 46
    char pad47[1];
    unsigned char m_byte48, m_byte49;
    mutable unsigned char m_isMatrixOld; // 50
    char pad51[1];
    int m_kinds;                 // 52
    int m_word56, m_word60;
    int m_flags;                 // 64
    int m_options;               // 68
    sphere m_sphere;             // 72: the position and the radius
    CLevel* m_level;             // 88
    float m_value92, m_value96, m_value100;
    unsigned char m_byte104, m_byte105;
    mutable unsigned char m_matrixFlags; // 106
    unsigned char m_byte107;
    unsigned char m_hasEnded;    // 108: the animation
    unsigned char m_byte109, m_byte110, m_byte111, m_byte112, m_byte113, m_byte114, m_byte115;
    x_std::string m_name;        // 116
    x_std::string m_type;        // 120
    CActor* m_parent;            // 124
    CActor* m_owner;             // 128
    CChildren m_children;        // 132
    CActorGeometry* m_geometry;  // 144
    vector3 m_scale;             // 148
    x_std::string m_tag;         // 160
    OwnedPtr<CCollisionGeometry> m_collision; // 164
    vector3 m_center;            // 168
    vector3 m_vector180;
    float m_value192;
    vector3 m_vector196;
    vector3 m_vector208;
    vector3 m_vector220;
    vector3 m_orientation;       // 232: angles, turned after the rotation
    mutable CSchizoRotation m_rotation;  // 244
    CPhysics* m_physics;         // 276
    OwnedPtr<CFloatingPhysics> m_floating; // 280
    vector3 m_move;              // 284: for the next update
    vector3 m_vector296;
    ActorRef m_actor308;
    OwnedPtr<CAngularPhysics> m_angularPhysics; // 320
    OwnedPtr<CActorMode> m_mode; // 324
    mutable matrix4 m_world;     // 328
    mutable matrix4 m_inverseWorld;      // 392
    int m_word456, m_word460;
    float m_value464;
    int m_word468;
    OwnedPtr<CLinks> m_links;    // 472
    CPendingLinkEvents* m_pendingEvents; // 476
    CPendingObject480* m_pending480;
    OwnedPtr<CActorDrawInfo> m_drawInfo; // 484
    CActorUpdateInfo m_updateInfo;       // 488
    OwnedPtr<CActorMotion> m_motion;     // 500
    OwnedPtr<CSounds> m_sounds;          // 504
    CActorTypeInfo* m_typeInfo;          // 508
    OwnedPtr<CActorHealth> m_health;     // 512
    OwnedPtr<CActorTimers> m_timers;     // 516
    OwnedPtr<CActorAssociates> m_associates;   // 520
    OwnedPtr<CActorSpecialties> m_specialties; // 524
    int m_loops;                 // 528: of the animation
    OwnedPtr<CActorChannelConnections> m_connections; // 532
    OwnedPtr<CTimeEvents> m_timeEvents; // 536
    int m_mask540, m_mask544, m_word548;
    CActorJoystickInfo* m_joystick; // 552
    int m_word556, m_word560, m_word564, m_word568;
    UpdateFunctions m_updateFunctions;  // 572
    OwnedParticles m_particles;         // 588

    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3)
    virtual void SetSphere(const sphere& s); // 4
    SLOT(5) SLOT(6)
    virtual void FollowPath(float time);     // 7
    SLOT(8) SLOT(9) SLOT(10) SLOT(11)
    virtual void HandleAnimationEnd();       // 12
    virtual void HandleEvent(int event, CActor* other, const void* data); // 13
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    virtual void HandleCarrierChange(CActor* from, CActor* to); // 20
    virtual int IsCarriedAfter(CActor* other, const CCollision* collision); // 21
    virtual CActor* FindCarrier();           // 22
    SLOT(23) SLOT(24) SLOT(25)
    virtual void LeavePath(int);             // 26
    virtual void FollowPath(CPath* path);    // 27
    SLOT(28) SLOT(29)
    virtual int AllowsCollision(CActor* other); // 30
    virtual void HandlePush(CActor* other);     // 31
    virtual void HandlePushOf(CActor* other);   // 32
    SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43)
    virtual float HitActor(CActor* other, const CCollision* collision); // 44
    virtual void LoadGeometry(const char* name, int option); // 45
    SLOT(46) SLOT(47) SLOT(48)
    virtual void DoSetup();                  // 49
    virtual void DoBegin();                  // 50
    SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55)
    virtual void HandleTimer();              // 56
    virtual void HandleNumberedTimer(int number); // 57
    SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64)
    virtual void Appear();                   // 65
    SLOT(66)
    virtual void Disappear();                // 67
    virtual int WantsToGiveTo(CActor* other);     // 68
    virtual int WantsToTakeFrom(CActor* other);   // 69
    virtual void TakeFrom(CActor* other);         // 70
    SLOT(71) SLOT(72)
    virtual void HandleTouch(CActor* other);      // 73
    SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOTS(8)
    SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void RecomputeMatrices(const matrix4* parent) const; // 97
#undef SLOTS
#undef SLOT

    CActor();
    CActor(const char* name, const char* type, const char* tag);
    ~CActor();
};

#endif
