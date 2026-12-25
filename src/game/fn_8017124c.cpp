// Vexx (GJXP51) - 0x8017124C - 0x801715CC (size 0x380)
//
// Keeps the player seated on a pole: moves them onto its top and turns them to
// follow its heading. Returns 0 when the move is blocked.
// PS2 name: CPlayerObject::KeepOnPoleWhileSittingOnIt() (medium)
// Built with -mps-float. Owns .rodata 0x8027A2F0-0x8027A2F8, so the float
// constants must stay literals.

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float y, float x);
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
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
    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
    float Yaw() const { return x_atan2__Fff(x, z); }
};

struct quaternion;

extern "C" {
void __ct__10quaternionFRC7radian3(quaternion*, const vector3&);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
}

struct quaternion {
    float x, y, z, w;

    quaternion() {}
    quaternion(const vector3& angles) : x(0.0f), y(0.0f), z(0.0f), w(1.0f) { __ct__10quaternionFRC7radian3(this, angles); }
    vector3 Rotate(const vector3& v) const {
        vector3 axis(x, y, z);
        vector3 uv, uuv;
        uv = axis.Cross(v);
        uuv = axis.Cross(uv);
        uv *= 2.0f * w;
        uuv *= 2.0f;
        axis = v + uv;
        axis += uuv;
        return axis;
    }
    float Yaw() const { return Rotate(vector3(0.0f, 0.0f, 1.0f)).Yaw(); }
};

struct CActor {
    char pad0[50];
    unsigned char m_flags;   // 50
    char pad33[72 - 51];
    vector3 m_position;      // 72
    char pad54[244 - 84];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264

    const vector3& Position() const { return m_position; }
    quaternion Orientation() const {
        if (m_useQuaternion) {
            return m_quaternion;
        }
        return quaternion(m_angles);
    }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    vector3& Angles() {
        m_flags |= 2;
        if (m_useQuaternion) {
            m_useQuaternion = 0;
            m_angles = BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CPlayerObject;

extern "C" {
float PoleTopExtent__13CPlayerObjectFP6CActor(CPlayerObject*, CActor*);
float DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(CPlayerObject*);
}

struct CPlayerObject : CActor {
    char pad114[2704 - 276];
    CActor* m_pole;    // 2704
    char padA94[2748 - 2708];
    float m_poleAngle; // 2748

    vector3 PolePoint() {
        vector3 point = m_pole->Position();
        point.y = PoleTopExtent__13CPlayerObjectFP6CActor(this, m_pole);
        point.y += DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(this);
        return point;
    }
};

extern "C" {
int Move__6CActorFRC7vector3P18CCollisionSubspacei(CPlayerObject*, const vector3&, void*, int);
}

extern "C" int KeepOnPoleWhileSittingOnIt__13CPlayerObjectFv(CPlayerObject* self) {
    vector3 move = self->PolePoint();
    move -= self->Position();
    if (move.Length() != 0.0f && !Move__6CActorFRC7vector3P18CCollisionSubspacei(self, move, 0, 0)) {
        return 0;
    }
    float yaw = self->m_pole->Orientation().Yaw();
    vector3 rotations = self->Rotations();
    if (yaw != rotations.y + self->m_poleAngle) {
        self->Angles().y = yaw - self->m_poleAngle;
    }
    return 1;
}
