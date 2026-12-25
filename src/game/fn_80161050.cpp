struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80276280[];
extern const char lbl_802762A0[];
extern const char lbl_802762B0[];
extern const char lbl_802762C4[];

void FirstActorByName__10CActorTreeCFPCc(void** out, void* tree, const char* name, ...);
void LogWarning__5CGameFPCce(void* game, const char* fmt, ...);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);

void NotifyHeartActors__FR6CLevelPCcPCciif(char* level, const char* name1, const char* name2, int flag1, int flag2, float newX) {
    struct {
        Vec3 pos;
        int pad0;
        void* a1;
        void* a2;
        int pad1[2];
    } loc;

    void* game = _g_JinxedGame;
    FirstActorByName__10CActorTreeCFPCc(&loc.a1, *(void**)(level + 0xAC), name1);
    char* actor1 = (char*)loc.a1;
    FirstActorByName__10CActorTreeCFPCc(&loc.a2, *(void**)(level + 0xAC), name2);
    char* actor2 = (char*)loc.a2;

    if (actor1 == 0) {
        LogWarning__5CGameFPCce(game, lbl_80276280, name1);
        return;
    }
    if (actor2 == 0) {
        LogWarning__5CGameFPCce(game, lbl_80276280, name2);
        return;
    }

    loc.pos = *(const Vec3*)(actor1 + 0x48);
    loc.pos.x = newX;
    SetPosition__6CActorFRC7vector3(actor1, &loc.pos);

    loc.pos = *(const Vec3*)(actor2 + 0x48);
    loc.pos.x = newX;
    SetPosition__6CActorFRC7vector3(actor2, &loc.pos);

    typedef void (*VFn4)(void*, int, void*, const char*);
    if (flag1 == 0) {
        char* vt = *(char**)(actor1 + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(actor1 + *(short*)(vt + 0x68), 6, 0, lbl_802762A0);
    } else if (flag2 != 0) {
        char* vt = *(char**)(actor1 + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(actor1 + *(short*)(vt + 0x68), 6, 0, lbl_802762B0);
    } else {
        char* vt = *(char**)(actor1 + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(actor1 + *(short*)(vt + 0x68), 6, 0, lbl_802762C4);
    }
}
}
