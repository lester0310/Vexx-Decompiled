// Vexx (GJXP51) - Span Area 1: fn_801b9e0c
// Address: 0x801B9E0C - 0x801BA230 (size 0x424)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802829E4;
extern const float lbl_802829E0;
extern const float lbl_802829DC;
extern const float lbl_802829D8;
extern const float lbl_802829D4;
extern const float lbl_802829D0;
extern const float lbl_802829CC;
extern const float lbl_802829C8;
extern const float lbl_802829C4;
extern const float lbl_802829C0;
void* Player__6CLevelCFi(void*, int);
int fn_80198354(void*);
int x_rand2__Fii(int, int);
int DoFireballAttack__Q26Bosses12CMonsterYabuFv(char*);
int AttemptSlapAttack__Q26Bosses12CMonsterYabuFf(void*, float);
int AttemptStabAttack__Q26Bosses12CMonsterYabuFv(void*);
float ComputeAngleBetween__13CAngleBetweenCFv(void*);
float x_1oversqrt__Ff(float);
void* __cl__Ct8safe_ptr1Z6CActor(void*);
int ContainsPoint__7CRegionCFRC7vector3(void*, const vector3*);

extern float MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
extern int lbl_8031EB0C;
extern float lbl_8031EB08;
extern vector3 m_ZeroVector__6CActor;
extern void* m_pCitadelRegion__Q26Bosses9CBaseYabu;

int AttemptAttack__Q26Bosses12CMonsterYabuFv(void* self) {
    {
        void* player = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
        void* p512 = *(void**)((char*)player + 512);
        float playerValue = p512 ? *(float*)((char*)p512 + 24) : lbl_802829C4;
        if (!(playerValue < lbl_802829C8)) {
            goto fail;
        }

        float dz = *(float*)((char*)self + 80) - *(float*)((char*)player + 80);
        float dx = *(float*)((char*)self + 72) - *(float*)((char*)player + 72);
        float distSq = dx * dx + dz * dz;

        float* p1648 = (float*)((char*)self + 1648);
        if (p1648[3] > p1648[2] || fn_80198354(player) != 0) {
            void* s512 = *(void**)((char*)self + 512);
            float h = s512 ? *(float*)((char*)s512 + 4) : lbl_802829C4;
            if (h < lbl_802829C0) {
                float h2 = *(void**)((char*)self + 512) ? *(float*)((char*)*(void**)((char*)self + 512) + 4) : lbl_802829C4;
                if (h2 < lbl_802829CC || x_rand2__Fii(0, 1) == 0) {
                    *(int*)((char*)self + 1700) = 4;
                }
            }
            return DoFireballAttack__Q26Bosses12CMonsterYabuFv((char*)self);
        }

        if (*(char*)((char*)self + 1882) == 0) {
            float* p1632 = (float*)((char*)self + 1632);
            bool ready1632 = p1632[3] > p1632[2];
            if (ready1632) {
                if (AttemptSlapAttack__Q26Bosses12CMonsterYabuFf(self, lbl_802829D0) != 0) {
                    return 1;
                }
            }

            float* p1616 = (float*)((char*)self + 1616);
            bool ready1616 = p1616[3] > p1616[2];
            if (ready1616) {
                if (AttemptStabAttack__Q26Bosses12CMonsterYabuFv(self) != 0) {
                    return 1;
                }
            }
        }

        if (distSq < MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ + lbl_802829D4) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 608);
            return (*(int (**)(void*, int))(vtbl + 612))(adj, 7);
        }

        void* mode = *(void**)((char*)self + 324);
        int c = mode ? *(int*)mode : 0;
        if (c == 7) {
            goto fail;
        }

        if (lbl_8031EB0C == 0) {
            lbl_8031EB0C = 1;
            lbl_8031EB08 = lbl_802829D8 * lbl_802829D8;
        }

        if (!(distSq < lbl_8031EB08)) {
            goto fail;
        }

        if (x_rand2__Fii(0, 99) > 19) {
            goto fail;
        }

        float* p1664 = (float*)((char*)self + 1664);
        // Preserve the timer and zero load order before the optional call.
        float time = ((volatile float*)p1664)[3];
        float timeZero = *(volatile const float*)&lbl_802829C4;
        if (time < timeZero) {
            time = ComputeAngleBetween__13CAngleBetweenCFv(p1664);
        }
        if (!(time < lbl_802829DC)) {
            goto fail;
        }

        void* pPhys = *(void**)((char*)player + 276);
        vector3* pVel = pPhys ? (vector3*)((char*)pPhys + 28) : &m_ZeroVector__6CActor;
        float pSpeedSq = pVel->x * pVel->x + pVel->y * pVel->y + pVel->z * pVel->z;
        if (!(pSpeedSq > lbl_802829CC * lbl_802829CC)) {
            goto fail;
        }

        vector3 dir;
        vector3* d = &dir;
        const vector3* pos = (const vector3*)((char*)player + 72);
        const float* zero = &lbl_802829C4;
        const float* eps = &lbl_802829E0;
        dir = *pos;
        dir.x -= *(float*)((char*)self + 72);
        d->y = *zero;
        d->z -= *(float*)((char*)self + 80);
        float lenSq = dir.x * dir.x + d->z * d->z;
        bool ok = lenSq >= *eps;
        if (ok) {
            float inv = x_1oversqrt__Ff(lenSq);
            dir.x *= inv;
            d->z *= inv;
        }
        float scale = lbl_802829E4;
        dir.x *= scale;
        float y = d->y * scale;
        float z = d->z * scale;
        d->y = y;
        d->z = z;

        vector3 pt;
        vector3* point = &pt;
        int iy = *(int*)&d->y;
        int ix = *(int*)&dir.x;
        int iz = *(int*)&d->z;
        *(int*)&pt.x = ix;
        *(int*)&point->y = iy;
        *(int*)&point->z = iz;
        float px = *(float*)((char*)player + 72);
        pt.x += px;
        pt.y += pos->y;
        pt.z += pos->z;

        void* region = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
        if (ContainsPoint__7CRegionCFRC7vector3(region, point) == 0) {
            goto fail;
        }

        *(vector3*)((char*)self + 1868) = dir;
        *(char*)((char*)self + 1880) = 1;

        char* vtbl = *(char**)((char*)self + 608);
        char* adj = (char*)self + *(short*)(vtbl + 608);
        return (*(int (**)(void*, int))(vtbl + 612))(adj, 34);
    }
fail:
    return 0;
}
}
