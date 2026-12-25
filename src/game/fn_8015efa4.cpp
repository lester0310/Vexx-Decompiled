struct Vec3 {
    float x, y, z;
};

struct Color4b {
    signed char r, g, b, a;
};

extern "C" {
extern char* _g_JinxedGame;

void* Camera__6CLevelCFi(void* level, int index);
void WorldDirection__6CActorCFRC7vector3(Vec3* out, const void* actor, const Vec3* in);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void Update__6CLightFf(void*, float);

void Update__12CAccentLightFf(char* self, float f) {
    void* camera = Camera__6CLevelCFi(*(void**)(self + 0x58), 0);
    if (camera == 0)
        return;

    Vec3 pos;
    WorldDirection__6CActorCFRC7vector3(&pos, camera, (Vec3*)(self + 0x2E4));
    Vec3* camPos = (Vec3*)((char*)camera + 0x48);
    Vec3* p = &pos;
    pos.x += camPos->x;
    p->y += camPos->y;
    p->z += camPos->z;
    SetPosition__6CActorFRC7vector3(self, p);

    if (*(int*)(_g_JinxedGame + 0x160) != 0) {
        Vec3 dir;
        WorldDirection__6CActorCFRC7vector3(&dir, camera, (Vec3*)(self + 0x2D8));
        dir.x += camPos->x;
        dir.y += camPos->y;
        dir.z += camPos->z;
        struct { Color4b col; char pad[8]; } frame;
        Color4b* c = &frame.col;
        c->a = -1;
        frame.col.r = -1;
        c->g = 0;
        c->b = 0;
    }

    Update__6CLightFf(self, f);
}
}
