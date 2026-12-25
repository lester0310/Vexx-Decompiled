// MATCHING: 74/74 instructions (exact match)

extern "C" {
extern const float lbl_8027A550;
extern const float lbl_8027A554;

void AddPhysics__6CActorFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
float x_ModAngle2__Ff(float);
void* GetBlendedCamera__13CPlayerObjectFv(void*);

struct WaterVector
{
    float x;
    float y;
    float z;
};

// 0x80177D00
void fn_80177D00(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0xBDC) = 1;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027A550;
    WaterVector* pv = reinterpret_cast<WaterVector*>(phys + 0x1C);
    pv->z = zero;
    pv->y = zero;
    *reinterpret_cast<float*>(phys + 0x1C) = zero;

    *reinterpret_cast<float*>(p + 0x59C) = zero;
    *reinterpret_cast<float*>(p + 0xD5C) = zero;

    WaterVector angles;
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(
            reinterpret_cast<float*>(&angles), p + 0xF8);
    else
    {
        const int* src = reinterpret_cast<const int*>(p + 0x108);
        *reinterpret_cast<int*>(&angles.x) = src[0];
        *reinterpret_cast<int*>(&angles.y) = src[1];
        *reinterpret_cast<int*>(&angles.z) = src[2];
    }

    *reinterpret_cast<float*>(p + 0xD58) = angles.y;
    *reinterpret_cast<int*>(p + 0xD78) = 0;
    *reinterpret_cast<int*>(p + 0xD80) = 0;
    *reinterpret_cast<float*>(p + 0xE30) = x_ModAngle2__Ff(lbl_8027A554);

    char* other = static_cast<char*>(GetBlendedCamera__13CPlayerObjectFv(p));
    if (other != 0)
    {
        *reinterpret_cast<WaterVector*>(p + 0xD60) =
            *reinterpret_cast<WaterVector*>(other + 0x48);
        {
            const int* s_ = reinterpret_cast<const int*>(other + 0x54C);
            int a_ = s_[0];
            int b_ = s_[1];
            int c_ = s_[2];
            *reinterpret_cast<int*>(&angles.x) = a_;
            *reinterpret_cast<int*>(&angles.y) = b_;
            *reinterpret_cast<int*>(&angles.z) = c_;
        }
        *reinterpret_cast<WaterVector*>(p + 0xD6C) = angles;
    }
}
}
