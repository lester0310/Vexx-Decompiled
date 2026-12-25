// Retail text 0x800870E8..0x80087610.
class CActor;
class CEmit;
class CParticle;
class CSpawnParticle;

extern "C" {
    extern const float lbl_80263140; // 0.0f
    extern const float lbl_80263144; // 1.0f
    int fn_802269FC(void*, unsigned int);
    void Spawn__9CParticleFRC14CSpawnParticle(CParticle*, const CSpawnParticle&);
    void Spawn__5CEmitFRC14CSpawnParticle(CEmit* const, const CSpawnParticle&);
    void UpdateAlphaFadeOut__5CEmitFv(CEmit*);
extern const float lbl_80263148; // -1.0f
extern const float lbl_8026314C; // 0.0f
void Advance__9CParticleFf(CEmit*, float);
void CheckEmit__5CEmitFf(CEmit*, float);
void Advance__5CEmitFf(CEmit*, float);


}

template <class T>
class safe_ptr {
public:
    unsigned int words[3];
    safe_ptr<T>& operator=(const safe_ptr<T>&);
};

class CGameClassAllocator {
public:
    static void* operator new(unsigned int);
};

struct CEmitAlloc100 : public CGameClassAllocator {
    unsigned char data[99];
};

typedef char check_emit_alloc_100[sizeof(CEmitAlloc100) == 100 ? 1 : -1];

struct CEmitDef {
    unsigned int unk00;
    unsigned int unk04;
};

struct CPartDef {
    unsigned char pad00[0x14];
    float unk14;
    unsigned char pad18[0x148];
    float unk160;
};

struct vector3 {
    float x, y, z;
    inline vector3() {}
    inline vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct matrix4 {
    float m[4][4];
    inline vector3 GetTranslation() const {
        return vector3(m[3][0], m[3][1], m[3][2]);
    }
};

struct CPlane { float x,y,z,d; };

struct CParticleView {
    unsigned char pad00[0x16C];
    int unk16C;                  // 0x16C (364)
};

struct CParticleSystem {
    unsigned int unk00;          // 0x00
    float unk04;                 // 0x04
    unsigned char pad08[0xA80];  // 0x08..0xA87
    CParticleView* unkA88;       // 0xA88 (2696)
    unsigned char padA8C[0x3810];// 0xA8C..0x429B
    CPlane planes[6];            // 0x429C (17052)
    int numPlanes;               // 0x42FC (17148)
};


struct CSpawnParticleVars {
    unsigned int unk00;
    unsigned int unk04;
    safe_ptr<CActor> actor;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
};

class CSpawnParticle {
public:
    unsigned int unk00;          // 0x00
    CEmitDef* unk04;             // 0x04
    CEmit* unk08;                // 0x08
    unsigned int unk0C;          // 0x0C
    float unk10;                 // 0x10
    float unk14;                 // 0x14
    unsigned char pad18[0x54];   // 0x18..0x6B
    CSpawnParticleVars vars;     // 0x6C (108), size 0x20
};

class CParticle {
public:
    unsigned char pad00[0x08];   // 0x00..0x07
    unsigned int flags;          // 0x08
    float unk0C;                 // 0x0C
    unsigned char pad10[0x34];   // 0x10..0x43
    CPartDef* unk44;             // 0x44 (68)
    CParticleSystem* unk48;      // 0x48 (72)
    CEmit* unk4C;                // 0x4C (76)
    float unk50;                 // 0x50 (80)
    unsigned char pad54[0x24];
    matrix4 unk78;
    unsigned char padB8[0xF0];
    CParticle* unk1A8;
    unsigned char pad1AC[0x18];
    inline int HasFlag(unsigned int mask) const { return (flags & mask) ? 1 : 0; }

    // Adjust count by ±1 if vtable offset lands at 136 or 152 instead of 144:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void Update(float);
    virtual void Kill();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual CActor* GetActor();

    void Spawn(const CSpawnParticle&);
};

class CEmit : public CParticle {
public:
    CSpawnParticleVars vars;     // 0x1C8 (456)
    CEmitDef* unk1E8;            // 0x1E8 (488)
    float unk1EC;                // 0x1EC (492)
    float unk1F0;                // 0x1F0 (496)
    unsigned int unk1F4;         // 0x1F4 (500)
    unsigned int unk1F8;         // 0x1F8 (504)
    unsigned int unk1FC;         // 0x1FC (508)
    float unk200;
    unsigned int unk204;
    CParticle* unk208;
    void* unk20C;                // 0x20C (524)
    float unk210;                // 0x210 (528)

