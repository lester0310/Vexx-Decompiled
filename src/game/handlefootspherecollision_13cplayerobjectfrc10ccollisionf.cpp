// Vexx (GJXP51) - CPlayerObject::HandleFootSphereCollision
// Address: 0x8017B5B4 - 0x8017C138 (size 0xB84)
// Symbol: HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf
//
// Built with -mps-float.
// Owns .rodata 0x8027A690-0x8027A6B4.
// EXCEPTION: has one stand-in block behind MATCHING_BUILD, near the end of the function. The comment there says why.
// Class and member names are descriptive.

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

struct CLevel;
struct CActor;

struct CSurface {
    char pad0[16];
    float m_friction; // 16, negative when unset
};

struct CPhysics {
    char pad0[20];
    float m_friction;   // 20
    char pad18[28 - 24];
    vector3 m_velocity; // 28
};

struct CCollision {
    char pad0[24];
    vector3 m_position;  // 24
    vector3 m_normal;    // 36
    char pad30[52 - 48];
    CActor* m_actor;     // 52
    char pad38[80 - 56];
    CSurface* m_surface; // 80
    char pad54[92 - 84];
    int m_edge;          // 92
    char pad60[104 - 96];

    const vector3& Normal() const { return m_normal; }
};

struct CDamageInfo {
    char data[24];

    CDamageInfo(float amount, int type);
};

struct CState {
    int m_id;     // 0
    char pad4[16 - 4];
    float m_time; // 16
};

struct CStateInfo {
    int m_id;       // 0
    float m_length; // 4
    char pad8[20 - 8];
};

extern "C" void AddPhysics__6CActorFv(CActor*);

struct CActor {
    char pad0[64];
    int m_flags;         // 64
    char pad44[276 - 68];
    CPhysics* m_physics; // 276
    char pad118[324 - 280];
    CState* m_state;     // 324
    char pad148[608 - 328];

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
    virtual void Damage(const CDamageInfo&, int); // +472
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

    bool IsVulnerable() const { return !(m_flags & 8192); }
    void TakeHeat(float amount) {
        CDamageInfo damage(amount, 1);
        Damage(damage, 1);
    }
    bool HasNoState() const { return m_state == 0; }
    int State() const { return HasNoState() ? 0 : m_state->m_id; }
    int StateId() const { return m_state ? m_state->m_id : 0; }
    float StateTime() const { return m_state ? m_state->m_time : 0.0f; }
    float Friction() const { return m_physics ? m_physics->m_friction : 0.0f; }
    CPhysics& Physics() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return *m_physics;
    }
};

struct CPlayerObject : CActor {
    char pad264[644 - 612];
    float m_heat;                 // 644
    char pad288[812 - 648];
    float m_812;
    char pad330[2124 - 816];
    int m_onGround;               // 2124
    int m_wasOnGround;            // 2128
    int m_slides;                 // 2132
    char pad858[2140 - 2136];
    float m_2140;
    char pad860[2220 - 2144];
    int m_2220;
    char pad8B0[2244 - 2224];
    CCollision* m_groundCollision; // 2244
    CCollision m_ground;          // 2248
    float m_groundFriction;       // 2352
    char pad934[2368 - 2356];
    vector3 m_groundNormal;       // 2368
    char pad94C[2668 - 2380];
    int m_2668;
    char padA70[3360 - 2672];
    int m_isStuck;                // 3360
    char padD24[14448 - 3364];
    float m_14448;

    void SetGround() {
        m_groundCollision = &m_ground;
        const vector3& normal = m_ground.m_normal;
        m_groundNormal = normal;
        m_groundNormal.Normalize();
        m_groundFriction = 1.0f;
        const CCollision& found = *m_groundCollision;
        if (found.m_surface && found.m_surface->m_friction >= 0.0f) {
            m_groundFriction = found.m_surface->m_friction;
        } else {
            m_groundFriction = found.m_actor ? found.m_actor->Friction() : 1.0f;
        }
    }
};

extern "C" {
extern float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y; // smallest normal y of walkable ground
extern float lbl_8031E3AC; // height of the player's origin
extern float fPLAYER_COLL_SPHERE_FEET_RADIUS; // foot radius, 0.3
extern CStateInfo lbl_8031D470[194];
int SlidesOnSurface__13CPlayerObjectCFRC10CCollision(const CPlayerObject*, const CCollision&);
int InGroundWalkingMode__13CPlayerObjectCFv(const CPlayerObject*);
int InFallingMode__13CPlayerObjectCFv(const CPlayerObject*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
int WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(const CPlayerObject*, const CCollision&);
int HandleFootSphereWALLCollision__13CPlayerObjectFR10CCollisionf(CPlayerObject*, CCollision&, float);
int CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(CPlayerObject*, CCollision&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void ZeroPitchAndRoll__13CPlayerObjectFv(CPlayerObject*);
void fn_80197548(CPlayerObject*, float);
int CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(CPlayerObject*, int, const vector3&);
void SlideDownSlope__13CPlayerObjectFv(CPlayerObject*);
void LandFromGlide__13CPlayerObjectFv(CPlayerObject*);
void LandFromFallMode__13CPlayerObjectFv(CPlayerObject*);
int CheckForFeetHangingOverEdge__13CPlayerObjectCFRC10CCollision(CPlayerObject*, const CCollision&);
int HandleFeetHangingOverEdge__13CPlayerObjectFRC10CCollision(CPlayerObject*, const CCollision&);
}

static inline float Abs(float value) { return value < 0.0f ? -value : value; }

static inline bool IsSteep(const vector3& normal) {
    float slope = Abs(normal.y);
    bool steep = false;
    if (slope < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) {
        steep = true;
    }
    return steep;
}

static inline bool Blocks(vector3 normal, int slides) {
    bool result = false;
    if (IsSteep(normal) && !slides) {
        result = true;
    }
    return result;
}

static inline const CStateInfo* FindState(int id) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].m_id == id) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}

