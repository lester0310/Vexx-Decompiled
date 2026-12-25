// Symbol: KnockedBackAdvance__13CPlayerObjectFR6CActorf (KnockedBackAdvance__13CPlayerObjectFR6CActorf)
// Matches: 49/49 (100.0%)

extern "C" float x_atan2__Fff(float, float);

struct Vector3 {
    float x;
    float y;
    float z;
    inline float GetYaw() const {
        return x_atan2__Fff(x, z);
    }
};

extern "C" {
extern const Vector3 m_ZeroVector__6CActor;
extern const float lbl_8027CD94;

Vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const void*);
void SetRotations__6CActorFRC7radian3(void*, const Vector3&);

struct CSchizoRotation {
    int dirty;
    char quat[16];
    Vector3 angles;

    inline Vector3 GetAngles() const {
        if (dirty != 0)
            return BuildAngles__15CSchizoRotationFRC10quaternion(quat);
        return angles;
    }
};

void KnockedBackAdvance__13CPlayerObjectFR6CActorf(void* actor)
{
    char* p = static_cast<char*>(actor);
    void* physics = *reinterpret_cast<void**>(p + 0x114);
    const Vector3* source = physics != 0
        ? reinterpret_cast<const Vector3*>(static_cast<char*>(physics) + 0x1C)
        : &m_ZeroVector__6CActor;

    Vector3 direction = *source;
    direction.y = lbl_8027CD94;

    Vector3 angles = reinterpret_cast<const CSchizoRotation*>(p + 0xF4)->GetAngles();
    angles.y = direction.GetYaw();
    SetRotations__6CActorFRC7radian3(actor, angles);
}
}

