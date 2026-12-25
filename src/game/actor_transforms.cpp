// Actor position, orientation and scale. Only the accessed fields are identified.

extern "C" {

struct TransformVector {
    float x, y, z;
    void set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};

struct TransformQuaternion {
    float x, y, z, w;
};
TransformVector BuildAngles__15CSchizoRotationFRC10quaternion(const TransformQuaternion&);

struct TransformActor {
    char base[50];
    unsigned char dirty;
    char field33[21];
    TransformVector position;
    char gap[22];
    unsigned char flags;
    char gap2[17];
    TransformActor* parent;
    char gap3[20];
    TransformVector scale;
    char gap4[32];
    float height;
    char rest[36];
    TransformVector orientation;
    int useQuat;
    TransformQuaternion rotation;
    TransformVector angles;
    char gap5[52];
    float matrix[16];
    char gap6[216];
    char* methods;
    TransformVector getAngles() const {
        if (useQuat) return BuildAngles__15CSchizoRotationFRC10quaternion(rotation);
        return angles;
    }
    TransformVector& editAngles() {
        if (useQuat) {
            useQuat = 0;
            angles = BuildAngles__15CSchizoRotationFRC10quaternion(rotation);
        }
        return angles;
    }
};
void SetGridPlacements__6CActorFv(TransformActor*);
const TransformVector& fn_800D2394(const TransformActor*);

void fn_800D2B60(TransformActor* a, float x, float y, float z) {
    a->dirty |= 8;
    a->position.set(x, y, z);
    SetGridPlacements__6CActorFv(a);
}

void SetPosition__6CActorFRC7vector3(TransformActor* a, const TransformVector& v) {
    a->dirty |= 8;
    a->position = v;
    SetGridPlacements__6CActorFv(a);
}

TransformVector fn_800D2BEC(const TransformActor* a) {
    TransformVector v = a->position;
    v.y += a->height*fn_800D2394(a).y;
    return v;
}

void SetRotations__6CActorFfff(TransformActor* a, float x, float y, float z) {
    a->editAngles().set(x, y, z);
    a->dirty |= 2;
}

void SetRotations__6CActorFRC7radian3(TransformActor* a, const TransformVector& v) {
    a->editAngles() = v;
    a->dirty |= 2;
}

struct Method {
    short adjustment, reserved;
    void (*apply)(void*, void*);
};

void setActorOrientation(TransformActor* a, const TransformVector& v) {
    a->orientation = v;
    a->dirty |= 4;
}
void* Refresh__6CActorCFv(TransformActor*);

void GetUnscaledWorldDirection__6CActorCFR7vector3(TransformActor* a, TransformVector& v) {
    if (a->dirty) {
        Method* m = reinterpret_cast<Method*>(a->methods + 776);
        char* obj = reinterpret_cast<char*>(a) + m->adjustment;
        m->apply(obj, a->parent ? Refresh__6CActorCFv(a->parent) : 0);
        a->dirty = 0;
    }
    float* mat = a->matrix;
    if (a->flags & 1) {
        v.x /= a->scale.x;
        v.y /= a->scale.y;
        v.z /= a->scale.z;
    }
    float x = v.x, y = v.y, z = v.z;
    v.x = mat[0] * x + mat[4] * y + mat[8] * z;
    v.y = mat[1] * x + mat[5] * y + mat[9] * z;
    v.z = mat[2] * x + mat[6] * y + mat[10] * z;
}

void GetRotations__6CActorCFP7radian3(const TransformActor* a, TransformVector* v) {
    *v = a->getAngles();
}

void setActorRotation(TransformActor* a, const TransformQuaternion& q) {
    a->useQuat = 1;
    a->rotation = q;
    a->dirty |= 2;
}
extern const float lbl_80267C3C, lbl_80267C40, lbl_80267C44;
void RefreshWorldSphere__6CActorFv(TransformActor*);

void ResetScale__6CActorFv(TransformActor* a) {
    a->scale.set(lbl_80267C3C, lbl_80267C3C, lbl_80267C3C);
    a->dirty |= 1;
    RefreshWorldSphere__6CActorFv(a);
}
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

inline float clampScale(const float& value, float minimum) {
    return max__H1Zf_5x_stdRCX01T1_RCX01(value, minimum);
}

void SetScale__6CActorFfff(TransformActor* a, float x, float y, float z) {
    a->scale.x = clampScale(x, lbl_80267C40);
    a->scale.y = clampScale(y, lbl_80267C40);
    a->scale.z = clampScale(z, lbl_80267C40);
    a->dirty |= 1;
    RefreshWorldSphere__6CActorFv(a);
}

void SetScale__6CActorFRC7vector3(TransformActor* a, const TransformVector& v) {
    a->scale.x = clampScale(v.x, lbl_80267C44);
    a->scale.y = clampScale(v.y, lbl_80267C44);
    a->scale.z = clampScale(v.z, lbl_80267C44);
    a->dirty |= 1;
    RefreshWorldSphere__6CActorFv(a);
}
}
