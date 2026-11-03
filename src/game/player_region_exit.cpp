extern "C" void ExitWater__13CPlayerObjectFv(void*);
extern "C" void AddPhysics__6CActorFv(void*);
extern "C" void HandleExitFromRegion__6CActorFR7CRegion(void*, void*);
extern "C" float lbl_80279EF4;

// 0x80168A24: HandleExitFromRegion__13CPlayerObjectFR7CRegion
extern "C" void HandleExitFromRegion__13CPlayerObjectFR7CRegion(void* player, void* region)
{
    char* p = static_cast<char*>(player);
    char* currentRegion = *reinterpret_cast<char**>(p + 0x144);
    int currentRegionType = 0;
    if (currentRegion != 0)
        currentRegionType = *reinterpret_cast<int*>(currentRegion);
    if (currentRegionType == 27)
        return;

    char* regData = *reinterpret_cast<char**>(static_cast<char*>(region) + 0x118);
    float waterHeight = regData != 0 ? *reinterpret_cast<float*>(regData + 0x18) : lbl_80279EF4;

    if (waterHeight > lbl_80279EF4 && (p[0x69] & 0x20) == 0)
    {
        ExitWater__13CPlayerObjectFv(player);
        return;
    }

    float* pPhysVel = *reinterpret_cast<float**>(p + 0x200);
    int resetPhysics = 0;
    if (pPhysVel == 0)
        resetPhysics = 1;
    else if (pPhysVel[1] <= lbl_80279EF4)
        resetPhysics = 1;

    if (resetPhysics != 0)
    {
        if (*reinterpret_cast<void**>(p + 0x114) == 0)
            AddPhysics__6CActorFv(player);

        float* phys = *reinterpret_cast<float**>(p + 0x114);
        float* physOffset = phys + 7;
        physOffset[2] = lbl_80279EF4;
        physOffset[1] = lbl_80279EF4;
        phys[7] = lbl_80279EF4;
        return;
    }

    HandleExitFromRegion__6CActorFR7CRegion(player, region);
}
