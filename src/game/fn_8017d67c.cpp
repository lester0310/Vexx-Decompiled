// Vexx (GJXP51) - Span Area 1: fn_8017d67c
// Address: 0x8017D67C - 0x8017D990 (size 0x314)
// Symbol: ShouldDoWallKnockback__13CPlayerObjectCFRC10CCollisionRC6CActor

struct vector3 {
    float X, Y, Z;
};

struct CPoly {
    char m_Header[25];
    unsigned char m_Flags; // 0x19
    int HasFlag(int m) const { return (m_Flags & m); }
};

class CCollision {
public:
    CPoly* m_Poly;         // 0x00
    char m_Body[32];
    vector3 m_Normal;      // 0x24
};

struct CPhysics {
    char m_Header[28];
    vector3 m_Velocity;    // 0x1C
};

extern "C" {
    extern const vector3 m_ZeroVector__6CActor;
    extern const float lbl_8027A708;
    float x_sqrt__Ff(float);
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
    char m_Base118[540 - 280];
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
    char m_Body264[1088 - 612];
    float m_WallAngleDeg;   // 0x440
    float m_MinWallSpeed;   // 0x444
    char m_Body448[2464 - 1096];
    unsigned int m_Counter; // 0x9A0
    char m_Body9A4[3376 - 2468];
    int m_Locked;           // 0xD30

    bool IsLocked() const { return m_Locked != 0; }
};

extern "C" {
    int PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(CPlayerObject* player, const vector3* normal, const float* maxAngle);
    int WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(const CPlayerObject* self, const CCollision* col);
}

extern "C" int ShouldDoWallKnockback__13CPlayerObjectCFRC10CCollisionRC6CActor(CPlayerObject* self, const CCollision* col, CActor* other) {
    int ret = 0;
    int polyOk = 1;
    if (col->m_Poly != 0) {
        polyOk = !col->m_Poly->HasFlag(0x20);
    }

    int success = 0;
    if (polyOk) {
        float angleLimit = self->m_WallAngleDeg * lbl_8027A708;
        if (PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(self, &col->m_Normal, &angleLimit)) {
            const vector3& vel = self->GetVelocity();
            float speed = x_sqrt__Ff(vel.X * vel.X + vel.Y * vel.Y + vel.Z * vel.Z);
            if (speed >= self->m_MinWallSpeed && self->m_Counter > 10) {
                int canInteract = 0;
                if (other->IsCollidable()
                    && self->IsCollidable()
                    && self->MatchesMask(other->m_Mask21C)
                    && !self->HasIgnoreMask(other->m_Type)
                    && !other->HasIgnoreMask(self->m_Type)
                    && (!other->HasFlag44(2) || other->CanInteractWith(self))
                    && (!self->HasFlag44(2) || self->CanInteractWith(other))) {
                    canInteract = 1;
                }
                if (canInteract) {
                    if (!self->IsLocked()) {
                        if (other->HasType(2) || other->HasType(0x100)) {
                            if (!other->HasFlag38(4)) {
                                if (WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(self, col)) {
                                    success = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (success) {
        ret = 1;
    }
    return ret;
}
