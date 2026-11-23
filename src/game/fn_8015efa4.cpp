struct Vec3 {
    float x, y, z;
};

struct Color4b {
    unsigned char r, g, b, a;
};

extern "C" {
extern char* _g_JinxedGame;

void* Camera__6CLevelCFi(void* level, int index);
void WorldDirection__6CActorCFRC7vector3(Vec3* out, const void* actor, const Vec3* in);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void fn_800E0748(void*, float);

void fn_8015EFA4(char* self, float f) {
    void* camera = Camera__6CLevelCFi(*(void**)(self + 0x58), 0);
    if (camera == 0)
        return;

    Vec3 pos;
    WorldDirection__6CActorCFRC7vector3(&pos, camera, (Vec3*)(self + 0x2E4));
    Vec3* camPos = (Vec3*)((char*)camera + 0x48);
    pos.x += camPos->x;
    pos.y += camPos->y;
    pos.z += camPos->z;
    SetPosition__6CActorFRC7vector3(self, &pos);

    if (*(int*)(*(char**)_g_JinxedGame + 0x160) != 0) {
        Vec3 dir;
        WorldDirection__6CActorCFRC7vector3(&dir, camera, (Vec3*)(self + 0x2D8));
        dir.x += camPos->x;
        dir.y += camPos->y;
        dir.z += camPos->z;
        volatile Color4b col;
        col.a = 0xFF;
        col.r = 0xFF;
        col.b = 0;
        col.g = 0;
    }

    fn_800E0748(self, f);
}
}
