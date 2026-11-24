// Vexx (GJXP51): fn_8018D5EC, 0x8018D5EC..0x8018EEA0 (6324 retail bytes).
// Complete scalar recovery; NonMatching. Retail uses inlined paired-single
// matrix operations. See analysis-notes/evidence/fn_8018d5ec-recovery-2026-11-23.md
// for verification limits and remaining floating-point/compiler differences.
struct D5ecVector { float x,y,z; };
struct D5ecMatrix { float v[16]; };
struct D5ecQuaternion { float x,y,z,w; };
struct D5ecCollision { char storage[160]; };
struct D5ecActor {
    char pad0[88]; void* level;
    char pad92[100]; float height;
    char pad196[48]; int quaternionActive;
    D5ecQuaternion quaternion; D5ecVector angles;
    char pad276[52]; D5ecMatrix transform;
    char pad392[3376]; D5ecMatrix result;
};
extern "C" {
extern const float lbl_8027C46C;
extern const float lbl_8027C470;
extern const float lbl_8027C474;
extern const float lbl_8027C478;
extern const float lbl_8027C47C;
extern const float lbl_8027C480;
extern const float lbl_8027C484;
extern const float lbl_8027C488;
extern const float lbl_8027C48C;
extern const float lbl_8027C490;
extern const float lbl_8027C494;
extern const float lbl_8027C498;
extern const float lbl_8027C49C;
extern const float lbl_8027C4A0;
extern const float lbl_8027C4A4;
float x_cos__Ff(float);
float x_sin__Ff(float);
float x_sqrt__Ff(float);
float x_atan2__Fff(float,float);
float x_1oversqrt__Ff(float);
void x_sincos__FfRfRf(float,float&,float&);
void BuildAngles__15CSchizoRotationFRC10quaternion(D5ecVector*,const D5ecQuaternion*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*,D5ecCollision*,const D5ecActor*,int,const D5ecVector*,const D5ecVector*,float);
void FaceNormal__10CCollisionCFv(D5ecVector*,const D5ecCollision*);
}
static inline void identity(D5ecMatrix& m) {
    for(int i=0;i<16;++i) m.v[i]=lbl_8027C46C;
    m.v[0]=m.v[5]=m.v[10]=m.v[15]=lbl_8027C470;
}
static inline D5ecMatrix multiply(const D5ecMatrix& a,const D5ecMatrix& b) {
    D5ecMatrix r;
    for(int i=0;i<4;++i) for(int j=0;j<4;++j)
        r.v[i*4+j]=((a.v[i*4]*b.v[j]+a.v[i*4+1]*b.v[4+j])
            +a.v[i*4+2]*b.v[8+j])+a.v[i*4+3]*b.v[12+j];
    return r;
}
static inline D5ecVector transform(const D5ecVector& v,const D5ecMatrix& m) {
    D5ecVector r;
    r.x=(v.x*m.v[0]+v.y*m.v[4])+v.z*m.v[8]+m.v[12];
    r.y=(v.x*m.v[1]+v.y*m.v[5])+v.z*m.v[9]+m.v[13];
    r.z=(v.x*m.v[2]+v.y*m.v[6])+v.z*m.v[10]+m.v[14];
    return r;
}
static inline float absolute(float f) { return f<lbl_8027C46C ? -f:f; }
static inline void inverseGeneral(D5ecMatrix& out,const D5ecMatrix& in) {
    float a[4][8]; int rows[4];
    for(int i=0;i<4;++i) {
        rows[i]=i;
        for(int j=0;j<4;++j) { a[i][j]=in.v[i*4+j]; a[i][j+4]=i==j?lbl_8027C470:lbl_8027C46C; }
    }
    for(int column=0;column<4;++column) {
        int pivot=column;
        float largest=absolute(a[rows[column]][column]);
        for(int row=column+1;row<4;++row) {
            float value=absolute(a[rows[row]][column]);
            if(largest<value) { largest=value; pivot=row; }
        }
        int saved=rows[column]; rows[column]=rows[pivot]; rows[pivot]=saved;
        float divisor=a[rows[column]][column];
        if(divisor==lbl_8027C46C) return;
        a[rows[column]][column]=lbl_8027C470;
        for(int j=column+1;j<8;++j) a[rows[column]][j]/=divisor;
        for(int row=column+1;row<4;++row) {
            float multiplier=-a[rows[row]][column];
            if(multiplier!=lbl_8027C46C) {
                a[rows[row]][column]=lbl_8027C46C;
                for(int j=column+1;j<8;++j)
                    a[rows[row]][j]=multiplier*a[rows[column]][j]+a[rows[row]][j];
            }
        }
    }
    for(int column=3;column>0;--column) for(int row=column-1;row>=0;--row) {
        float multiplier=a[rows[row]][column];
        for(int j=column;j<8;++j)
            a[rows[row]][j]-=multiplier*a[rows[column]][j];
    }
    for(int i=0;i<4;++i) for(int j=0;j<4;++j) out.v[i*4+j]=a[rows[i]][j+4];
}
static inline void inverseAffine(D5ecMatrix& out,const D5ecMatrix& a) {
    float c0=a.v[4]*a.v[10]-a.v[6]*a.v[8];
    float c1=a.v[5]*a.v[10]-a.v[6]*a.v[9];
    float c2=a.v[4]*a.v[9]-a.v[5]*a.v[8];
    float det=a.v[0]*c1-a.v[1]*c0+a.v[2]*c2;
    if(absolute(det)<lbl_8027C49C) return;
    float r=lbl_8027C470/det;
    out.v[0]=r*c1;
    out.v[1]=-r*(a.v[1]*a.v[10]-a.v[2]*a.v[9]);
    out.v[2]=r*(a.v[1]*a.v[6]-a.v[2]*a.v[5]);
    out.v[3]=lbl_8027C46C;
    out.v[4]=-r*c0;
    out.v[5]=r*(a.v[0]*a.v[10]-a.v[2]*a.v[8]);
    out.v[6]=-r*(a.v[0]*a.v[6]-a.v[2]*a.v[4]);
    out.v[7]=lbl_8027C46C;
    out.v[8]=r*c2;
    out.v[9]=-r*(a.v[0]*a.v[9]-a.v[1]*a.v[8]);
    out.v[10]=r*(a.v[0]*a.v[5]-a.v[1]*a.v[4]);
    out.v[11]=lbl_8027C46C;
    for(int j=0;j<3;++j)
        out.v[12+j]=-((a.v[12]*out.v[j]+a.v[13]*out.v[4+j])+a.v[14]*out.v[8+j]);
    out.v[15]=lbl_8027C470;
}
static inline D5ecMatrix euler(const D5ecVector& angles) {
    float sx,cx,sy,cy,sz,cz;
    x_sincos__FfRfRf(angles.x,sx,cx);
    x_sincos__FfRfRf(angles.y,sy,cy);
    x_sincos__FfRfRf(angles.z,sz,cz);
    D5ecMatrix m; identity(m);
    m.v[0]=cy*cz+sx*sy*sz;
    m.v[1]=cx*sz;
    m.v[2]=cy*sx*sz-sy*cz;
    m.v[4]=sy*sx*cz-cy*sz;
    m.v[5]=cx*cz;
    m.v[6]=sy*sz+cy*sx*cz;
    m.v[8]=cx*sy;
    m.v[9]=-sx;
    m.v[10]=cx*cy;
    return m;
}
static inline D5ecMatrix axisAngle(const D5ecVector& n,float angle) {
    float c=x_cos__Ff(angle),s=x_sin__Ff(angle),t=lbl_8027C470-c;
    D5ecMatrix m; identity(m);
    m.v[0]=(lbl_8027C470-n.x*n.x)*c+n.x*n.x;
    m.v[1]=n.x*n.y*t+n.z*s;
    m.v[2]=n.x*n.z*t-n.y*s;
    m.v[4]=n.x*n.y*t-n.z*s;
    m.v[5]=(lbl_8027C470-n.y*n.y)*c+n.y*n.y;
    m.v[6]=n.y*n.z*t+n.x*s;
    m.v[8]=n.x*n.z*t+n.y*s;
    m.v[9]=n.y*n.z*t-n.x*s;
    m.v[10]=(lbl_8027C470-n.z*n.z)*c+n.z*n.z;
    return m;
}
static inline void normalize(D5ecVector& v) {
    float length=(v.x*v.x+v.y*v.y)+v.z*v.z;
    if(length>=lbl_8027C4A0) {
        float r=x_1oversqrt__Ff(length); v.x*=r;v.y*=r;v.z*=r;
    } else {
        D5ecVector scaled; scaled.x=v.x*lbl_8027C4A4; scaled.y=v.y*lbl_8027C4A4; scaled.z=v.z*lbl_8027C4A4;
        length=(scaled.x*scaled.x+scaled.y*scaled.y)+scaled.z*scaled.z;
        if(length>=lbl_8027C4A0) {
            float r=x_1oversqrt__Ff(length);v.x=scaled.x*r;v.y=scaled.y*r;v.z=scaled.z*r;
        }
    }
}
extern "C" D5ecMatrix* fn_8018D5EC(const D5ecMatrix* input,int unused4,int unused5,int mode,D5ecActor* actor) {
    D5ecMatrix product=multiply(*input,actor->transform);
    D5ecVector height; height.x=lbl_8027C46C; height.y=actor->height; height.z=lbl_8027C46C;
    // The original transforms a direction here (translation is omitted).
    D5ecMatrix actorRotation=actor->transform;
    actorRotation.v[12]=actorRotation.v[13]=actorRotation.v[14]=lbl_8027C46C;
    D5ecVector offset=transform(height,actorRotation);
    product.v[12]+=offset.x;product.v[13]+=offset.y;product.v[14]+=offset.z;
    D5ecVector position; position.x=product.v[12]; position.y=product.v[13]; position.z=product.v[14];
    D5ecVector angles;
    if(mode==51) { angles.x=lbl_8027C474;angles.y=lbl_8027C478;angles.z=lbl_8027C47C; }
    else { angles.x=lbl_8027C484;angles.y=lbl_8027C488;angles.z=lbl_8027C48C; }
    angles.x*=lbl_8027C480;
    angles.y*=lbl_8027C480;
    angles.z*=lbl_8027C480;
    D5ecMatrix basis=euler(angles),inverse=basis;
    inverseGeneral(inverse,basis);
    D5ecVector up; up.x=lbl_8027C46C; up.y=lbl_8027C470; up.z=lbl_8027C46C;
    D5ecVector axis=transform(up,inverse);
    D5ecVector actorAngles;
    if(actor->quaternionActive) BuildAngles__15CSchizoRotationFRC10quaternion(&actorAngles,&actor->quaternion);
    else actorAngles=actor->angles;
    D5ecMatrix yaw=axisAngle(axis,actorAngles.y);
    D5ecMatrix correction=multiply(yaw,basis);
    D5ecCollision collision;
    D5ecVector origin; origin.x=position.x; origin.y=position.y+lbl_8027C494; origin.z=position.z;
    D5ecVector down; down.x=lbl_8027C46C; down.y=lbl_8027C498; down.z=lbl_8027C46C;
    if(FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        actor->level,&collision,actor,3,&origin,&down,lbl_8027C490)) {
        D5ecVector normal; FaceNormal__10CCollisionCFv(&normal,&collision);
        D5ecVector tangent; tangent.x=-normal.z; tangent.y=lbl_8027C46C; tangent.z=normal.x;
        float length=x_sqrt__Ff((tangent.x*tangent.x+tangent.y*tangent.y)+tangent.z*tangent.z);
        if(length>lbl_8027C49C) {
            normalize(tangent);
            D5ecVector slope; slope.x=tangent.y*normal.z-tangent.z*normal.y; slope.y=tangent.z*normal.x-tangent.x*normal.z; slope.z=tangent.x*normal.y-tangent.y*normal.x;
            normalize(slope);
            D5ecVector rawAxis; rawAxis.x=-normal.z; rawAxis.y=lbl_8027C46C; rawAxis.z=normal.x;
            D5ecMatrix invCorrection=correction;
            inverseAffine(invCorrection,correction);
            axis=transform(rawAxis,invCorrection);
            float tilt=-x_atan2__Fff(slope.y,x_sqrt__Ff(slope.x*slope.x+slope.z*slope.z));
            D5ecMatrix rotation=axisAngle(axis,tilt);
            correction=multiply(rotation,correction);
        }
    }
    actor->result=product;
    inverseAffine(actor->result,product);
    actor->result=multiply(correction,actor->result);
    return &actor->result;
}