static inline float Overheat(float heat) {
    if (heat >= 4.0f) {
        return 4.0f;
    }
    if (heat >= 3.0f) {
        return 3.0f;
    }
    if (heat >= 2.0f) {
        return 2.0f;
    }
    return 1.0f;
}

// Handles the sphere at the player's feet touching something. Returns whether the player should be stopped.
extern "C" int HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf(CPlayerObject* self, const CCollision& collision, float time) {
    int stops = 1;
    bool update = true;
    CCollision ground = collision;
    self->m_slides = SlidesOnSurface__13CPlayerObjectCFRC10CCollision(self, ground);
    if (self->State() == 86 || self->State() == 87) {
        return 1;
    }
    if (Blocks(ground.m_normal, self->m_slides)) {
        if (InGroundWalkingMode__13CPlayerObjectCFv(self)) {
            if (self->m_isStuck) {
                ground = self->m_ground;
            } else if (collision.Normal().Dot(ForwardInWorld__6CActorCFv(self)) > 0.0f) {
                if (!CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, ground)) {
                    return 0;
                }
            } else if (WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(self, ground)) {
                if (!HandleFootSphereWALLCollision__13CPlayerObjectFR10CCollisionf(self, ground, time)) {
                    return 0;
                }
            } else {
                if (!CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, ground)) {
                    return 0;
                }
                ground = self->m_ground;
            }
        } else if (InFallingMode__13CPlayerObjectCFv(self) && self->StateTime() >= 0.5f && self->m_2140 >= -0.001f) {
            ground = self->m_ground;
            update = 1;
            self->SetState(1);
            self->Physics().m_velocity.Clear();
            self->m_isStuck = 1;
        } else {
            if (collision.m_edge < 0 || !CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, ground)) {
                return 0;
            }
        }
    } else {
        self->m_isStuck = 0;
    }
    self->m_ground = ground;
    if (self->State() == 33 || self->State() == 34 || self->State() == 35) {
        ZeroPitchAndRoll__13CPlayerObjectFv(self);
        vector3 position = collision.m_position;
        position.y += Abs(lbl_8031E3AC) + fPLAYER_COLL_SPHERE_FEET_RADIUS;
        SetPosition__6CActorFRC7vector3(self, position);
        self->SetState(129);
        self->m_2220 = 0;
        fn_80197548(self, FindState(33)->m_length);
        self->m_2668 = 0;
    }
    if (!self->m_wasOnGround) {
        if (self->m_slides) {
            self->m_ground = ground;
            self->SetGround();
            CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, self->m_groundNormal);
            SlideDownSlope__13CPlayerObjectFv(self);
        } else {
            switch (self->StateId()) {
            case 32:
                self->SetState(86);
                break;
            case 33:
            case 34:
            case 35:
                LandFromGlide__13CPlayerObjectFv(self);
                break;
            case 11:
            case 28:
            case 29:
            case 30:
            case 37:
            case 61:
            case 84:
            case 92:
            case 98:
            case 110:
                LandFromFallMode__13CPlayerObjectFv(self);
                break;
            case 71:
            case 73:
                self->SetState(1);
                break;
            case 56:
            case 85:
                self->SetState(1);
                break;
            case 86:
            case 87:
            case 129:
                break;
            }
        }
        stops = 0;
    } else if (self->m_slides) {
        SlideDownSlope__13CPlayerObjectFv(self);
    } else {
        switch (self->StateId()) {
        case 11:
        case 30:
        case 33:
        case 34:
        case 35:
        case 37:
        case 84:
            ZeroPitchAndRoll__13CPlayerObjectFv(self);
            LandFromFallMode__13CPlayerObjectFv(self);
            break;
        default:
            if (CheckForFeetHangingOverEdge__13CPlayerObjectCFRC10CCollision(self, collision)) {
                HandleFeetHangingOverEdge__13CPlayerObjectFRC10CCollision(self, collision);
            }
            break;
        }
    }
    if (update) {
        self->m_ground = ground;
        self->SetGround();
        self->m_onGround = 1;
    }
#ifdef MATCHING_BUILD
    // STAND-IN, NOT RECOVERED CODE. A port does not need it: leave MATCHING_BUILD undefined.
    //
    // Why it is here: the original had a block at this point that left no instructions in the game, only traces of it:
    //  - `collision` stays in use after the call to HandleFeetHangingOverEdge__13CPlayerObjectFRC10CCollision. That puts it in r29 instead of r30, moves two other
    //    variables with it, and swaps the two register copies before that call.
    //  - two vectors shared the stack here. CDamageInfo below reuses their space, so the stack frame is 8 bytes smaller.
    // Without this block the function has the same 737 instructions, but with other registers and stack offsets.
    //
    // What it does: nothing. An unsigned byte is never negative, so the block never runs. The compiler finds that out
    // only after it has counted the variables, and then removes the test, the load and the block.
    // The condition, the byte at 96 and the contents are guesses. The PS2 version of this function has no such block.
    int unknown = reinterpret_cast<const unsigned char*>(&collision)[96];
    if (unknown < 0) {
        vector3 first;
        vector3 second;
        stops = 0;
    }
#endif
    if (self->m_onGround && self->m_heat > 0.0f && self->IsVulnerable() && self->m_14448 < self->m_812 && self->m_heat >= 1.0f) {
        self->TakeHeat(Overheat(self->m_heat));
    }
    return stops;
}
