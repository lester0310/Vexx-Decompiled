struct Matrix4 { float m[4][4]; };
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern char m_dynamic_cast_info__13CPlayerObject;
extern void* m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;


void GetHotPoint__6CActorCFiR7matrix4(void*, int, Matrix4&);
void* Player__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const void* target, const void* base);
void ApplyPlayerAttack__13CPlayerAttackCFRC7vector3R13CPlayerObjecti(void* sub, const Vec3* pos, void* player, int arg);
void ApplyCreatureAttack__13CPlayerAttackCFRC7vector3P6CActorR13CPlayerObject(void* sub, const Vec3* pos, void* actor, void* player);
static inline char* DynamicCastPlayer(char* actor) {
    char* target;
    if (actor != 0) {
        typedef const void* (*InfoFn)(void*);
        char* vt = *(char**)(actor + 0x260);
        const void* info = ((InfoFn)*(void**)(vt + 0x0C))(actor + *(short*)(vt + 0x08));
        const void* tt = &m_dynamic_cast_info__13CPlayerObject;
        int ok = (tt == info) ||
            (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(tt, *(const void* const*)info) != 0);
        if (ok == 0) target = 0; else target = actor;
    } else {
        target = 0;
    }
    return target;
}

void Apply__33CLinkEventToApplyJinxAttackDamageCFP6CActorP6CActorP6CActor(char* self, int unused, char* actor) {
    if (actor == 0) return;

    Vec3 pos;
    Vec3* p = &pos;
    void* level = *(void**)(actor + 88);
    short hot = *(short*)(self + 32);

    pos = *(Vec3*)(actor + 72);
    if (hot >= 0) {
        // Preserve the separate hot-point sentinel check.
        if (hot != -1) {
            Matrix4 m;
            GetHotPoint__6CActorCFiR7matrix4(actor, hot, m);
            Vec3 hp;
            hp.x = m.m[3][0];
            hp.y = m.m[3][1];
            hp.z = m.m[3][2];
            *p = hp;
        }
    }

    char* player = DynamicCastPlayer(actor);
    if (player != 0) {
        char* sub = self + 0x2C;
        void* saved = m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
        void* value = (*(int*)(sub + 0x24) == 0) ? *(void**)(sub + 0x20) : 0;
        int index = *(short*)(self + 32);
        m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage = value;
        ApplyPlayerAttack__13CPlayerAttackCFRC7vector3R13CPlayerObjecti(sub, &pos, player, index);
        m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage = saved;
    } else {
        char* sub = self + 0x2C;
        int flag = 1;
        if (*(int*)(sub + 0x24) == 0)
            flag = 0;
        if (flag != 0) {
            char* p2 = (char*)Player__6CLevelCFi(level, 0);
            char* castP2 = DynamicCastPlayer(p2);
            ApplyCreatureAttack__13CPlayerAttackCFRC7vector3P6CActorR13CPlayerObject(self + 0x2C, &pos, actor, castP2);
        }
    }
}
}
