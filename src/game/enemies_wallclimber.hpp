#ifndef GAME_ENEMIES_WALLCLIMBER_HPP
#define GAME_ENEMIES_WALLCLIMBER_HPP
// The hands of the player on a wall (CWallClimber), the search for a ledge (CClimberProbe) and the hands on a ledge.
//
// INFERRED: the names of the fields and helpers come from what the code does with them. The class names CWallClimber and
// CClimberProbe and the names of their functions are suggested by the PS2 version. "LedgeHands" is a guess.

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
}

inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetScaled(const vector3& v, float s) {
        x = v.x * s;
        y = v.y * s;
        z = v.z * s;
    }
    float Heading() const { return x_atan2__Fff(x, z); }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    // Moves by v * s and leaves that step in `step`.
    void MoveScaled(vector3& step, const vector3& v, float s) {
        step.z = v.z * s;
        step.x = v.x * s;
        step.y = v.y * s;
        *this += step;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    void RotateY(float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        float oldX = x;
        float oldZ = z;
        x = cosine * oldX + sine * oldZ;
        z = cosine * oldZ - sine * oldX;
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
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }

struct matrix4 {
    float m[4][4];
    vector3 Turn(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
                       m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
    vector3 Move(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0],
                       m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1],
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
    }
};

struct CActor;
struct CCollision;

struct CLevel {
    int FindClosestBlockingCollisionFromSphere(CCollision& hit, const CActor* actor, int kinds, const vector3& start, const vector3& step, float radius) const
        __asm__("FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f");
};

struct quaternion {
    float x, y, z, w;
};
extern "C" vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion& rotation);

struct CSchizoRotation {
    int isQuaternion;
    quaternion asQuaternion;        // 4
    vector3 asAngles;               // 20
    vector3 Angles() const {
        if (isQuaternion)
            return BuildAngles__15CSchizoRotationFRC10quaternion(asQuaternion);
        return asAngles;
    }
};

struct CActorBase {
    char pad0[50];
    unsigned char isMatrixOld;      // 50
    char pad51[21];
    vector3 position;               // 72
    float radius;                   // 84
    CLevel* level;                  // 88
    char pad92[32];
    CActor* parent;                 // 124
    char pad128[116];
    CSchizoRotation rotation;       // 244
    char pad276[52];
    matrix4 toWorld;                // 328
    matrix4 toLocal;                // 392
    char pad456[48];
    void* sounds;                   // 504
    char pad508[100];
};

// The table pointer follows the actor fields, at offset 608.
#define SLOT(n) virtual void V##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
struct CActor : CActorBase {
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12)
    virtual int HandleEvent(int event, CActor* sender, const void* data); // 13
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOTS(2) SLOTS(3) SLOTS(4)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54)
    virtual void Die();             // 55
    SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOTS(6) SLOTS(7) SLOTS(8)
    SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void UpdateMatrix(const void* parentMatrix); // 97

    vector3 LocalPosition(const vector3& v) const __asm__("LocalPosition__6CActorCFRC7vector3");
    vector3 UnscaledLocalDirection(const vector3& v) const __asm__("UnscaledLocalDirection__6CActorCFRC7vector3");
    void GetWorldPosition(vector3& v) const __asm__("GetWorldPosition__6CActorCFR7vector3");
    void GetUnscaledWorldDirection(vector3& v) const __asm__("GetUnscaledWorldDirection__6CActorCFR7vector3");
    vector3 ForwardInWorld() const __asm__("ForwardInWorld__6CActorCFv");
    vector3 LeftwardInWorld() const __asm__("LeftwardInWorld__6CActorCFv");
    vector3 RightwardInWorld() const __asm__("RightwardInWorld__6CActorCFv");
    const void* Refresh() const __asm__("Refresh__6CActorCFv");

    const vector3& Position() const { return position; }
    vector3 Angles() const { return rotation.Angles(); }
    void MakeMatrix() {
        if (isMatrixOld) {
            UpdateMatrix(parent ? parent->Refresh() : 0);
            isMatrixOld = 0;
        }
    }
    const matrix4& ToWorld() {
        MakeMatrix();
        return toWorld;
    }
    const matrix4& ToLocal() {
        MakeMatrix();
        return toLocal;
    }
};
#undef SLOTS
#undef SLOT

// x_std::safe_ptr<CActor>: a pointer that becomes 0 when the actor is deleted.
struct ActorRef {
    void* links[2];
    void* target;                   // 8
    ActorRef() __asm__("__t8safe_ptr1Z6CActor");
    ~ActorRef() __asm__("_._t8safe_ptr1Z6CActor");
    void Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
    bool IsSet() const {
        bool set = true;
        if (!target)
            set = false;
        return set;
    }
};

struct CFace {
    char pad0[25];
    unsigned char kinds;            // 25
};
struct CMaterial {
    char pad0[12];
    int kinds;                      // 12
    bool Is(int kind) const {
        bool is = true;
        if (!(kinds & kind))
            is = false;
        return is;
    }
};
struct CCollision {
    const CFace* face;              // 0
    int words4[4];
    float fraction;                 // 20
    vector3 touchPoint;             // 24
    vector3 normal;                 // 36
    CActor* source;                 // 48
    CActor* target;                 // 52
    int words56[6];
    const CMaterial* material;      // 80
    int part;                       // 84
    int edge, corner;               // 88: below 0 when the face itself was hit
    int words96[2];

