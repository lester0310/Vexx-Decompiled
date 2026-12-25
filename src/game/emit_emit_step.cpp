// Retail text 0x80087610..0x80088288.
class CActor;
class CEmit;
struct CEmitDef;

struct matrix4;

extern "C" {
    
    
    
    
    
    int CameraDistanceAcceptable__5CEmitFv(CEmit*);
    int fn_80234880(CEmitDef*, unsigned int);
    void EmitSome__5CEmitFUiff(CEmit*, unsigned int, float, float);
    int GetPosFromShape__5CEmitFR7matrix4(CEmit*, matrix4*);
    void SetEmitAngle__5CEmitFR7matrix4(CEmit*, matrix4*);
    void CheckEmit__5CEmitFf(CEmit*, float);
}

float x_frand(float, float);

#define EMIT_MIN(a, b) (((a) < (b)) ? (a) : (b))

struct vector3 {
    float x, y, z;
    inline vector3() {}
    inline vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

inline vector3 operator+(const vector3& a, const vector3& b) {
    return vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct matrix4;
extern "C" matrix4 fn_802213BC(const matrix4&, const matrix4&);
extern "C" {
    void x_sincos__FfRfRf(float, float&, float&);
}

struct matrix4 {
    float m[4][4];
    inline vector3 GetTranslation() const {
        return vector3(m[3][0], m[3][1], m[3][2]);
    }
inline void Identity() {
    m[0][1] = m[0][2] = m[0][3] =
    m[1][0] = m[1][2] = m[1][3] =
    m[2][0] = m[2][1] = m[2][3] =
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
}



inline void RotateZ(float rad) {
 if (rad != 0.0f) { float s,c; x_sincos__FfRfRf(rad,s,c); matrix4 rot;
 rot.m[0][2]=rot.m[0][3]=rot.m[1][2]=rot.m[1][3]=rot.m[2][0]=rot.m[2][1]=rot.m[2][3]=rot.m[3][0]=rot.m[3][1]=rot.m[3][2]=0.0f;
 rot.m[2][2]=rot.m[3][3]=1.0f; rot.m[0][0]=c; rot.m[1][0]=-s; rot.m[0][1]=s; rot.m[1][1]=c; *this=fn_802213BC(rot,*this); }
}
inline void RotateY(float rad) {
 if (rad != 0.0f) { float s,c; x_sincos__FfRfRf(rad,s,c); matrix4 rot;
 rot.m[0][1]=rot.m[0][3]=rot.m[1][0]=rot.m[1][2]=rot.m[1][3]=rot.m[2][1]=rot.m[2][3]=rot.m[3][0]=rot.m[3][1]=rot.m[3][2]=0.0f;
 rot.m[1][1]=rot.m[3][3]=1.0f; rot.m[0][0]=c; rot.m[2][0]=s; rot.m[0][2]=-s; rot.m[2][2]=c; *this=fn_802213BC(rot,*this); }
}

};

struct CPlane {
    float x, y, z, d;
};

struct CPartDef {
    unsigned char pad00[0x270];
    float unk270;                // 0x270 (624)
};

struct CEmitDef {
    unsigned int unk00;          // 0x00
    int unk04;                   // 0x04
    unsigned int unk08;          // 0x08
    unsigned int unk0C;          // 0x0C (12)
    unsigned int unk10;          // 0x10 (16)
    unsigned char pad14[0x0C];
    float unk20;                 // 0x20 (32)
    float unk24;                 // 0x24 (36)
    unsigned char pad28[0x50];
    matrix4 unk78;               // 0x78 (120)
    unsigned int unkB8;          // 0xB8 (184)
    float unkBC;                 // 0xBC (188)

    inline unsigned int GetMaxActive() const { return unk0C; }
    inline unsigned int GetMaxTotal() const { return unk10; }
    inline float GetRate() const { return unk20; }
};


struct CParticleSystem {
    unsigned char pad00[0x14];
    unsigned int unk14;          // 0x14 (20)
    unsigned char pad18[0x08];
    unsigned int unk20;          // 0x20 (32)
    unsigned char pad24[0x24];
    int unk48;                   // 0x48 (72)
    unsigned char pad4C[0x4250];
    CPlane planes[6];            // 0x429C (17052)
    int numPlanes;               // 0x42FC (17148)
inline int GetNumFreeParticles() const {
    int used=(int)unk20; return (int)unk14-used;
}

inline int IsSphereOutsideFrustum(vector3 pos, float radius) const {
    if (numPlanes <= 0) return 0;
    if (planes[0].x * pos.x + planes[0].y * pos.y + planes[0].z * pos.z + planes[0].d < -radius) return 1;
    if (numPlanes <= 1) return 0;
    if (planes[1].x * pos.x + planes[1].y * pos.y + planes[1].z * pos.z + planes[1].d < -radius) return 1;
    if (numPlanes <= 2) return 0;
    if (planes[2].x * pos.x + planes[2].y * pos.y + planes[2].z * pos.z + planes[2].d < -radius) return 1;
    if (numPlanes <= 3) return 0;
    if (planes[3].x * pos.x + planes[3].y * pos.y + planes[3].z * pos.z + planes[3].d < -radius) return 1;
    if (numPlanes <= 4) return 0;
    if (planes[4].x * pos.x + planes[4].y * pos.y + planes[4].z * pos.z + planes[4].d < -radius) return 1;
    if (numPlanes <= 5) return 0;
    if (planes[5].x * pos.x + planes[5].y * pos.y + planes[5].z * pos.z + planes[5].d < -radius) return 1;
    return 0;
}

};

class CParticle {
public:
    unsigned char pad00[0x08];
    unsigned int flags;          // 0x08
    unsigned char pad0C[0x2C];
    float unk38;                 // 0x38 (56)
    unsigned char pad3C[0x08];
    CPartDef* unk44;             // 0x44 (68)
    CParticleSystem* unk48;      // 0x48 (72)
    unsigned char pad4C[0x2C];
    matrix4 unk78;               // 0x78 (120)
    unsigned char padB8[0x10C];  // -> _vptr at 0x1C4 (452)

    inline int HasFlag(unsigned int mask) const {
        return (flags & mask) ? 1 : 0;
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
    virtual unsigned int GetCount(); // slot 16 -> offset 128 (0x80)
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void EmitOne(float, int, const matrix4&); // slot 22 -> offset 176 (0xB0)

};

class CEmit : public CParticle {
public:
    unsigned char pad1C8[0x20];
    CEmitDef* unk1E8;            // 0x1E8 (488)
    float unk1EC;                // 0x1EC (492)
    float unk1F0;                // 0x1F0 (496)
    unsigned char pad1F4[0x08];
    unsigned int unk1FC;         // 0x1FC (508)
    unsigned int unk200;         // 0x200 (512)
    unsigned int unk204;         // 0x204 (516)
    unsigned char pad208[0x08];
    float unk210;                // 0x210 (528)

    inline int HasEmitFlag(unsigned int mask) const {
        int res = 0;
        if (unk204 & mask) res = 1;
        return res;
    }
};


void CheckEmit__5CEmitFf(CEmit* self, float time) {
    if (self->HasEmitFlag(1)) {
        return;
    }
    if (self->HasFlag(0x200)) {
        return;
    }
    if (self->unk1E8->GetMaxActive() != 0) {
        if (self->GetCount() >= self->unk1E8->GetMaxActive()) {
            self->unk204 |= 1;
            return;
        }
    }
    if ((self->unk1E8->GetMaxTotal() != 0 && self->unk1FC >= self->unk1E8->GetMaxTotal()) ||
        CameraDistanceAcceptable__5CEmitFv(self) == 0 ||
        (self->unk204 & 2) != 0 ||
        !self->HasFlag(0x8000)) {
        self->unk1F0 = time;
        return;
    }

    int numToEmit = 0;
    float elapsed = time - self->unk1F0;
    if (self->GetCount() == 0) {
        if (elapsed < self->unk210) {
            return;
        }
        elapsed -= self->unk210;
        numToEmit = 1;
        self->unk210 = self->unk1E8->GetRate() + x_frand(-self->unk1E8->unk24, self->unk1E8->unk24);
        self->unk1F0 = time - self->unk210;
    }

    float interval = self->unk210;
    if (interval < 0.00001f) {
        int maxByTotal = (self->unk1E8->GetMaxTotal() != 0) ? (int)(self->unk1E8->GetMaxTotal() - self->unk1FC) : 0x7fffffff;
        int maxByActive = (self->unk1E8->GetMaxActive() != 0) ? (int)(self->unk1E8->GetMaxActive() - self->GetCount()) : 0x7fffffff;
        numToEmit = EMIT_MIN(maxByTotal, maxByActive);
        if (numToEmit == 0x7fffffff) {
            numToEmit = 0;
        }
        if (fn_80234880(self->unk1E8, 1) != 0 && self->unk1E8->unk24 != 0.0f) {
            numToEmit = 1;
        }
    } else {
        numToEmit += (int)(elapsed / interval);
        if (self->unk1E8->GetMaxActive() != 0) {
            numToEmit = EMIT_MIN(numToEmit, (int)(self->unk1E8->GetMaxActive() - self->GetCount()));
        }
        if (self->unk1E8->GetMaxTotal() != 0) {
            numToEmit = EMIT_MIN(numToEmit, (int)(self->unk1E8->GetMaxTotal() - self->unk1FC));
        }
    }

    numToEmit = EMIT_MIN(numToEmit, self->unk48->GetNumFreeParticles());
    if (numToEmit > 0) {
        if (fn_80234880(self->unk1E8, 0x20) == 0 && self->unk48->unk48 != 0) {
            int culled;
            if (fn_80234880(self->unk1E8, 0x10) != 0) {
                CParticleSystem* sys = self->unk48;
                culled = sys->IsSphereOutsideFrustum(
                    self->unk78.GetTranslation() + self->unk1E8->unk78.GetTranslation(),
                    self->unk44->unk270 * self->unk38);
            } else {
                CParticleSystem* sys = self->unk48;
                culled = sys->IsSphereOutsideFrustum(
                    self->unk78.GetTranslation(),
                    self->unk44->unk270 * self->unk38);
            }
            if (culled != 0) {
                self->unk1F0 = time;
                return;
            }
        }
        EmitSome__5CEmitFUiff(self, numToEmit, interval, time);
        if (fn_80234880(self->unk1E8, 1) != 0) {
            self->unk210 = self->unk1E8->GetRate() + x_frand(-self->unk1E8->unk24, self->unk1E8->unk24);
        }
    }

    if (time - self->unk1F0 > interval) {
        self->unk1F0 = time - interval;
    }
}


static inline float AbsFloat(float x) {
    return (x < 0.0f) ? -x : x;
}

void EmitSome__5CEmitFUiff(CEmit* self, unsigned int count, float interval, float time) {
    float t = time;
    if (interval != 0.0f) {
        t = self->unk1F0;
    }
    for (unsigned int i = 0; i < count; i++) {
        matrix4 mat;
        t += interval;
        if (self->unk1E8->unk04 == 0 && AbsFloat(self->unk1E8->unkBC) < 0.0001f) {
            self->EmitOne(t, 0, mat);
        } else {
            mat.Identity();
            if (AbsFloat(self->unk1E8->unkBC) >= 0.0001f) {
                SetEmitAngle__5CEmitFR7matrix4(self, &mat);
            }
            if (self->unk1E8->unk04 != 0) {
                int done = GetPosFromShape__5CEmitFR7matrix4(self, &mat);
                self->EmitOne(t, 1, mat);
                if (done != 0) {
                    self->unk204 |= 1;
                    break;
                }
            } else {
                self->EmitOne(t, 1, mat);
            }
        }
    }
    self->unk1F0 = t;
}


extern "C" {
matrix4 fn_802213BC(const matrix4&, const matrix4&);
void ShapeLine__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeRect__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeRectEdge__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeCircle__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeCylinder__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeCone__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeConic__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapePyramid__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeEnagon__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeBox__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeBoxEdge__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeTri__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeTriCenter__5CEmitFR7matrix4(CEmit*, matrix4*);
void ShapeTriEdge__5CEmitFR7matrix4(CEmit*, matrix4*);
int ShapeSphere__5CEmitFR7matrix4(CEmit*, matrix4*);
int ShapeSphereEdge__5CEmitFR7matrix4(CEmit*, matrix4*);
}
int GetPosFromShape__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
 int done=0; switch(self->unk1E8->unk04) { case 0: break;
 case 1: ShapeLine__5CEmitFR7matrix4(self,mat); break; case 2: ShapeRect__5CEmitFR7matrix4(self,mat); break; case 3: ShapeRectEdge__5CEmitFR7matrix4(self,mat); break;
 case 7: ShapeCircle__5CEmitFR7matrix4(self,mat); break; case 12: case 13: ShapeCylinder__5CEmitFR7matrix4(self,mat); break; case 14: case 15: ShapeCone__5CEmitFR7matrix4(self,mat); break;
 case 16: case 17: ShapeConic__5CEmitFR7matrix4(self,mat); break; case 20: case 21: ShapePyramid__5CEmitFR7matrix4(self,mat); break; case 18: case 19: ShapeEnagon__5CEmitFR7matrix4(self,mat); break;
 case 10: ShapeBox__5CEmitFR7matrix4(self,mat); break; case 11: ShapeBoxEdge__5CEmitFR7matrix4(self,mat); break; case 8: done=ShapeSphere__5CEmitFR7matrix4(self,mat); break; case 9: done=ShapeSphereEdge__5CEmitFR7matrix4(self,mat); break;
 case 4: ShapeTri__5CEmitFR7matrix4(self,mat); break; case 6: ShapeTriCenter__5CEmitFR7matrix4(self,mat); break; case 5: ShapeTriEdge__5CEmitFR7matrix4(self,mat); break; } return done;
}
void SetEmitAngle__5CEmitFR7matrix4(CEmit* self, matrix4* mat) {
    float angleZ = x_frand(-self->unk1E8->unkBC, self->unk1E8->unkBC);
    float pi = 3.1415927f;
    float angleY = x_frand(-pi, pi);
    mat->RotateZ(angleZ);
    mat->RotateY(angleY);
}

