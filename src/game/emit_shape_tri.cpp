// Vexx (GJXP51) - emit_shape_tri
// Range: 0x8008CBE8 - 0x8008E0C0. The end of CEmit: sphere edge and triangle shapes, the constructor and the small members.
#include "game/safe_ptr.hpp"

struct vector3 {
    float X, Y, Z;
    vector3() {}
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    void Set(float x, float y, float z) { X = x; Y = y; Z = z; }
    vector3(const vector3& v) : X(v.X), Y(v.Y), Z(v.Z) {}
};

struct matrix4;
extern "C" {
void x_sincos__FfRfRf(float, float&, float&);
matrix4 fn_802213BC(const matrix4&, const matrix4&);
}

struct matrix4 {
    float M[4][4];

    inline void RotateX(float rad) {
        if (rad != 0.0f) {
            float s, c;
            x_sincos__FfRfRf(rad, s, c);
            matrix4 rot;
            rot.M[0][1] = rot.M[0][2] = rot.M[0][3] =
            rot.M[1][0] = rot.M[1][3] =
            rot.M[2][0] = rot.M[2][3] =
            rot.M[3][0] = rot.M[3][1] = rot.M[3][2] = 0.0f;
            rot.M[0][0] = rot.M[3][3] = 1.0f;
            rot.M[1][1] = c;
            rot.M[2][1] = -s;
            rot.M[1][2] = s;
            rot.M[2][2] = c;
            *this = fn_802213BC(rot, *this);
        }
    }

    inline void RotateY(float rad) {
        if (rad != 0.0f) {
            float s, c;
            x_sincos__FfRfRf(rad, s, c);
            matrix4 rot;
            rot.M[0][1] = rot.M[0][3] = rot.M[1][0] = rot.M[1][2] = rot.M[1][3] =
            rot.M[2][1] = rot.M[2][3] = rot.M[3][0] = rot.M[3][1] = rot.M[3][2] = 0.0f;
            rot.M[1][1] = rot.M[3][3] = 1.0f;
            rot.M[0][0] = c;
            rot.M[2][0] = s;
            rot.M[0][2] = -s;
            rot.M[2][2] = c;
            *this = fn_802213BC(rot, *this);
        }
    }

    inline void SetTranslation(const vector3& T) {
        M[3][0] = T.X;
        M[3][1] = T.Y;
        M[3][2] = T.Z;
    }
};

struct CEmitDef {
    unsigned int unk00;
    unsigned int unk04;
    unsigned char bytes8[0x38];
    vector3 unk40;              // 0x40: size of the shape
    unsigned char bytes76[0x6C];
    unsigned int unkB8;         // 0xB8: number of points
};

// Progress of the emitter over the points of its shape.
struct CEmitShapeData {
    unsigned int unk00;
    float unk04;                // 0x04
    float unk08;                // 0x08
    float unk0C;                // 0x0C
    float unk10;                // 0x10
    float unk14;                // 0x14
    float unk18;                // 0x18
    float unk1C;                // 0x1C
    float unk20;                // 0x20
    float unk24;                // 0x24
    float unk28;                // 0x28
    float unk2C;                // 0x2C
    float unk30;                // 0x30
    unsigned int unk34;         // 0x34
    unsigned char bytes56[0x0C];
    unsigned int unk44;         // 0x44
    unsigned int unk48;         // 0x48
    unsigned int unk4C;         // 0x4C
    unsigned int unk50;         // 0x50
    unsigned int unk54;         // 0x54
    unsigned int unk58;         // 0x58
};

struct radian3f;
struct CParticleSystem {
    unsigned char pad00[17472];
    void* memory;               // 17472
};
struct CParticleFlags {
    unsigned int bits;
    int IsEmitter() const {
        int set = 1;
        if ((bits & 1) == 0)
            set = 0;
        return set;
    }
    int IsDead() const {
        int set = 1;
        if ((bits & 0x40000000) == 0)
            set = 0;
        return set;
    }
};

// The actor that an emitter belongs to.
struct EmitterOwner {
    int words0[2];
    safe_ptr<CActor> actor;     // 8
    int words20;
    int words24[2];
    EmitterOwner();
    void Release() { actor.~safe_ptr(); }
    void SetActor(CActor* value) { actor.link(value); }
};
extern "C" void fn_80226AA8(EmitterOwner*);
inline EmitterOwner::EmitterOwner() { fn_80226AA8(this); }

