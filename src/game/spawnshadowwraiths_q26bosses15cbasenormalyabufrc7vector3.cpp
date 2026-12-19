// Vexx (GJXP51) - Span Area 1: spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3
// Address: 0x801B71BC - 0x801B74F8 (size 0x33C)
// Symbol: SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3

extern "C" {
extern const char lbl_80282330[];
extern const char lbl_80273E5C[];
extern const float lbl_8028233C; // 3.0f
extern const float lbl_80282340; // 1.25f
extern const float lbl_80282344; // 1.0e-25f
extern const float lbl_80282350; // 0.1f
extern const float lbl_80282354; // 10.0f
extern const float lbl_80282358; // -1.0f

float x_1oversqrt__Ff(float);
void SetTrackingId__6CActorFPCv(void*, const void*);
void* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void*, const char*, const char*, const void*, const void*);
void SetPosition__6CActorFRC7vector3(void*, const void*);
int link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void* Add_ActorInfoList(void*, void*);
}

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}

    inline bool Normalise(float eps) {
        float sq = X * X + Y * Y + Z * Z;
        bool cond = (sq >= eps);
        if (cond) {
            float inv = x_1oversqrt__Ff(sq);
            X *= inv;
            Y *= inv;
            Z *= inv;
        }
        return cond;
    }

    inline vector3& operator*=(float s) {
        X *= s;
        Y *= s;
        Z *= s;
        return *this;
    }
};

struct quaternion {
    float X, Y, Z, W;
};

extern "C" {
vector3 ForwardInWorld__6CActorCFv(const void*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion*);
}

struct CSchizoRotation {
    int m_IsQuat;
    quaternion m_Quat;
    vector3 m_Angles;

    inline vector3& Angles() {
        if (m_IsQuat) {
            m_IsQuat = 0;
            m_Angles = BuildAngles__15CSchizoRotationFRC10quaternion(&m_Quat);
        }
        return m_Angles;
    }

    inline vector3 GetAngles() const {
        if (m_IsQuat) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(&m_Quat);
        }
        return m_Angles;
    }
};

struct CActorBase {
    char pad0[50];
    unsigned char m_Flags; // 50
    char pad1[21];
    vector3 m_Pos; // 72
    char pad2[160];
    CSchizoRotation m_Rot; // 244 (size 32 -> 276)
};

struct CShadowWraith : CActorBase {
    char pad3[1032];
    float m_LifeTime; // 1308
    char pad4[120];
    char m_OwnerRef[16]; // 1432

    inline void SetLifeAndOwner(CActorBase* owner, float life) {
        m_LifeTime = life;
        link__t8safe_ptr1Z6CActorP6CActor(&m_OwnerRef, owner);
    }
};

struct CBaseNormalYabuLayout : CActorBase {
    char pad3[1216];
    char m_WraithList[16]; // 1492
};

extern "C" int SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3(
    CBaseNormalYabuLayout* self, const vector3& dir) {
    vector3 fwd = ForwardInWorld__6CActorCFv(self);
    float eps = lbl_80282344;
    fwd.Normalise(eps);

    vector3 perp = dir;
    perp.Normalise(eps);

    SetTrackingId__6CActorFPCv(self, self);

    for (int i = 0; i < 5; i++) {
        CShadowWraith* child = (CShadowWraith*)SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
            self, lbl_80282330, lbl_80273E5C, 0, 0);

        vector3 scaled = perp;
        scaled *= ((float)i + lbl_8028233C);

        const vector3& selfPos = self->m_Pos;
        vector3 spawnPos = selfPos;
        spawnPos.X += scaled.X;
        spawnPos.Z += scaled.Z;

        vector3& f = (fwd *= lbl_80282340);
        spawnPos.X += f.X;
        spawnPos.Z += f.Z;
        spawnPos.Y = selfPos.Y + lbl_80282350;

        SetPosition__6CActorFRC7vector3(child, &spawnPos);

        child->m_Flags |= 2;
        child->m_Rot.Angles().Y = self->m_Rot.GetAngles().Y;

        child->SetLifeAndOwner(self, lbl_80282354);
        void* entry = Add_ActorInfoList(&self->m_WraithList, child);
        *(float*)entry = lbl_80282358;
    }

    return 5;
}
