// Vexx (GJXP51) - CPlayerObject::HandleCollisionToActor (suggested name)
// Address: 0x801766C0 - 0x80176FF4 (size 0x934)
// Symbol: HandleCollisionToActor__13CPlayerObjectFR6CActorR10CCollisionR18CCollisionResponse
//
// Built with -mps-float. Owns .rodata 0x8027A500-0x8027A510, so the float constants must stay literals.
// Class and member names are descriptive.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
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
    void Flatten(const vector3& normal) { *this -= normal * Dot(normal); }
    void SetLength(float newLength) {
        float length = Length();
        *this *= length > 0.0f ? newLength / length : 0.0f;
    }
};

struct CActor;

struct CCollision {
    char pad0[36];
    vector3 m_normal; // 36
    char pad30[92 - 48];
    int m_edge;       // 92
    int m_part;       // 96, part of the player that was hit
    int m_100;
};

struct CCollisionResponse {
    int m_isBlocked;     // 0
    char pad4[12 - 4];
    vector3 m_velocity;  // 12
    int m_hasVelocity;   // 24
};

struct CPart {
    char pad0[49];
    unsigned char m_isSolid; // 49
};

struct CBody {
    char pad0[12];
    CPart** m_parts; // 12

    CPart*& Part(int part) { return m_parts[part]; }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CState {
    int m_id; // 0
};

struct CLevel {
    char pad0[392];
    int m_frame;      // 392
    char pad18C[940 - 396];
    CActor* m_referee; // 940
};

extern "C" void AddPhysics__6CActorFv(CActor*);

struct CActor {
    char pad0[46];
    unsigned char m_isInWorld;        // 46
    char pad2F[52 - 47];
    int m_types;              // 52
    char pad38[64 - 56];
    int m_flags;              // 64
    int m_filterFlags;        // 68
    char pad48[88 - 72];
    CLevel* m_level;          // 88
    char pad5C[164 - 92];
    CBody* m_body;            // 164
    char padA8[276 - 168];
    CPhysics* m_physics;      // 276
    char pad118[324 - 280];
    CState* m_state;          // 324
    char pad148[540 - 328];
    int m_collidesWith;       // 540
    int m_ignores;            // 544
    int m_alsoIgnores;        // 548
    char pad228[608 - 552];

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
    virtual int FilterCollision(CActor*); // +240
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
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void PlayerTouched(CActor* player, CActor* other); // +800

    bool HasType(int types) const {
        bool result = true;
        if (!(m_types & types)) {
            result = false;
        }
        return result;
    }
    bool HasFlag(int flags) const {
        bool result = true;
        if (!(m_flags & flags)) {
            result = false;
        }
        return result;
    }
    bool HasFilter() const {
        bool result = true;
        if (!(m_filterFlags & 2)) {
            result = false;
        }
        return result;
    }
    bool HasBody() const {
        bool result = true;
        if (!(m_body)) {
            result = false;
        }
        return result;
    }
    bool CanCollide() const {
        bool result = false;
        if (HasFlag(128) && m_isInWorld && HasBody()) {
            result = true;
        }
        return result;
    }
    bool HasNoState() const { return !m_state; }
    int State() const {
        if (HasNoState()) {
            return 0;
        }
        return m_state->m_id;
    }
    CPhysics& Physics() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return *m_physics;
    }
    void SetVelocity(const vector3& v) { Physics().m_velocity = v; }
    CPart& Part(int part) const { return *m_body->Part(part); }
};

struct CPlayerObject : CActor {
    char pad264[2456 - 612];
    int m_touchedSolid;     // 2456
    char pad99C[2468 - 2460];
    int m_touchedWithSeven; // 2468
    char pad9A8[2812 - 2472];
    float m_2812;
    float m_2816;
    int m_touchFrame;       // 2820
    float m_2824;
    char padB0C[2896 - 2828];
    int m_groundHits;       // 2896
    CCollision m_ground;    // 2900
    int m_touches;          // 3004
    int m_blockingTouches;  // 3008
    char padBC4[14340 - 3012];
    CActor* m_ledge;        // 14340
    char pad3808[14460 - 14344];
    float m_14460;

    void Restart() {
        m_2816 = 0.0f;
        m_2812 = 1.0f;
        m_touchFrame = m_level->m_frame;
    }
};

extern "C" {
extern const vector3 lbl_80309FDC; // up
int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
void Fall__13CPlayerObjectFi(CPlayerObject*, int);
vector3 BackwardInWorld__6CActorCFv(const CActor*);
vector3 FaceNormal__10CCollisionCFv(const CCollision*);
int SurfaceIsWall__13CPlayerObjectCF7vector3(CPlayerObject*, const vector3&);
int HandleWallCollision__13CPlayerObjectFRC10CCollisionR6CActor(CPlayerObject*, CCollision&, CActor*);
void HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(CActor*, CActor&, CCollision&, CCollisionResponse&);
vector3 BouncedMovement__10CCollisionCFv(const CCollision*);
void HandleKnockedBackSphereCollision__13CPlayerObjectFR6CActorR10CCollisionR18CCollisionResponse(CPlayerObject*, CActor&, CCollision&, CCollisionResponse&);
int CheckForLeapingFromWaterToShore__13CPlayerObjectFRC10CCollision(CPlayerObject*, CCollision&);
int NonFootSphereHittingGround__13CPlayerObjectCFRC10CCollision(CPlayerObject*, CCollision&);
int GrabLedge__13CPlayerObjectFP6CActorRC10CCollision(CPlayerObject*, CActor*, const CCollision&); // GrabLedge
}

