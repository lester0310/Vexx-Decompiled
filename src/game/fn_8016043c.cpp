
extern "C" {
struct Vec3 { float x, y, z; };
struct Matrix4 { float m[4][4]; };

extern int lbl_802A79F8;
extern void* lbl_802A7A0C;

void GetHotPoint__6CActorCFiR7matrix4(void* actor, int idx, Matrix4& m);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void* a, void* b);
void fn_80164168(void* a, Vec3* pos, int arg3, short arg4);
void* Player__6CLevelCFi(void* level, int idx);
void fn_80165618(void* a, Vec3* pos, void* c, void* d);

static inline void* CastToExpected(void* obj) {
    if (obj == 0) return 0;
    typedef void* (*VFn)(void*);
    char* vt = *(char**)((char*)obj + 0x260);
    void* info = ((VFn)*(void**)(vt + 12))((char*)obj + *(short*)(vt + 8));
    void* expected = &lbl_802A7A0C;
    int ok = 0;
    if (expected == info) {
        ok = 1;
    } else if (info != 0) {
        if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(expected, *(void**)info) != 0) {
            ok = 1;
        }
    }
    return ok ? obj : 0;
}

void fn_8016043C(char* self, int unused, char* actor) {
    if (actor == 0) return;

    Vec3 pos = *(Vec3*)(actor + 72);
    void* level = *(void**)(actor + 88);
    short hot = *(short*)(self + 32);

    if (hot >= 0 && hot != -1) {
        Matrix4 m;
        GetHotPoint__6CActorCFiR7matrix4(actor, hot, m);
        Vec3 hp;
        hp.x = m.m[3][0];
        hp.y = m.m[3][1];
        hp.z = m.m[3][2];
        pos = hp;
    }

    void* target = CastToExpected(actor);
    char* sub = self + 44;

    if (target != 0) {
        int saved = lbl_802A79F8;
        int val = 0;
        if (*(int*)(sub + 36) == 0) {
            val = *(int*)(sub + 32);
        }
        lbl_802A79F8 = val;
        fn_80164168(sub, &pos, (int)target, *(short*)(self + 32));
        lbl_802A79F8 = saved;
        return;
    }

    if (*(int*)(sub + 36) != 0) {
        void* player = Player__6CLevelCFi(level, 0);
        void* pTarget = CastToExpected(player);
        fn_80165618(sub, &pos, actor, pTarget);
    }
}
}