class CParticle {
public:
    CParticle();
    unsigned char pad00[8];
    CParticleFlags flags;       // 8
    unsigned char pad0C[60];
    CParticleSystem* system;    // 72
    CParticle* parent;          // 76
    unsigned char pad50[108];
    int trackingId;             // 188
    unsigned char padC0[228];
    CParticle* previous;        // 420
    CParticle* next;            // 424
    unsigned char pad1AC[24];
    virtual void v01();         // 452: table of virtual functions
    virtual void SetTrackingId(int id);
    virtual void SetRenderDisabled(int disabled);
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void Collect(void* a, void* b, int* count, void* c);
    virtual void v09();
    virtual void v10();
    virtual void Remove();
    virtual void v12();
    virtual void RemoveChildren();
    virtual void v14();
    virtual int Level();
    virtual unsigned int GetCount();
    virtual CActor* GetActorFromRoot();
    virtual CActor* GetActor();
};

class CEmit : public CParticle {
public:
    CEmit();
    virtual void v01();
    EmitterOwner owner;         // 456
    CEmitDef* unk1E8;           // 488
    unsigned char pad1EC[4];
    float unk1F0;               // 496
    int level;                  // 500
    int unk1F8;                 // 504
    int unk1FC;                 // 508
    unsigned char pad200[4];
    int unk204;                 // 516
    CParticle* children;        // 520
    CEmitShapeData* unk20C;     // 524
};

extern "C" void* fn_8008D96C(CEmit* self);

static inline float x_abs(float v) { return (v < 0.0f) ? -v : v; }

float x_frand(float, float);
int x_rand(void);
float x_sqrt(float);
float x_sin(float);
float x_atan2(float, float);

// Number of points on the largest ring.
static inline unsigned int RingCount(unsigned int points, float arc) {
    return (unsigned int)x_sqrt((float)points * (12.566371f / arc));
}

extern "C" {
int fn_80234880(CEmitDef*, unsigned int);
void Place__9CParticleFRC7vector3RC7radian3f(CParticle*, const vector3&, const radian3f&, float);
void __dt__9CParticleFv(CEmit*, int);
void Remove__9CParticleFv(CEmit*);
void Delete__21CParticleSystemMemoryFP5CEmit(void* memory, CEmit* emitter);
void __dl__19CGameClassAllocatorPv(void*);
void ParticleTellActorWeDied(CEmit*, CActor*);
void AddParticleVelocity(CParticle*, const vector3&);       // CParticle::AddVelocity
void RemoveParticleReferences(CParticle*);                  // CParticle::RemoveParticleReferences
void SetParticleTrackingId(CParticle*, int);                // CParticle::SetTrackingId
extern char _5CEmit_virtual_table[];
extern EmitterOwner lbl_803081FC;

// ShapeSphereEdge: points on the surface of a sphere
int ShapeSphereEdge__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float phi, theta, r;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    unsigned int pts = self->unk1E8->unkB8;
    int flag8 = fn_80234880(self->unk1E8, 8);
    const vector3& size = self->unk1E8->unk40;

    if (numPts == 0) {
        float halfArc = size.Y * 0.5f;
        phi = x_frand(-halfArc, halfArc);
        theta = x_frand(0.0f, 3.1415927f);
        r = size.X;
    } else {
        float arc = size.Y;
        if (count == 0) {
            float radius = size.X;
            data->unk48 = RingCount(numPts, arc);
            data->unk48 = (data->unk48 != 0) ? data->unk48 : 1u;
            data->unk58 = numPts / data->unk48;
            data->unk58 = (data->unk58 != 0) ? data->unk58 : 1u;
            data->unk08 = (arc * 0.5f) / (float)data->unk58;
            data->unk0C = 6.2831855f / (float)data->unk48;
            data->unk2C = radius;
        }
        if ((count % numPts) == 0) {
            data->unk48 = RingCount(pts, arc);
            data->unk48 = (data->unk48 != 0) ? data->unk48 : 1u;
            data->unk54 = 0;
            data->unk44 = 0;
            data->unk24 = -arc * 0.5f;
            data->unk28 = 0.0f;
            data->unk0C = 6.2831855f / (float)data->unk48;
        }
        phi = data->unk24;
        r = data->unk2C;
        theta = data->unk28;
        if (!(x_abs(phi) < 0.0001f) && !(x_abs(x_abs(data->unk24) - 3.1415927f) < 0.0001f) && data->unk44 < data->unk48 - 1) {
            data->unk44++;
            data->unk28 += data->unk0C;
        } else {
            float ring = x_abs(x_sin(data->unk24));
            data->unk48 = (unsigned int)(ring * x_sqrt((float)pts * (12.566371f / arc)));
            data->unk48 = (data->unk48 != 0) ? data->unk48 : 1u;
            data->unk0C = 6.2831855f / (float)data->unk48;
            data->unk44 = 0;
            data->unk28 = 0.0f;
            if (data->unk54 < data->unk58) {
                data->unk54++;
                data->unk24 += data->unk08;
            }
        }
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        mat->SetTranslation(vector3(0.0f, r, 0.0f));
        mat->RotateX(phi);
        mat->RotateY(theta);
        if (flag8 != 0) {
            if (x_abs(size.Y - 6.2831855f) < 0.0001f) {
                mat->RotateX(x_frand(0.0f, 3.1415927f));
            }
        }
    } else {
        float s, c;
        x_sincos__FfRfRf(phi, s, c);
        vector3 pos(0.0f, r * c, r * s);
        x_sincos__FfRfRf(theta, s, c);
        mat->SetTranslation(vector3(pos.Z * s, pos.Y, pos.Z * c));
    }
    return 0;
}

