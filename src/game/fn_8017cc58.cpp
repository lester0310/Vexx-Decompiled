// Vexx (GJXP51) - 0x8017CC58 - 0x8017D100 (size 0x4A8)
// CPlayerObject::ShouldGrabWall(const CCollision&, const CActor&) const
// (name suggested by the PS2 build)
//
// Built with -mps-float. Owns .rodata 0x8027A6E8-0x8027A6F0 (0, pi / 180), so
// those constants must stay literals.

extern "C" float x_sqrt__Ff(float);

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

struct vector3 {
    float X, Y, Z;

    float Length() const { return x_sqrt__Ff(X * X + Y * Y + Z * Z); }
    float Dot(const vector3& v) const { return X * v.X + Y * v.Y + Z * v.Z; }
};

struct CPoly {
    char m_Header[25];
    unsigned char m_Flags; // 0x19
    int HasFlag(int m) const { return m_Flags & m; }
};

struct CMaterial {
    char m_Header[52];
    unsigned int m_Flags;  // 0x34
    bool HasFlag(unsigned int m) const { return (m_Flags & m) != 0; }
};

class CCollision {
public:
    CPoly* m_Poly;         // 0x00
    char m_Body[32];
    vector3 m_Normal;      // 0x24
    int m_Field30;
    CMaterial* m_Material; // 0x34
};

struct CPhysics {
    char m_Header[28];
    vector3 m_Velocity;    // 0x1C
};

struct CFalling {
    char m_Header[16];
    float m_Speed;         // 0x10
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern const float lbl_8031E404;

vector3 FaceNormal__10CCollisionCFv(const CCollision*);
}

class CActor {
public:
    char m_Base0[46];
    unsigned char m_Active; // 0x2E
    char m_Base2F[5];
    unsigned int m_Type;    // 0x34
    unsigned int m_Flags38; // 0x38
    int m_Field3C;
    unsigned int m_Flags40; // 0x40
    unsigned int m_Flags44; // 0x44
    char m_Base48[164 - 72];
    void* m_PtrA4;          // 0xA4
    char m_BaseA8[276 - 168];
    CPhysics* m_Physics;    // 0x114
    char m_Base118[324 - 280];
    CFalling* m_Falling;    // 0x144
    char m_Base148[540 - 328];
    unsigned int m_Mask21C; // 0x21C
    unsigned int m_Mask220; // 0x220
    unsigned int m_Mask224; // 0x224
    char m_Base228[608 - 552];

    bool HasFlag40(unsigned int m) const { return (m_Flags40 & m) != 0; }
    bool HasFlag44(unsigned int m) const { return (m_Flags44 & m) != 0; }
    bool HasPtrA4() const { return m_PtrA4 != 0; }
    bool IsCollidable() const { return HasFlag40(0x80) && m_Active != 0 && HasPtrA4(); }
    bool MatchesMask(unsigned int m) const { return (m_Type & m) != 0; }
    bool HasIgnoreMask(unsigned int m) const { return (m & (m_Mask220 | m_Mask224)) != 0; }
    bool HasType(unsigned int m) const { return (m_Type & m) != 0; }
    bool HasFlag38(unsigned int m) const { return (m_Flags38 & m) != 0; }

    const vector3& GetVelocity() const {
        return m_Physics ? m_Physics->m_Velocity : m_ZeroVector__6CActor;
    }

    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual int CanInteractWith(CActor* other); // vtable +0xF0
};

class CPlayerObject : public CActor {
public:
    char m_Body264[748 - 612];
    float m_MaxFallSpeed;   // 0x2EC
    float m_WallAngleDeg;   // 0x2F0
    float m_MinWallSpeed;   // 0x2F4
    float m_MaxVertSpeed;   // 0x2F8
    char m_Body2FC[1444 - 764];
    float m_StickX;         // 0x5A4
    float m_StickY;         // 0x5A8
    char m_Body5AC[1472 - 1452];
    vector3 m_Facing;       // 0x5C0
    char m_Body5CC[2124 - 1484];
    int m_Grabbing;         // 0x84C
    char m_Body850[2136 - 2128];
    vector3 m_WallVelocity; // 0x858
    char m_Body864[2464 - 2148];
    unsigned int m_Counter; // 0x9A0
    char m_Body9A4[3376 - 2468];
    int m_Locked;           // 0xD30

    bool IsStickCentered() const { return m_StickX == 0.0f && m_StickY == 0.0f; }
    bool IsLocked() const { return m_Locked != 0; }
    float FallSpeed() const { return m_Falling ? m_Falling->m_Speed : 0.0f; }
};

extern "C" {
int InFallingMode__13CPlayerObjectCFv(const CPlayerObject*);
int FeelAboutForWallGrabSuitability__13CPlayerObjectCFRC10CCollision(CPlayerObject*, const CCollision*);
int IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(CPlayerObject*, const CCollision*);
int PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(CPlayerObject*, const vector3*, const float*);
}

static inline bool CanInteract(CActor* self, CActor* other) {
    return other->IsCollidable()
        && self->IsCollidable()
        && self->MatchesMask(other->m_Mask21C)
        && !self->HasIgnoreMask(other->m_Type)
        && !other->HasIgnoreMask(self->m_Type)
        && (!other->HasFlag44(2) || other->CanInteractWith(self))
        && (!self->HasFlag44(2) || self->CanInteractWith(other));
}

// Decides whether the player grabs the wall it has just hit.
extern "C" int ShouldGrabWall__13CPlayerObjectCFRC10CCollisionRC6CActor(CPlayerObject* self, const CCollision* col, CActor* other) {
    if (!(col->m_Material->HasFlag(2) || col->m_Material->HasFlag(0x100))) {
        return 0;
    }
    vector3 velocity = self->m_WallVelocity;
    velocity.Y = 0.0f;

    int polyOk = 1;
    if (col->m_Poly != 0) {
        polyOk = !col->m_Poly->HasFlag(0x20);
    }

    if (other->HasType(0x20)
        || self->m_Grabbing != 0
        || (InFallingMode__13CPlayerObjectCFv(self) && self->FallSpeed() > self->m_MaxFallSpeed)
        || self->IsStickCentered()
        || velocity.Length() < self->m_MinWallSpeed
        || self->IsLocked()
        || Abs(self->GetVelocity().Y) > self->m_MaxVertSpeed
        || Abs(FaceNormal__10CCollisionCFv(col).Y) < lbl_8031E404
        || !CanInteract(self, other)
        || self->m_Counter <= 9
        || !polyOk) {
        return 0;
    }
    if (!FeelAboutForWallGrabSuitability__13CPlayerObjectCFRC10CCollision(self, col)) {
        return 0;
    }
    if (IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(self, col)) {
        return 0;
    }
    vector3 normal = col->m_Normal;
    normal.Y = 0.0f;
    if (normal.Dot(self->m_Facing) > 0.0f) {
        return 0;
    }
    if (velocity.Dot(normal) >= 0.0f) {
        return 0;
    }
    float angle = self->m_WallAngleDeg * 0.017453292f;
    if (!PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(self, &normal, &angle)) {
        return 0;
    }
    return 1;
}
