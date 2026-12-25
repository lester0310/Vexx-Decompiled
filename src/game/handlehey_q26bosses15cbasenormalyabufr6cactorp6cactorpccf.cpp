struct Vec3 {
    float x, y, z;
    inline Vec3& operator-=(const Vec3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }
};

extern "C" {
extern const char* SUMMONWRAITHS1887;
extern const char* SUMMONWRAITHS2890;
extern const char* GET_VEXX893;
extern const char* SUMMON_SHADOW_LEGION896;
extern char m_pCitadelRegion__Q26Bosses9CBaseYabu;

int x_strcmp__FPCcT0(const char* a, const char* b);
void RightwardInWorld__6CActorCFv(Vec3* out, const void* actor);
void LeftwardInWorld__6CActorCFv(Vec3* out, const void* actor);
int SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3(void* self, const Vec3* dir);
void StartSpawnApproachTimers__Q26Bosses15CBaseNormalYabuFv(void* self);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
void SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3(void* self, const Vec3* dir);
void HandleHey__6CActorFR6CActorP6CActorPCcf(void* self, void* a1, void* a2, const char* msg, float f);

void HandleHey__Q26Bosses15CBaseNormalYabuFR6CActorP6CActorPCcf(
    char* self, void* a1, void* a2, const char* msg, float f)
{
    Vec3 dir;
    if (msg != 0) {
        if (x_strcmp__FPCcT0(msg, SUMMONWRAITHS1887) == 0) {
            RightwardInWorld__6CActorCFv(&dir, self);
            *(int*)(self + 0x5EC) = SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3(self, &dir);
            *(int*)(self + 0x5E8) -= 1;
        } else if (x_strcmp__FPCcT0(msg, SUMMONWRAITHS2890) == 0) {
            LeftwardInWorld__6CActorCFv(&dir, self);
            *(int*)(self + 0x5EC) += SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3(self, &dir);
        } else if (x_strcmp__FPCcT0(msg, GET_VEXX893) == 0) {
            *(int*)(self + 0x604) = 1;
            StartSpawnApproachTimers__Q26Bosses15CBaseNormalYabuFv(self);
        } else if (x_strcmp__FPCcT0(msg, SUMMON_SHADOW_LEGION896) == 0) {
            dir = *(const Vec3*)(self + 0x48);
            char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
            dir -= *(const Vec3*)(target + 0x48);
            SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3(self, &dir);
        }
    }
    HandleHey__6CActorFR6CActorP6CActorPCcf(self, a1, a2, msg, f);
}
}