// ShapeTriEdge: points on the three edges of a triangle. The size holds the X of both upper corners and the height.
void ShapeTriEdge__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    vector3 pos;
    float t;
    CEmitShapeData* data = self->unk20C;
    unsigned int count = self->GetCount();
    unsigned int numPts = self->unk1E8->unkB8;
    unsigned int pts = self->unk1E8->unkB8;
    int isRandom = fn_80234880(self->unk1E8, 8);
    const vector3& size = self->unk1E8->unk40;

    if (count == 0) {
        data->unk20 = (size.X + size.Z) * 2.0f;
        data->unk08 = size.X;
        data->unk0C = x_sqrt(size.Y * size.Y + size.Z * size.Z);
        data->unk10 = x_sqrt((size.Y - size.X) * (size.Y - size.X) + size.Z * size.Z);
        data->unk20 = data->unk08 + data->unk0C + data->unk10;
    }
    if (numPts == 0) {
        t = x_frand(0.0f, data->unk20);
    } else {
        if (count == 0) {
            data->unk34 = 0;
            data->unk14 = 0.0f;
            data->unk04 = data->unk20 / (float)numPts;
        }
        if (isRandom != 0) {
            data->unk14 = data->unk04 * (float)(x_rand() % numPts);
        }
        if (data->unk34 >= numPts) {
            data->unk34 = 0;
            data->unk14 = 0.0f;
        }
        t = data->unk14;
        data->unk34++;
        data->unk14 += data->unk04;
    }

    if (t < data->unk08) {
        pos.Set(t, 0.0f, 0.0f);
    } else if (t > data->unk08 + data->unk10) {
        float part = 1.0f - (t - data->unk08 - data->unk10) / data->unk0C;
        pos.Set(part * size.Y, 0.0f, part * size.Z);
    } else {
        float part = (t - data->unk08) / data->unk10;
        pos.Set(size.X + part * (size.Y - size.X), 0.0f, part * size.Z);
    }

    if (fn_80234880(self->unk1E8, 4) != 0) {
        float centerX = (size.X + size.Y) / 3.0f;
        float centerZ = size.Z / 3.0f;
        float angle = x_atan2(pos.X - centerX, pos.Z - centerZ);
        mat->RotateX(1.5707964f);
        mat->RotateY(angle);
    }
    mat->SetTranslation(pos);
}

// Destructor
void fn_8008D904(CEmit* self, int flags) {
    *reinterpret_cast<char**>(reinterpret_cast<char*>(self) + 452) = _5CEmit_virtual_table;
    __dl__19CGameClassAllocatorPv(fn_8008D96C(self));
    self->owner.Release();
    __dt__9CParticleFv(self, flags);
}
int fn_8008D95C(CEmit* self) { return self->level; }
int fn_8008D964(CEmit* self) { return self->unk1F8; }
void* fn_8008D96C(CEmit* self) { return self->unk20C; }
// GetActor
CActor* fn_8008D974(CEmit* self) { return self->owner.actor; }
int fn_8008D998(CEmit* self) { return self->owner.words0[1]; }

}

CEmit::CEmit() {
    flags.bits |= 1;
    level = 0;
    unk1F8 = 0;
    unk20C = 0;
    owner.SetActor(0);
    SetParticleTrackingId(this, 0);
    unk1FC = 0;
    children = 0;
    unk204 = 0;
}