// Whether one actor is stopped by another.
static inline bool Collides(CActor* actor, CActor* other) {
    bool result = false;
    if (actor->CanCollide() && other->CanCollide() && other->HasType(actor->m_collidesWith) &&
        !actor->HasType(other->m_ignores | other->m_alsoIgnores) && !other->HasType(actor->m_ignores | actor->m_alsoIgnores) &&
        (!actor->HasFilter() || actor->FilterCollision(other)) && (!other->HasFilter() || other->FilterCollision(actor))) {
        result = true;
    }
    return result;
}

static inline bool IsFlatter(const vector3& a, const vector3& b) { return a.y > b.y; }

static inline bool IsNotFeet(int part) {
    bool result = false;
    if (part != 0) {
        result = true;
    }
    return result;
}

static inline bool IsLimb(int part) {
    bool result = false;
    if (IsNotFeet(part)) {
        result = true;
    }
    return result;
}

// Handles the player touching another actor. Parts: 0 feet, 3 hands, 7 and 8 special probes.
extern "C" void HandleCollisionToActor__13CPlayerObjectFR6CActorR10CCollisionR18CCollisionResponse(CPlayerObject* self, CActor& other, CCollision& collision, CCollisionResponse& response) {
    self->m_touches++;
    bool respond = true;
    if (Collides(self, &other)) {
        self->m_blockingTouches++;
    }
    self->m_14460 = 0.0f;
    bool slides = false;
    int part = collision.m_part;
    if (self->Part(part).m_isSolid && Collides(&other, self)) {
        slides = true;
    }
    if (FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16) {
        self->m_level->m_referee->PlayerTouched(self, &other);
    }
    if (self->m_touchFrame != self->m_level->m_frame) {
        self->Restart();
    }
    self->m_2824 = 0.05f;
    if (self->State() == 38 && &other != self->m_ledge && !other.HasType(512)) {
        Fall__13CPlayerObjectFi(self, 1);
        vector3 back = BackwardInWorld__6CActorCFv(self);
        back.SetLength(1.0f);
        self->SetVelocity(back);
        return;
    }
    if (SurfaceIsWall__13CPlayerObjectCF7vector3(self, FaceNormal__10CCollisionCFv(&collision))) {
        if (self->Part(collision.m_part).m_isSolid) {
            self->m_touchedSolid = 1;
        }
        if (HandleWallCollision__13CPlayerObjectFRC10CCollisionR6CActor(self, collision, &other)) {
            return;
        }
    }
    HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(self, other, collision, response);
    if (slides) {
        vector3 velocity = BouncedMovement__10CCollisionCFv(&collision);
        velocity.Flatten(collision.m_normal);
        response.m_hasVelocity = 1;
        response.m_velocity = velocity;
        response.m_isBlocked = 1;
    }
    if (part == 8) {
        HandleKnockedBackSphereCollision__13CPlayerObjectFR6CActorR10CCollisionR18CCollisionResponse(self, other, collision, response);
        return;
    }
    if (part >= 0 && slides) {
        if (part == 7) {
            self->m_touchedWithSeven = 1;
            if (CheckForLeapingFromWaterToShore__13CPlayerObjectFRC10CCollision(self, collision)) {
                respond = false;
            }
        }
        if (part == 0 && !IsLimb(part)) {
            if (self->m_groundHits == 0) {
                self->m_ground = collision;
            } else if (IsFlatter(FaceNormal__10CCollisionCFv(&collision), FaceNormal__10CCollisionCFv(&self->m_ground))) {
                self->m_ground = collision;
            }
            self->m_groundHits++;
            respond = true;
        } else if (part == 3) {
            if (lbl_80309FDC.Dot(collision.m_normal) >= 0.8f) {
                if (collision.m_edge >= 0 && self->State() != 38 && self->State() != 39 && self->State() != 40 && self->State() != 41 && GrabLedge__13CPlayerObjectFP6CActorRC10CCollision(self, &other, collision)) {
                    respond = false;
                }
            }
        } else if (self->State() != 41 && NonFootSphereHittingGround__13CPlayerObjectCFRC10CCollision(self, collision)) {
            self->SetState(98);
        }
    } else if (part == 3) {
        if (collision.m_edge >= 0 && self->State() != 38 && self->State() != 39 && self->State() != 40 && self->State() != 41 && GrabLedge__13CPlayerObjectFP6CActorRC10CCollision(self, &other, collision)) {
            respond = false;
        }
    }
    response.m_isBlocked = response.m_isBlocked && respond;
}
