// Vexx (GJXP51) - player_cliff_detection
// Address: 0x8016859C - 0x80168A24 (size 0x488)
// Symbol: Render__13CPlayerObjectFv
//
// CPlayerObject::Render (the unit name is historical). Built with -mps-float.
// Owns .rodata 0x80279ED8-0x80279EF4. Member names are descriptive.

extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

struct matrix4;
extern "C" matrix4* fn_80244798(matrix4*, const matrix4&); // operator*=

struct matrix4 {
    float m[4][4];

    matrix4() {}
    matrix4(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13,
            float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33) {
        m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
        m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
        m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
        m[3][0] = m30; m[3][1] = m31; m[3][2] = m32; m[3][3] = m33;
    }
    struct ZRotation {};
    matrix4(float angle, ZRotation) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        m[3][2] = 0.0f;
        m[3][1] = 0.0f;
        m[3][0] = 0.0f;
        m[2][3] = 0.0f;
        m[2][1] = 0.0f;
        m[2][0] = 0.0f;
        m[1][3] = 0.0f;
        m[1][2] = 0.0f;
        m[0][3] = 0.0f;
        m[0][2] = 0.0f;
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][0] = -s;
        m[0][1] = s;
        m[0][0] = c;
        m[1][1] = c;
    }
    void Translate(const vector3& v) {
        float x = m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z;
        float y = m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z;
        float z = m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z;
        float w = m[0][3] * v.x + m[1][3] * v.y + m[2][3] * v.z;
        m[3][0] += x;
        m[3][1] += y;
        m[3][2] += z;
        m[3][3] += w;
    }
    matrix4& operator*=(const matrix4& o) { return *fn_80244798(this, o); }
};

struct CActor;
struct CGame;

struct safe_ptr {
    CActor* m_actor;
    char pad4[12 - 4];
};

struct CMachineConnection {
    char pad0[232];
    int m_hotPoint; // 232
    int m_seat;     // 236
};

struct CHealth {
    int m_0;
    float m_value; // 4
    char pad8[20 - 8];
    float m_invulnerableTime; // 20
    float m_invulnerableLeft; // 24
};

// Texture used while the player flashes.
struct CFlashTexture {
    int m_0;
    int m_id; // 4
};

extern "C" {
extern CGame* _g_JinxedGame;
extern CFlashTexture lbl_8031CFD8[3];
extern safe_ptr m_pSumo__Q26Bosses6CSumo1;

int fn_801555B4(CGame*);
CActor* DrivingMachinePart__6CActorCFv(const CActor*);                                    // DrivingMachinePart
CMachineConnection* FindMachineConnection__6CActorCFP6CActor(const CActor*, const CActor*);         // FindMachineConnection
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, matrix4&);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
const vector3& fn_800D2394(const CActor*);                             // scale
void SetObjectToWorld__6CActorFRC7matrix4(CActor*, const matrix4&);                             // SetObjectToWorld
void Render__6CActorFv(CActor*);                                             // CActor::Render
void DRAW_SetL2W__FPC7matrix4PC7matrix4(const matrix4*, const matrix4*);                      // DRAW_SetL2W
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

struct CModel {
    char pad0[88];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void SetTexture(int id); // +368
};

struct CModelHolder {
    int m_0;
    CModel* m_model; // 4
};

// Restores the default local-to-world matrices when it goes out of scope. Inferred: retail reserves a
// stack slot for an object that no instruction uses, which a plain call at the end does not give.
struct CDrawScope {
    ~CDrawScope() { DRAW_SetL2W__FPC7matrix4PC7matrix4(0, 0); }
};

struct CActor {
    char pad0[144];
    CModelHolder* m_models; // 144
    char pad94[192 - 148];
    float m_height;         // 192
    char padC4[512 - 196];
    CHealth* m_health;      // 512

    CModel* Model() const { return m_models->m_model; }
    bool IsDead() const { return m_health == 0 || m_health->m_value <= 0.0f; }
    float InvulnerableLeft() const { return m_health ? m_health->m_invulnerableLeft : 0.0f; }
    float InvulnerableTime() const { return m_health ? m_health->m_invulnerableTime : 0.0f; }
};

struct CPlayerObject : CActor {
    char pad204[628 - 516];
    int m_flashTexture;  // 628
    int m_flashInterval; // 632
    int m_flashOn;       // 636
    int m_flashOff;      // 640
};

static inline const CFlashTexture& FlashTexture(int i) { return lbl_8031CFD8[i]; }

// Player Render: rides the hot point of the machine the player drives, flashes the texture while
// invulnerable, then draws the actor.
extern "C" void Render__13CPlayerObjectFv(CPlayerObject* self) {
    if (DrivingMachinePart__6CActorCFv(self)) {
        CActor* machine = DrivingMachinePart__6CActorCFv(self);
        CMachineConnection* link = FindMachineConnection__6CActorCFP6CActor(machine, self);
        if (link && link->m_seat >= 0 && link->m_hotPoint >= 0) {
            matrix4 world;
            GetHotPoint__6CActorCFiR7matrix4(machine, link->m_hotPoint, world);
            if (machine == __opP6CActor__Ct8safe_ptr1Z6CActor(&m_pSumo__Q26Bosses6CSumo1)) {
                const float side = -0.75f;
                const float drop = -0.6f;
                const float angle = -1.5707964f;
                world.Translate(vector3(side, -(self->m_height * fn_800D2394(self).y) + drop, 0.0f));
                world *= matrix4(angle, matrix4::ZRotation());
            } else {
                vector3 offset(0.0f, -(self->m_height * fn_800D2394(self).y), 0.0f);
                world.Translate(offset);
            }
            SetObjectToWorld__6CActorFRC7matrix4(self, world);
        }
    }
    if (!fn_801555B4(_g_JinxedGame)) {
        if (!self->IsDead()) {
            if (self->InvulnerableLeft() > 0.0001f || self->m_flashOn > 0) {
                CModel* model = self->Model();
                if (self->m_flashOff > 0) {
                    if (self->m_flashOff >= self->m_flashInterval) {
                        self->m_flashOff = 0;
                    } else {
                        self->m_flashOff++;
                    }
                } else if (self->m_flashOn > 0) {
                    if (self->m_flashOn > 1) {
                        model->SetTexture(-1);
                        self->m_flashOn = 0;
                        self->m_flashOff = 1;
                        self->m_flashInterval = 15 - (int)(self->InvulnerableLeft() / self->InvulnerableTime() * 15.0f);
                    } else {
                        self->m_flashOn++;
                    }
                } else {
                    model->SetTexture(FlashTexture(self->m_flashTexture).m_id);
                    self->m_flashOn = 1;
                }
            }
        } else {
            self->Model()->SetTexture(-1);
            self->m_flashOn = 0;
        }
    }
    CDrawScope scope;
    Render__6CActorFv(self);
}