    vector3 FaceNormal() const __asm__("FaceNormal__10CCollisionCFv");
    const CMaterial* Material() const { return material; }
    CActor* Target() const { return target; }
    int Part() const { return part; }
    const vector3& TouchPoint() const { return touchPoint; }
};

// A sphere that moves along its own axes until it touches something.
struct CSpaceProbe {
    const CLevel* level;
    float radius;                   // 4
    vector3 axes[3];                // 8
    CCollision collision;           // 44
    vector3 position;               // 148
    vector3 movement;               // 160
    int mask;                       // 172
    CSpaceProbe(const CLevel* level, float radius, int mask, const vector3& x, const vector3& y, const vector3& z) __asm__("__ct__11CSpaceProbeFPC6CLevelfiRC7vector3RC7vector3RC7vector3");
    int MoveBy(float x, float y, float z) __asm__("MoveBy__11CSpaceProbeFfff");
    void WarpBy(float x, float y, float z) __asm__("WarpBy__11CSpaceProbeFfff");
    int MoveBy(const vector3& v) { return MoveBy(v.x, v.y, v.z); }
    void WarpBy(const vector3& v) { WarpBy(v.x, v.y, v.z); }
    int MoveAlong(const vector3& way, float distance) { return MoveBy(way.x * distance, way.y * distance, way.z * distance); }
    void PutAt(const vector3& place) { position = place; }
    const vector3& Position() const { return position; }
};

// A limit that is nearly 1 is moved out of reach.
inline float Loosen(float limit) {
    if (Absolute(limit) - 1.0f >= -0.01)
        return limit * 1.1f;
    return limit;
}

struct CWallClimber {
    int isActive;                   // 0
    const CLevel* level;            // 4
    int mask;                       // 8
    int materialKinds;              // 12
    unsigned char faceKinds;        // 16
    float radius;                   // 20
    float value24, value28;         // 24
    float forwardLimit;             // 32
    float backwardLimit;            // 36
    ActorRef actor;                 // 40
    vector3 position;               // 52: in the space of the actor, as the next two
    vector3 normal;                 // 64
    vector3 faceNormal;             // 76

    vector3 Position() const {
        vector3 v = position;
        if (actor.IsSet())
            actor->GetWorldPosition(v);
        return v;
    }
    vector3 Normal() const {
        vector3 v = normal;
        if (actor.IsSet())
            actor->GetUnscaledWorldDirection(v);
        return v;
    }
    vector3 FaceNormal() const {
        vector3 v = faceNormal;
        if (actor.IsSet())
            actor->GetUnscaledWorldDirection(v);
        return v;
    }
    bool CanHold(const CMaterial* material) const {
        bool can = true;
        if (materialKinds) {
            if (!material)
                can = false;
            else
                can = material->Is(materialKinds);
        }
        return can;
    }
    bool CanHold(const CFace* face) const {
        bool can = true;
        if (faceKinds && (!face || !(face->kinds & faceKinds)))
            can = false;
        return can;
    }
    bool CanHold(const CCollision& hit) const {
        if (CanHold(hit.material))
            return true;
        if (CanHold(hit.face))
            return true;
        return false;
    }
};

struct CClimberProbe {
    float reach;                    // 0
    float radius;                   // 4
    vector3 step;                   // 8
    CCollision above;               // 20
    CCollision behind;              // 124
    int word228;
    CActor* actor;                  // 232
    vector3 pointAbove;             // 236
    vector3 pointBehind;            // 248
    int isAbove;                    // 260
    int isBehind;                   // 264
};

struct LedgeHands {
    CActor* actors[2];              // 0: what each hand holds
    int part;                       // 8
    vector3 points[2];              // 12: in the space of the actor
    float angles[2];                // 36
    CActor* player;                 // 44

    vector3 WorldPoint(int side) const { return actors[side]->ToWorld().Move(points[side]); }
    void SetWorldPoint(int side, const vector3& point) { points[side] = actors[side]->ToLocal().Move(point); }
    float WorldAngle(int side) const { return angles[side] + actors[side]->Angles().y; }
    void SetWorldAngle(int side, float angle) { angles[side] = angle - actors[side]->Angles().y; }
    void Place(int side, float angle, const vector3& point) {
        SetWorldAngle(side, angle);
        SetWorldPoint(side, point);
    }
};

extern "C" {
void __t8safe_ptr1Z6CActor(ActorRef*);
extern vector3 lbl_8031ECF4;
extern int lbl_8031ED04;
extern char lbl_80309C01;
void Print__7CDebugIFiPCce(void* debug, int, const char* format, ...);

void sym_CWallClimber_SetCollision(CWallClimber*, const CCollision&);
int CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(const CWallClimber*, const CCollision&, const vector3* normal, const vector3* direction);
int CanGrabNearby__12CWallClimberCFR10CCollisionRC7vector3RC7vector3RC7vector3(const CWallClimber*, CCollision& found, const vector3& position, const vector3& normal, const vector3& direction);
void fn_801E92B8(int, int);
int DoProbe__12CShimmyProbeFi(LedgeHands*, int side);
int TestThisPosition__12CShimmyProbeFi7vector37vector3(LedgeHands*, int side, vector3 start, vector3 step);
void fn_801EB87C(int, int);
int Reestablish__12CShimmyProbeFi(LedgeHands*, int side);
}

#endif
