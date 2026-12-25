struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80282A24; // 0.4f
extern const float lbl_80282A28; // 0.0f
extern const float lbl_80282A2C; // 0.9f
extern const float lbl_80282A30; // 0.55f
extern void* m_pCitadelRegion__Q26Bosses9CBaseYabu;

void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int flag);
char* Player__6CLevelCFi(void* level, int idx);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
int ContainsPoint__7CRegionCFRC7vector3(void* reg, const Vec3* pt);
float x_sqrt__Ff(float x);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);

void AdvanceAttackJumpMode__Q26Bosses12CMonsterYabuFf(char* self, float dt) {
    typedef void (*VFnFloat)(void*, float);
    typedef void (*VFn25)(void*, int);

    struct {
        Vec3 loc;
    } s;

    char* sub = *(char**)(self + 324);
    float val = (sub != 0) ? *(float*)(sub + 16) : lbl_80282A28;

    if (val > lbl_80282A24) {
        char* vt = *(char**)(self + 0x260);
        const float* pZero = &lbl_80282A28;
        ((VFnFloat)*(void**)(vt + 0x3AC))(self + *(short*)(vt + 0x3A8), *pZero);

        char* sub2 = *(char**)(self + 324);
        float val2 = (sub2 != 0) ? *(float*)(sub2 + 16) : *pZero;
        if (val2 > lbl_80282A2C) {
            RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x10000);
        }
    }

    if (*(unsigned char*)(self + 108) == 0) {
        return;
    }

    if (*(float*)(self + 1680) < lbl_80282A28) {
        *(float*)(self + 1680) = lbl_80282A28;
        char* player = Player__6CLevelCFi(*(void**)(self + 88), 0);
        const Vec3* pPos = (const Vec3*)(player + 72);
        void* region = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
        if (ContainsPoint__7CRegionCFRC7vector3(region, pPos)) {
            s.loc = *pPos;
            s.loc.y = *(float*)(self + 76);
            SetPosition__6CActorFRC7vector3(self, &s.loc);
        } else {
            const Vec3* p0 = (const Vec3*)(self + 1408);
            float dy = p0->y - pPos->y;
            float dx = *(float*)(self + 1408) - *(float*)(player + 72);
            float dz = p0->z - pPos->z;
            int bestIdx = 0;
            int i = 1;
            const Vec3* selfPos = (const Vec3*)(self + 72);
            const Vec3* pt = (const Vec3*)(self + 1420);
            float bestDist = x_sqrt__Ff(dx * dx + dy * dy + dz * dz);
            do {
                float dy_i = pt->y - pPos->y;
                float dx_i = pt->x - pPos->x;
                float dz_i = pt->z - pPos->z;
                float dist = x_sqrt__Ff(dx_i * dx_i + dy_i * dy_i + dz_i * dz_i);
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIdx = i;
                }
                i++;
                pt++;
            } while (i <= 5);

            int off = 1408 + bestIdx * 12;
            s.loc = *(const Vec3*)(self + off);
            s.loc.y = selfPos->y;
            SetPosition__6CActorFRC7vector3(self, &s.loc);
        }
    } else {
        float t = *(float*)(self + 1680) + dt;
        *(float*)(self + 1680) = t;
        if (t > lbl_80282A30) {
            char* vt = *(char**)(self + 0x260);
            ((VFn25)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 25);
        }
    }
}
}
