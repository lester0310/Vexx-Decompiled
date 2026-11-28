// Vexx (GJXP51) - Span Area 1: fn_801892ec
// Address: 0x801892EC - 0x801895C8 (size 0x2DC)
// Symbol: fn_801892EC (fn_801892EC)

struct vector3 {
    float X, Y, Z;
};

struct quaternion {
    float X, Y, Z, W;
};

struct matrix4 {
    float m[4][4];
};

class CActor {
public:
    static vector3 m_ZeroVector;
    void* Refresh() const;
    void AddPhysics();
};

class CCollision {
public:
    void SourcePosition(vector3* out) const;
    void FaceNormal(vector3* out) const;
};

class CLevel {
public:
    int FindClosestBlockingCollisionFromSphere(CCollision& col, const CActor* actor, int mask, const vector3& start, const vector3& end, float radius) const;
};

struct CSchizoRotation {
    static void BuildAngles(vector3* out, const quaternion& q);
};

extern "C" {
    int fn_80199054(void* actor, CCollision* col);
    float x_atan2__Fff(float y, float x);
    int fn_801892EC(void* self);
}

extern "C" int fn_801892EC(void* self) {
    char* actor = (char*)self;
    vector3 v;
    v.X = 0.0f;
    v.Y = 0.0f;
    v.Z = -1.6f;

    if (*(unsigned char*)(actor + 50) != 0) {
        char* r9 = *(char**)(actor + 608);
        CActor* r3 = *(CActor**)(actor + 124);
        short offset = *(short*)(r9 + 776);
        void* target = actor + offset;
        void* arg = 0;
        if (r3 != 0) {
            arg = r3->Refresh();
        }
        typedef void (*Func)(void*, void*);
        Func fn = *(Func*)(r9 + 780);
        fn(target, arg);
        *(unsigned char*)(actor + 50) = 0;
    }

    matrix4* m = (matrix4*)(actor + 328);
    vector3 outVec;
    outVec.X = m->m[0][0] * v.X + m->m[1][0] * v.Y + m->m[2][0] * v.Z;
    outVec.Y = m->m[0][1] * v.X + m->m[1][1] * v.Y + m->m[2][1] * v.Z;
    outVec.Z = m->m[0][2] * v.X + m->m[1][2] * v.Y + m->m[2][2] * v.Z;

    char col[136];
    vector3 start = outVec;
    vector3 end = *(vector3*)(actor + 72);
    CLevel* level = *(CLevel**)(actor + 88);

    if (!level->FindClosestBlockingCollisionFromSphere(*(CCollision*)col, (CActor*)actor, 3, start, end, 0.2f)) {
        return 0;
    }

    if (!fn_80199054(actor, (CCollision*)col)) {
        return 0;
    }

    vector3 srcPos;
    ((CCollision*)col)->SourcePosition(&srcPos);

    vector3 diff;
    diff.X = srcPos.X - end.X;
    diff.Y = srcPos.Y - end.Y;
    diff.Z = srcPos.Z - end.Z;

    char* physics = *(char**)(actor + 276);
    const vector3* baseVel;
    if (physics != 0) {
        baseVel = (const vector3*)(physics + 28);
    } else {
        baseVel = &CActor::m_ZeroVector;
    }

    vector3 newVel;
    vector3 doubleDiff;
    doubleDiff.X = diff.X + diff.X;
    doubleDiff.Y = diff.Y + diff.Y;
    doubleDiff.Z = diff.Z + diff.Z;

    newVel.X = baseVel->X + doubleDiff.X;
    newVel.Y = baseVel->Y + doubleDiff.Y;
    newVel.Z = baseVel->Z + doubleDiff.Z;

    if (*(char**)(actor + 276) == 0) {
        ((CActor*)actor)->AddPhysics();
    }

    physics = *(char**)(actor + 276);
    *(vector3*)(physics + 28) = newVel;

    *(unsigned char*)(actor + 50) |= 2;

    if (*(int*)(actor + 244) != 0) {
        *(int*)(actor + 244) = 0;
        CSchizoRotation::BuildAngles((vector3*)&diff, *(const quaternion*)(actor + 248));
        *(vector3*)(actor + 264) = diff;
    }

    vector3 norm;
    ((CCollision*)col)->FaceNormal(&norm);
    *(float*)(actor + 268) = x_atan2__Fff(norm.X, norm.Z);

    return 1;
}
