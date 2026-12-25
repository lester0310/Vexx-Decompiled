struct Vec3 {
    float x, y, z;
};

extern "C" {
extern char m_dynamic_cast_info__13CPlayerObject;
extern void* m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;

void* Level__9CParticle(void* particle);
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

void Apply__33CLinkEventToApplyJinxAttackDamageCFP9CParticle(char* self, char* particle) {
    Vec3 pos;
    {
        const int* s = (const int*)(particle + 0x10);
        ((int*)&pos)[0] = s[0];
        ((int*)&pos)[1] = s[1];
        ((int*)&pos)[2] = s[2];
    }

    typedef char* (*GetActorFn)(void*);
    char* pvt = *(char**)(particle + 0x1C4);
    char* actor = ((GetActorFn)*(void**)(pvt + 0x8C))(particle + *(short*)(pvt + 0x88));

    if (actor == 0) {
        if (*(int*)(self + 0x50) == 0) {
            actor = (char*)Player__6CLevelCFi(Level__9CParticle(particle), 0);
        }
        if (actor == 0)
            return;
    }

    char* player = DynamicCastPlayer(actor);
    void* level = *(void**)(actor + 0x58);
    if (player != 0) {
        char* sub = self + 0x2C;
        void* saved = m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
        m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage = (*(int*)(sub + 0x24) == 0) ? *(void**)(sub + 0x20) : 0;
        ApplyPlayerAttack__13CPlayerAttackCFRC7vector3R13CPlayerObjecti(sub, &pos, player, -1);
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
