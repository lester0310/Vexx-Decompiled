// Vexx (GJXP51) - fn_80174ca4
// Address: 0x80174CA4 - 0x801752F4 (size 0x650)
// Symbol: GrabLedge__13CPlayerObjectFP6CActorRC10CCollision
//
// PS2 name: CPlayerObject::GrabLedge (medium). Built with -mps-float.
// Owns .rodata 0x8027A464-0x8027A47C, so the float constants must stay literals.
// Member names are descriptive.

extern "C" float x_1oversqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    bool operator!=(const vector3& v) const { return x != v.x || y != v.y || z != v.z; }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    void Clear() { x = y = z = 0.0f; }
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    // Falls back to a scaled copy when the vector is too short to normalise directly.
    bool Normalize() {
        float lengthSquared = LengthSquared();
        if (lengthSquared >= 1e-07f) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
            *this *= lengthSquared;
            return true;
        }
        float bigX = x * 1e+06f;
        float bigY = y * 1e+06f;
        float bigZ = z * 1e+06f;
        lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (lengthSquared >= 1e-07f) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared);
            Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
            return true;
        }
        return false;
    }
};

struct color {
    unsigned char r, g, b, a;

    color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        b = b_;
        g = g_;
        r = r_;
    }
};

struct CLevel;
struct CActor;
struct CPlayerObject;
struct CRailing;

struct CCollision {
    int m_hasEdge;      // 0
    char pad4[24 - 4];
    vector3 m_position; // 24
    char pad24[52 - 36];
    int m_surface;      // 52
    char pad38[80 - 56];
    CActor* m_actor;    // 80
    char pad54[92 - 84];
    int m_edge;         // 92
    char pad60[104 - 96];

    CCollision() {}
    const vector3& Position() const { return m_position; }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern const vector3 lbl_8031E3CC; // offset of the grabbing hands
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CActor*, int flags, const vector3& start, const vector3& move, float radius);
vector3 FaceNormal__10CCollisionCFv(const CCollision*);
void UNREF_color(const color&); // UNREF<color>, renamed by tools/sym_fixups.json
int IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(CPlayerObject*, const CCollision&);
void SetCollides__6CActorFi(CActor*, int);
vector3 TargetEdge__10CCollisionCFi(const CCollision*, int edge); // direction of an edge
int fn_801EAE7C(void*, const vector3& from, const vector3& to);
int JinxCanStandHere__13CPlayerObjectFv(CPlayerObject*, float);
void fn_80174920(CPlayerObject*);
vector3 fn_8017416C(const CPlayerObject*); // where the player hangs
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void AddPhysics__6CActorFv(CActor*);
}

struct CActor {
    char pad0[72];
    vector3 m_position;     // 72
    char pad54[88 - 84];
    CLevel* m_level;        // 88
    char pad5C[276 - 92];
    CPhysics* m_physics;    // 276
    int m_280;
    vector3 m_acceleration; // 284
    char pad128[608 - 296];

    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void SetState(int); // +608

    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
    CPhysics& Physics() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return *m_physics;
    }
};

struct CPlayerObject : CActor {
    char pad264[2220 - 612];
    int m_mode;          // 2220
    char pad8B0[2832 - 2224];
    int m_2832;
    int m_2836;
    char padB18[3252 - 2840];
    float m_grabDelay;   // 3252
    char padCB8[14340 - 3256];
    int m_ledgeProbe;    // 14340
};

// Debug drawing, compiled out.
static inline void Unused(color c) { UNREF_color(c); }
static inline void DrawSphere(const vector3&, float, color c) { Unused(c); }

// Grabs the ledge that was hit, when the way to it is free, there is room below, and both hands find an edge.
extern "C" int GrabLedge__13CPlayerObjectFP6CActorRC10CCollision(CPlayerObject* self, CActor*, const CCollision& hit) {
    if (self->Velocity().y > 0.0f || self->m_grabDelay > 0.0f || self->m_mode == 2) {
        return 0;
    }
    vector3 start = self->m_position;
    start += lbl_8031E3CC;
    vector3 move = hit.Position();
    move -= start;
    CCollision blocking;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, blocking, self, 3, start, move, 0.0f)) {
        if (hit.m_surface != blocking.m_surface || FaceNormal__10CCollisionCFv(&blocking) != FaceNormal__10CCollisionCFv(&hit)) {
            return 0;
        }
    }
    vector3 top = self->m_position;
    top.y = hit.Position().y;
    CCollision below;
    const float radius = 0.1f;
    vector3 down(0.0f, -1.6f, 0.0f);
    DrawSphere(top, radius, color(0, 0, 255, 0));
    DrawSphere(top + down, radius, color(0, 255, 0, 0));
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, below, self, 3, top, down, radius) && below.m_actor && !IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(self, below)) {
        SetCollides__6CActorFi(self, 1);
        return 0;
    }
    SetCollides__6CActorFi(self, 0);
    if (hit.m_hasEdge || hit.m_edge >= 0) {
        vector3 raw = TargetEdge__10CCollisionCFi(&hit, hit.m_edge);
        vector3 edge = raw;
        if (edge.Normalize()) {
            vector3 side = hit.Position() - self->m_position;
            side.Normalize();
            // turn a quarter in the ground plane
            float x = side.x;
            side.x = -side.z;
            side.z = x;
            if (side.Dot(edge) < 0.0f) {
                edge.Negate();
            }
            vector3 half = edge * 0.3f;
            if (!fn_801EAE7C(&self->m_ledgeProbe, hit.Position() - half, hit.Position() + half)) {
                SetCollides__6CActorFi(self, 1);
                return 0;
            }
        }
    }
    if (JinxCanStandHere__13CPlayerObjectFv(self, 0.0f)) {
        SetCollides__6CActorFi(self, 1);
        return 0;
    }
    SetCollides__6CActorFi(self, 1);
    fn_80174920(self);
    SetPosition__6CActorFRC7vector3(self, fn_8017416C(self));
    self->Physics().m_velocity.Clear();
    self->m_acceleration.Clear();
    self->SetState(38);
    self->m_2832 = 1;
    self->m_2836 = 1;
    return 1;
}
