extern "C" {
extern const float lbl_8027A590;
extern const float lbl_8027A594;

void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const float*);
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const float*);

struct WaterVector
{
    float x;
    float y;
    float z;
};

// 0x801787B0: ExitWater__13CPlayerObjectFv
void ExitWater__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<int*>(p + 0x8AC) == 2)
        return;
    if (*reinterpret_cast<int*>(p + 0xC48) != 0)
        return;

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

    angles.x = lbl_8027A590;
    angles.z = lbl_8027A590;
    SetRotations__6CActorFRC7radian3(
        player, reinterpret_cast<const float*>(&angles));

    if (GetJinxedCamera__13CPlayerObjectFv(player) != 0)
        UseUnderwaterSwimCam__13CJinxedCameraFi(GetJinxedCamera__13CPlayerObjectFv(player), 0);

    if (*reinterpret_cast<int*>(p + 0x8AC) == 3)
    {
        char* vtbl = *reinterpret_cast<char**>(p + 0x260);
        short offset = *reinterpret_cast<short*>(vtbl + 0x260);
        void (*fn)(void*, int) =
            *reinterpret_cast<void (**)(void*, int)>(vtbl + 0x264);
        fn(p + offset, 70);
    }
    else
    {
        WaterVector pos = *reinterpret_cast<WaterVector*>(p + 0x48);
        pos.y = pos.y - lbl_8027A594;

        void* fluid = FluidRegionContaining__6CLevelCFRC7vector3(
            *reinterpret_cast<void**>(p + 0x58),
            reinterpret_cast<const float*>(&pos));

        if (fluid != 0)
        {
            char* vtbl = *reinterpret_cast<char**>(p + 0x260);
            short offset = *reinterpret_cast<short*>(vtbl + 0x260);
            void (*fn)(void*, int) =
                *reinterpret_cast<void (**)(void*, int)>(vtbl + 0x264);
            fn(p + offset, 63);
        }
        else
        {
            char* vtbl = *reinterpret_cast<char**>(p + 0x260);
            short offset = *reinterpret_cast<short*>(vtbl + 0x260);
            void (*fn)(void*, int) =
                *reinterpret_cast<void (**)(void*, int)>(vtbl + 0x264);
            fn(p + offset, 1);
        }
    }
}
}