extern "C" {
void Delete__5CEmitFv(CEmit* self) {
    RemoveParticleReferences(self);
    Delete__21CParticleSystemMemoryFP5CEmit(self->system->memory, self);
}
void fn_8008DA70() {}
int fn_8008DA74() { return 2; }

void fn_8008DA7C(CEmit* self, void* a, void* b, int* count, void* c) {
    ++*count;
    for (CParticle* child = self->children; child; child = child->next)
        child->Collect(a, b, count, c);
}
void fn_8008DAFC() {}

// AddVelocity
void AddVelocity__5CEmitFRC7vector3(CEmit* self, const vector3& velocity) {
    AddParticleVelocity(self, velocity);
    for (CParticle* child = self->children; child; child = child->next)
        AddParticleVelocity(child, velocity);
}
// Place
void Place__5CEmitFRC7vector3RC7radian3f(CEmit* self, const vector3& position, const radian3f& rotation, float scale) {
    Place__9CParticleFRC7vector3RC7radian3f(self, position, rotation, scale);
    for (CParticle* child = self->children; child; child = child->next)
        Place__9CParticleFRC7vector3RC7radian3f(child, position, rotation, scale);
}
// SetTrackingId
void SetGameSpecificData__5CEmitFUi(CEmit* self, int id) {
    self->trackingId = id;
    for (CParticle* child = self->children; child; child = child->next)
        child->SetTrackingId(id);
}
void fn_8008DC20(CEmit* self, float value) {
    self->unk1F0 = value;
    for (CParticle* child = self->children; child; child = child->next)
        if (child->flags.IsEmitter())
            fn_8008DC20(static_cast<CEmit*>(child), value);
}
void fn_8008DC94() {
    lbl_803081FC.Release();
}
void Remove__5CEmitFv(CEmit* self) {
    while (self->children)
        self->children->Remove();
    Remove__9CParticleFv(self);
}
// RemoveChildren
void CheckRemove__5CEmitFv(CEmit* self) {
    CParticle* child = self->children;
    while (child) {
        if (!child->flags.IsDead()) {
            CParticle* dead = child;
            child = child->next;
            dead->Remove();
        } else {
            if (child->flags.IsEmitter())
                child->RemoveChildren();
            child = child->next;
        }
    }
}
void AddChild__5CEmitFP9CParticle(CEmit* self, CParticle* child) {
    self->level = self->Level() + 1;
    if (self->children) {
        self->children->previous = child;
        child->next = self->children;
    }
    self->children = child;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80263374[] = "Blocking on an async load for CRC=%x.\n";
// No function here reads these: they belong to functions that the original linker removed.
extern const float lbl_8026339C[2] = {-1.0f, 0.0f};

// ShapeTri: a point inside the triangle
void ShapeTri__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    const vector3& size = self->unk1E8->unk40;
    float x0 = size.X;
    float x1 = size.Y;
    float z1 = size.Z;
    float a = x_frand(0.0f, 1.0f);
    float b = x_frand(0.0f, 1.0f);
    if (a + b > 1.0f) {
        a = 1.0f - a;
        b = 1.0f - b;
    }
    mat->SetTranslation(vector3(x0 * a + x1 * b, 0.0f, z1 * b));
}
// ShapeTriCenter
void ShapeTriCenter__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    const vector3& size = self->unk1E8->unk40;
    mat->SetTranslation(vector3((size.X + size.Y) / 3.0f, 0.0f, size.Z / 3.0f));
}

// GetActorFromRoot
CActor* GetActorFromRoot__5CEmitCFv(CEmit* self) {
    if (self->parent)
        return self->parent->GetActorFromRoot();
    return self->GetActor();
}
// SetRenderDisabled
void SetRenderDisabled__5CEmitFi(CEmit* self, int disabled) {
    if (disabled)
        self->flags.bits |= 0x10000;
    else
        self->flags.bits &= ~0x10000;
    for (CParticle* child = self->children; child; child = child->next) {
        if (child->flags.IsEmitter())
            static_cast<CEmit*>(child)->SetRenderDisabled(disabled);
        else
            child->SetRenderDisabled(disabled);
    }
}
void TellActorWeDied(CEmit* self) {
    CActor* actor = self->GetActor();
    if (actor) {
        ParticleTellActorWeDied(self, actor);
        self->owner.SetActor(0);
    }
}
}
