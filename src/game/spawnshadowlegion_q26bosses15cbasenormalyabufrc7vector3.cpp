// Vexx (GJXP51) - spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3
// Address: 0x801B74F8 - 0x801B77A0 (size 0x2A8)
// Symbol: SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3
//
// Spawns twenty shadows of Yabu in a ring around the player.
// Owns .rodata 0x8028235C-0x80282380, so the float constants must stay literals.
// Compiled with -mps-float.

extern "C" float x_1oversqrt__Ff(float);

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
    void RotateY(float angle);
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor;
};

struct CActorInfoList {
    char m_data[16];
};

extern "C" {
void SetTrackingId__6CActorFPCv(CActor*, const void*);
CActor* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(CActor*, const char*, const char*, const vector3*, const vector3*);
CActor* __cl__Ct8safe_ptr1Z6CActor(const safe_ptr*);
float x_frand__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
float x_atan2__Fff(float, float);
int link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
float* Add_ActorInfoList(CActorInfoList*, CActor*);

extern const char lbl_80282330[]; // "YabuSpawn"
extern const char lbl_80273EB4[]; // shadow actor path
extern safe_ptr m_pCitadelRegion__Q26Bosses9CBaseYabu;     // the player
}

inline void vector3::RotateY(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float newX = cosine * x + sine * z;
    float newZ = cosine * z - sine * x;
    x = newX;
    z = newZ;
}

struct CSchizoRotation {
    int m_isQuaternion;      // 0
    quaternion m_quaternion; // 4
    vector3 m_angles;        // 20

    vector3& Angles() {
        if (m_isQuaternion) {
            m_isQuaternion = 0;
            m_angles = BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CActor {
    char pad0[50];
    unsigned char m_flags;      // 50
    char pad33[72 - 51];
    vector3 m_position;         // 72
    char pad54[244 - 84];
    CSchizoRotation m_rotation; // 244
    char pad114[1308 - 276];
    float m_lifeTime;           // 1308
    char pad520[1432 - 1312];
    safe_ptr m_owner;           // 1432

    const vector3& Position() const { return m_position; }
    void SetLifeAndOwner(CActor* owner, float life) {
        m_lifeTime = life;
        link__t8safe_ptr1Z6CActorP6CActor(&m_owner, owner);
    }
};

struct CBaseNormalYabu : CActor {
    char pad5A4[1492 - 1444];
    CActorInfoList m_spawned; // 1492
};

extern "C" void SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3(CBaseNormalYabu* self, const vector3& direction) {
    SetTrackingId__6CActorFPCv(self, self);
    for (int i = 0; i < 20; i++) {
        CActor* shadow = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(self, lbl_80282330, lbl_80273EB4, 0, 0);
        // Pick a random point 3 to 10 units from the player.
        vector3 position = self->Position();
        position -= __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu)->Position();
        position.NormalizeXZ();
        position *= x_frand__Fff(3.0f, 10.0f);
        position.RotateY(x_frand__Fff(0.0f, 6.2831855f));
        position += __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu)->Position();
        position.y = self->Position().y + 0.1f;
        SetPosition__6CActorFRC7vector3(shadow, position);
        shadow->m_flags |= 2;
        shadow->m_rotation.Angles().y = x_atan2__Fff(direction.x, direction.z) + 3.1415927f;
        shadow->SetLifeAndOwner(self, 100.0f);
        *Add_ActorInfoList(&self->m_spawned, shadow) = -1.0f;
    }
}