    void Spawn(const CSpawnParticle&);
};

void ParticleAddToActor(CEmit*, CActor*);

static inline float ClampFloat(float val, float lo, float hi) {
    return (val <= lo) ? lo : ((val >= hi) ? hi : val);
}

void Spawn__5CEmitFRC14CSpawnParticle(CEmit* const self, const CSpawnParticle& params) {
 self->flags |= 1; self->unk1E8=params.unk04; self->unk4C=params.unk08; self->unk0C=params.unk10; self->unk1F0=params.unk10; self->unk210=params.unk14;
 if (self->unk1E8 != 0 && self->unk1E8->unk04 != 0) self->unk20C = new CEmitAlloc100;
 self->unk1F4=0; self->unk1F8=0; self->unk1FC=0; self->vars=params.vars;
 if (self->GetActor() != 0 && params.unk08 == 0) ParticleAddToActor(self,self->GetActor());
 Spawn__9CParticleFRC14CSpawnParticle(self,params);
}
void UpdateAlphaFadeOut__5CEmitFv(CEmit* self) {
 float val=self->unk48->unk04-self->unk0C;
 if (fn_802269FC(self->unk44,0x4000) != 0) val *= self->unk44->unk14;
 if (self->unk44->unk160 > lbl_80263140 && fn_802269FC(self->unk44,4) != 0 && self->unk44->unk160 > (self->unk50-val)) {
 val=(self->unk50-val)/self->unk44->unk160; val=ClampFloat(val,lbl_80263140,lbl_80263144);
 } else val=lbl_80263144;
 if (fn_802269FC(self->unk44,0x00400000) != 0) { CEmit* parent=self->unk4C; if (parent != 0) { if (parent->unk1EC < lbl_80263140) UpdateAlphaFadeOut__5CEmitFv(parent); val *= parent->unk1EC; } }
 self->unk1EC=val;
}


static inline int IsSphereOutsideFrustum(
    const CParticleSystem* sys, vector3 pos, float radius) {
    if (sys->numPlanes <= 0) return 0;
    if (sys->planes[0].x * pos.x + sys->planes[0].y * pos.y + sys->planes[0].z * pos.z + sys->planes[0].d < -radius) return 1;
    if (sys->numPlanes <= 1) return 0;
    if (sys->planes[1].x * pos.x + sys->planes[1].y * pos.y + sys->planes[1].z * pos.z + sys->planes[1].d < -radius) return 1;
    if (sys->numPlanes <= 2) return 0;
    if (sys->planes[2].x * pos.x + sys->planes[2].y * pos.y + sys->planes[2].z * pos.z + sys->planes[2].d < -radius) return 1;
    if (sys->numPlanes <= 3) return 0;
    if (sys->planes[3].x * pos.x + sys->planes[3].y * pos.y + sys->planes[3].z * pos.z + sys->planes[3].d < -radius) return 1;
    if (sys->numPlanes <= 4) return 0;
    if (sys->planes[4].x * pos.x + sys->planes[4].y * pos.y + sys->planes[4].z * pos.z + sys->planes[4].d < -radius) return 1;
    if (sys->numPlanes <= 5) return 0;
    if (sys->planes[5].x * pos.x + sys->planes[5].y * pos.y + sys->planes[5].z * pos.z + sys->planes[5].d < -radius) return 1;
    return 0;
}


void Advance__5CEmitFf(CEmit* self, float dt) {
    CParticle* dead = 0;
    float radius = self->unk200;
    self->unk1EC = lbl_80263148;
    if (radius > lbl_8026314C) {
        CParticleSystem* sys = self->unk48;
        if (sys->unkA88->unk16C != 0) {
            if (IsSphereOutsideFrustum(sys, self->unk78.GetTranslation(), radius)) {
                return;
            }
        }
    }
    Advance__9CParticleFf(self, dt);
    self->flags |= 0x00400000;
    CParticle* p = self->unk208;
    while (p != 0) {
        if (p->HasFlag(0x40000000)) {
            p->Update(dt);
        } else {
            dead = p;
        }
        p = p->unk1A8;
        if (dead != 0) {
            dead->Kill();
            dead = 0;
        }
    }
    if (self->unk1E8 != 0 && self->HasFlag(0x40000000) && !self->HasFlag(0x200)) {
        CheckEmit__5CEmitFf(self, dt);
    }
    self->flags &= ~0x00400000;
}

