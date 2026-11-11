extern "C" {
extern const float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD94;

void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
float x_atan2__Fff(float, float);
void SetRotations__6CActorFRC7radian3(void*, const float*);

void fn_8019508C(void* actor)
{
    char* p = static_cast<char*>(actor);
    float direction[3];
    float angles[3];
    void* physics = *reinterpret_cast<void**>(p + 0x114);
    const float* source = physics != 0
        ? reinterpret_cast<const float*>(static_cast<char*>(physics) + 0x1C)
        : m_ZeroVector__6CActor;

    direction[0] = source[0];
    direction[1] = source[1];
    direction[2] = source[2];
    direction[1] = lbl_8027CD94;

    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
    {
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
    }
    else
    {
        angles[0] = *reinterpret_cast<float*>(p + 0x108);
        angles[1] = *reinterpret_cast<float*>(p + 0x10C);
        angles[2] = *reinterpret_cast<float*>(p + 0x110);
    }

    angles[1] = x_atan2__Fff(direction[0], direction[2]);
    SetRotations__6CActorFRC7radian3(actor, angles);
}
}
