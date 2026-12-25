// Vexx (GJXP51) - Span Area 1: fn_80171cb0
// Address: 0x80171CB0 - 0x80172058 (size 0x3A8)

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
};

inline vector3 operator+(const vector3& a, const vector3& b) {
    return vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct quaternion {
    float x, y, z, w;
};

struct matrix4 {
    float m[4][4];
};

extern "C" {
void ReduceVelocity__13CPlayerObjectFf(void*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion*);
int FollowBehavior__13CJinxedCameraCFv(void*);
vector3 GetLiftActorPositionForTime__13CPlayerObjectFf(void*, float);
vector3 WorldPosition__6CActorCFRC7vector3(void*, const vector3&);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(void*, const vector3&, float, int);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);
float GetLiftActorRotationForTime__13CPlayerObjectFf(void*, float);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const vector3&);
void GetHotPoint__6CActorCFiR7matrix4(void*, int, matrix4*);
vector3 LocalPosition__6CActorCFRC7vector3(void*, const vector3&);
}

static inline float Speed(char* self) {
    char* p = *(char**)(self + 324);
    return p ? *(float*)(p + 16) : 0.0f;
}

static inline vector3 Rotations(char* a) {
    if (*(int*)(a + 244) != 0) {
        return BuildAngles__15CSchizoRotationFRC10quaternion((const quaternion*)(a + 248));
    }
    return *(vector3*)(a + 264);
}

// Zeroing through a reference keeps retail's register order for the
// copy into +3384 just before it.
static inline void Zero(vector3& v) {
    v.x = v.y = v.z = 0.0f;
}

extern "C" void LiftActorAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    ReduceVelocity__13CPlayerObjectFf(self);

    float speed = Speed(self);
    vector3 angles = Rotations(*(char**)(self + 3376));

    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) == 0) {
        if (Speed(self) > 0.35f) {
            vector3 offset(0.0f, -0.05f, 0.21f);
            offset *= speed;
            vector3 target = GetLiftActorPositionForTime__13CPlayerObjectFf(self, Speed(self)) + offset;
            vector3 pos = LinearVector3Blend__FRC7vector3RC7vector3fi(*(char**)(self + 3376) + 72, WorldPosition__6CActorCFRC7vector3(self, target), 0.3f, 1);
            SetPosition__6CActorFRC7vector3(*(void**)(self + 3376), pos);
            angles.x = GetLiftActorRotationForTime__13CPlayerObjectFf(self, Speed(self)) - speed * -0.20943951606750488f;
        }
    }

    if (Speed(self) > 0.35f) {
        float diff = x_ModAngle2__Ff(angles.y - Rotations(self).y);
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff > 0.01f) {
            float m = x_ModAngle2__Ff(Rotations(self).y);
            float d = *(float*)(self + 3408) - m;
            float absD = (d < 0.0f) ? -d : d;
            float step = absD * 1.5384615659713745f * dt;
            if (d > 0.0f) {
                step = -step;
            }
            angles.y += step;
        }
    }

    SetRotations__6CActorFRC7radian3(*(void**)(self + 3376), angles);

    if (*(int*)(self + 2612) != 0) {
        // The trailing pad reproduces retail's 200-byte frame.
        struct {
            matrix4 hot;
            float pad[4];
        } fr;
        GetHotPoint__6CActorCFiR7matrix4(self, *(int*)(self + 3380), &fr.hot);
        *(vector3*)(self + 3384) = LocalPosition__6CActorCFRC7vector3(self, vector3(fr.hot.m[3][0], fr.hot.m[3][1], fr.hot.m[3][2]));
        Zero(*(vector3*)(self + 3396));

        char* vtbl = *(char**)(self + 608);
        (*(void (**)(void*, int))(vtbl + 612))(self + *(short*)(vtbl + 608), 8);
    }
}
