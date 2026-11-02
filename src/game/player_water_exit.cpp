extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
extern "C" void SetRotations__6CActorFRC7radian3(void*, const float*);
extern "C" void* fn_80197AB0(void*);
extern "C" void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);
extern "C" void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const float*);

// 0x801787B0: ExitWater__13CPlayerObjectFv
extern "C" void ExitWater__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<int*>(p + 0x8AC) == 2)
        return;
    if (*reinterpret_cast<int*>(p + 0xC48) != 0)
        return;

    float angles[3];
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

    angles[0] = 0.0f;
    angles[2] = 0.0f;
    SetRotations__6CActorFRC7radian3(player, angles);

    void* cam = fn_80197AB0(player);
    if (cam != 0)
    {
        UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 0);
    }

    if (*reinterpret_cast<int*>(p + 0x8AC) == 3)
    {
        typedef void (*Func)(void*, int);
        char* vtbl = *reinterpret_cast<char**>(p + 0x260);
        if (vtbl != 0)
        {
            short offset = *reinterpret_cast<short*>(vtbl + 0x260);
            Func fn = *reinterpret_cast<Func*>(vtbl + 0x264);
            fn(p + offset, 70);
        }
        return;
    }

    float pos[3];
    pos[0] = *reinterpret_cast<float*>(p + 0x48);
    pos[1] = *reinterpret_cast<float*>(p + 0x4C) - 1.0f;
    pos[2] = *reinterpret_cast<float*>(p + 0x50);

    void* level = *reinterpret_cast<void**>(p + 0x58);
    void* fluid = level != 0 ? FluidRegionContaining__6CLevelCFRC7vector3(level, pos) : 0;

    int mode = fluid != 0 ? 63 : 1;
    typedef void (*Func)(void*, int);
    char* vtbl = *reinterpret_cast<char**>(p + 0x260);
    if (vtbl != 0)
    {
        short offset = *reinterpret_cast<short*>(vtbl + 0x260);
        Func fn = *reinterpret_cast<Func*>(vtbl + 0x264);
        fn(p + offset, mode);
    }
}
