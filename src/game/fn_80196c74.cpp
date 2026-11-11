extern "C" {
extern const float lbl_8027CE7C;
extern const float lbl_8027CE80;

void WorldPosition__6CActorCFRC7vector3(float*, const void*, const float*);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const float*);

int fn_80196C74(void* actor)
{
    float localOffset[3];
    float worldPosition[3];
    localOffset[0] = lbl_8027CE80;
    localOffset[1] = lbl_8027CE7C;
    localOffset[2] = lbl_8027CE80;

    WorldPosition__6CActorCFRC7vector3(worldPosition, actor, localOffset);
    void* level = *reinterpret_cast<void**>(
        static_cast<char*>(actor) + 0x58);
    return FluidRegionContaining__6CLevelCFRC7vector3(level, worldPosition) != 0;
}
}
