struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027CE7C;
extern const float lbl_8027CE80;

void WorldPosition__6CActorCFRC7vector3(vector3*, const void*, const vector3*);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const vector3*);
}

static inline void WorldPosition(vector3* out, char* actor, const vector3* local)
{
    WorldPosition__6CActorCFRC7vector3(out, actor, local);
}

extern "C" bool fn_80196C74(char* actor)
{
    vector3 local;
    vector3 world;
    vector3* pl = &local;
    local.x = lbl_8027CE80;
    pl->y = lbl_8027CE7C;
    pl->z = lbl_8027CE80;

    WorldPosition(&world, actor, pl);
    void* level = *(void**)(actor + 88);
    return FluidRegionContaining__6CLevelCFRC7vector3(level, &world) == 0;
}
