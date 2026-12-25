// Vexx (GJXP51) - fn_801bb990
// Address: 0x801BB990 - 0x801BC018 (size 0x688)
// Symbol: HandleAttackFromPlayer__Q36Bosses12CNormalYabu216CYabuBigFireballFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf
// PS2 name (order-aligned): Bosses::CNormalYabu2::CYabuBigFireball::HandleAttackFromPlayer(CPlayerObject&,
// CPlayerAttack::PlayerAttackType, float&)
//
// Owns .rodata 0x80282AB0-0x80282AD8 and .bss 0x8031EB28-0x8031EB38, so the float constants must stay literals
// and the two cosines must stay function statics. Member names are descriptive.

extern "C" {
float x_1oversqrt__Ff(float);
float x_cos__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
}

struct vector3 {
    float x, y, z;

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
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float operator*(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    // Drops the height, then scales to unit length.
    bool NormalizeXZ() {
        y = 0.0f;
        float lengthSquared = x * x + z * z;
        bool valid = lengthSquared >= 1e-25f;
        if (valid) {
            float scale = x_1oversqrt__Ff(lengthSquared);
            x *= scale;
            z *= scale;
        }
        return valid;
    }
    void RotateY(float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        float newX = cosine * x + sine * z;
        float newZ = cosine * z - sine * x;
        x = newX;
        z = newZ;
    }
};

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor;

    bool IsValid() const {
        bool valid = true;
        if (!m_actor)
            valid = false;
        return valid;
    }
};

extern "C" {
CActor* __cl__Ct8safe_ptr1Z6CActor(const safe_ptr*);
CActor* __rf__17safe_ptrCFv(const safe_ptr*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);

extern const char* EXPLODE_CAUSE_NAME__Q26Bosses18_unnamed_Yabu_cpp_; // "Explode"
extern const char* lbl_802A7CA0; // "YabuKilled"
}

// Reserves ten vtable slots.
#define SLOTS10(n) \
    virtual void slot##n##0(); \
    virtual void slot##n##1(); \
    virtual void slot##n##2(); \
    virtual void slot##n##3(); \
    virtual void slot##n##4(); \
    virtual void slot##n##5(); \
    virtual void slot##n##6(); \
    virtual void slot##n##7(); \
    virtual void slot##n##8(); \
    virtual void slot##n##9();

struct CHealth {
    int m_0;
    float m_value; // 4
};

struct CActor {
    char pad0[72];
    vector3 m_position; // 72
    char pad54[512 - 84];
    CHealth* m_health; // 512
    char pad204[540 - 516];
    int m_540;
    int m_544;
    int m_548;
    char pad228[608 - 552];

    SLOTS10(1_)
    virtual void slot11();
    virtual void slot12();
    virtual void OnEvent(int code, CActor* sender, const char* text); // +104
    SLOTS10(14_)
    SLOTS10(24_)
    SLOTS10(34_)
    SLOTS10(44_)
    SLOTS10(54_)
    SLOTS10(64_)
    virtual void slot74();
    virtual void slot75();
    virtual void SetMode(int mode); // +608

    const vector3& Position() const { return m_position; }
    float Health() const { return m_health ? m_health->m_value : 0.0f; }
};

struct CActorVector {
    int m_0;
    unsigned int m_first; // 4
    unsigned int m_last;  // 8
    int m_12;
    CActor** m_16;

    bool HasItems() const { return m_last > m_first; }
};

struct CYabu : CActor {
    char pad264[1552 - 612];
    CActorVector m_1552;
};

struct CPlayerObject : CActor {};

struct CYabuBigFireball : CActor {
    char pad264[1400 - 612];
    int m_1400;
    vector3 m_target; // 1404
    safe_ptr m_yabu;  // 1416
    unsigned char m_1428;
    unsigned char m_1429;
};

extern "C" void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(CActor*, CPlayerObject*, int);

static inline float Square(float v) { return v * v; }

static inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    return Square(a->m_position.x - b->m_position.x) + Square(a->m_position.z - b->m_position.z);
}

// The player hit Yabu's big fireball. It explodes for attack types 7 and 8, and when its target is within 3 units.
// If it is between the player and the target (120 degrees or more), and the player faces the target within 45 degrees,
// it flies back at the target; if that is Yabu himself with 1 health left, he gets the message that he is killed.
// Otherwise the ball gets a target 100 times as far on the player's side, turned by 30 degrees.
// The float& parameter of the PS2 version is not used here.
extern "C" void HandleAttackFromPlayer__Q36Bosses12CNormalYabu216CYabuBigFireballFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(CYabuBigFireball* self, CPlayerObject* player, int attack) {
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, player, attack);
    if (attack == 8) {
        self->OnEvent(6, self, EXPLODE_CAUSE_NAME__Q26Bosses18_unnamed_Yabu_cpp_);
        return;
    }
    if (attack == 7) {
        self->OnEvent(6, self, EXPLODE_CAUSE_NAME__Q26Bosses18_unnamed_Yabu_cpp_);
        return;
    }
    bool hit = false;
    CYabu* yabu = (CYabu*)__cl__Ct8safe_ptr1Z6CActor(&self->m_yabu);
    CActor* target = 0;
    if (self->m_yabu.IsValid()) {
        if (yabu->m_1552.HasItems())
            target = yabu->m_1552.m_16[1];
        else
            target = yabu;
        self->m_1400 = 0;
        if (FlatDistanceSquared(self, target) > Square(3.0f)) {
            static float betweenCosine = x_cos__Ff(2.0943952f);
            vector3 toTarget = target->Position();
            toTarget -= self->Position();
            vector3 toPlayer = player->Position();
            toPlayer -= self->Position();
            toTarget.NormalizeXZ();
            toPlayer.NormalizeXZ();
            if (toPlayer * toTarget < betweenCosine) {
                static float facingCosine = x_cos__Ff(0.7853982f);
                vector3 playerToTarget = target->Position();
                playerToTarget -= player->Position();
                vector3 forward = ForwardInWorld__6CActorCFv(player);
                playerToTarget.NormalizeXZ();
                forward.NormalizeXZ();
                hit = forward * playerToTarget > facingCosine;
            }
        } else {
            self->OnEvent(6, self, EXPLODE_CAUSE_NAME__Q26Bosses18_unnamed_Yabu_cpp_);
        }
    }
    if (!hit) {
        if (attack != 7) {
            const float turn = 0.5235988f;
            vector3 away = player->Position();
            away -= self->Position();
            away *= 100.0f;
            away.RotateY(turn);
            self->m_target = self->Position();
            self->m_target += away;
            self->m_1428 = 1;
            self->m_548 |= 8;
        }
    } else {
        self->m_548 &= ~256;
        self->m_target = target->Position();
        self->m_1429 = 1;
        self->m_target.y += 0.5f;
        self->m_548 |= 8;
        if (!yabu->m_1552.HasItems() && yabu->Health() == 1.0f) {
            self->m_target.y += 2.0f;
            __rf__17safe_ptrCFv(&self->m_yabu)->OnEvent(6, __opP6CActor__Ct8safe_ptr1Z6CActor(&self->m_yabu), lbl_802A7CA0);
            __rf__17safe_ptrCFv(&self->m_yabu)->SetMode(30);
            self->m_548 &= ~64;
            self->m_540 |= 64;
        }
    }
}
