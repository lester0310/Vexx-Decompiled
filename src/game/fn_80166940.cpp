extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80276FF4[]; // "Fireball"
extern const char lbl_802740E4[]; // "$\\Data\\Actors\\Devices\\VexxFireBall\\VexxFireBall.atr"
extern const float lbl_80277000; // 0.0f
extern const float lbl_80277004; // 40.0f
extern const float lbl_80277008; // 1e+07f
extern const float lbl_8027700C; // 3.14159f
extern const float lbl_80277010; // 20.0f
extern const float lbl_80277014; // 10.0f
extern const float lbl_80277018; // 0.5f
extern const float lbl_8027701C; // 0.3f
extern const float lbl_80277020; // -0.3f
extern const float lbl_80277024; // 0.25f

int fn_8015664C(void* jinxed);
void fn_80156708(void* jinxed, int count);
void safe_set_actors(void* box, void* level, int count);
float x_atan2__Fff(float y, float x);
void BuildAngles__15CSchizoRotationFRC10quaternion(void* angles, const void* quat);
float x_MinAngleDiff__Fff(float a, float b);
int fn_80167510(void* self, void* actor, void* targetInfo, void* outInfo);
void* CreateActor__6CLevelCFPCcPCc(void* level, const char* name, const char* atr);
void ForwardInWorld__6CActorCFv(void* out, const void* actor);
void RightwardInWorld__6CActorCFv(void* out, const void* actor);
void AddPhysics__6CActorFv(void* actor);
void x_memcpy__FPvPCvi(void* dst, const void* src, int size);
void SetPosition__6CActorFRC7vector3(void* actor, const void* pos);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void AddAssociatesIntermediate(void* actor);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);

struct Vec3 {
    float x, y, z;
};

struct BBox {
    Vec3 min;
    Vec3 max;
};

struct TargetCandidate {
    void* actor;
    float angleDiff;
    float distSq;
    Vec3 relPos;
};

void fn_80166940(char* self) {
    char* jinxed = *(char**)_g_JinxedGame;
    char* actor60 = *(char**)(self + 60);
    void* level = *(void**)(actor60 + 88);

    int count = fn_8015664C(jinxed);
    if (*(float*)(self + 4) <= lbl_80277000) {
        return;
    }
    if (count <= 24) {
        return;
    }

    fn_80156708(jinxed, count - 25);

    char* targetSlot = self + 64;
    actor60 = *(char**)(self + 60);

    void* actorBuffer[1000];
    void* actorIterList[3];
    actorIterList[0] = actorBuffer;
    actorIterList[1] = actorBuffer;
    actorIterList[2] = (char*)actorBuffer + 4000;

    BBox box;
    Vec3* p72 = (Vec3*)(actor60 + 72);
    box.min.x = p72->x - lbl_80277004;
    box.min.y = p72->y - lbl_80277004;
    box.min.z = p72->z - lbl_80277004;
    box.max.x = p72->x + lbl_80277004;
    box.max.y = p72->y + lbl_80277004;
    box.max.z = p72->z + lbl_80277004;

    safe_set_actors(&box, level, 32);

    void** itEnd = (void**)actorIterList[1];
    *(void**)(self + 104) = 0;
    *(float*)(self + 104 + 8) = lbl_80277008;
    *(void**)(self + 64) = 0;
    *(float*)(targetSlot + 8) = lbl_80277008;

    void** it = (void**)actorIterList[0];
    *(void**)(self + 104) = 0;
    *(float*)(self + 104 + 8) = lbl_80277008;

    if (it != itEnd) {
        float f29 = lbl_80277000;
        float pi = lbl_8027700C;
        for (; it != itEnd; ++it) {
            char* act = (char*)*it;
            if (act == 0) continue;
            char* p512 = *(char**)(act + 512);
            int cond = 0;
            if (p512 == 0) {
                cond = 1;
            } else if (*(float*)(p512 + 4) <= f29) {
                cond = 1;
            }
            if (cond != 0) continue;

            Vec3 diff;
            Vec3* actPos = (Vec3*)(act + 72);
            char* targetObj = *(char**)(targetSlot + 28 - 64); // self + 28
            Vec3* tgtPos = (Vec3*)(targetObj + 72);

            diff.x = actPos->x - tgtPos->x;
            diff.y = actPos->y - tgtPos->y;
            diff.z = actPos->z - tgtPos->z;

            float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (distSq >= *(float*)(targetSlot + 36 - 64)) continue; // self + 36

            float ang = x_atan2__Fff(diff.x, diff.z) + pi;
            Vec3 angles;
            if (*(void**)(targetObj + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&angles, targetObj + 248);
            } else {
                angles = *(Vec3*)(targetObj + 264);
            }

            float angleDiff = x_MinAngleDiff__Fff(ang, angles.y);
            float absAngleDiff = (angleDiff < f29) ? -angleDiff : angleDiff;
            if (absAngleDiff >= *(float*)(targetSlot + 32 - 64)) continue; // self + 32

            TargetCandidate cand;
            cand.actor = act;
            cand.angleDiff = angleDiff;
            cand.distSq = distSq;
            cand.relPos = diff;

            if (fn_80167510(targetSlot, targetObj, targetSlot + 40, &cand) != 0) {
                *(void**)(targetSlot + 40 - 64) = cand.actor;
                *(float*)(targetSlot + 44 - 64) = cand.angleDiff;
                *(float*)(targetSlot + 48 - 64) = cand.distSq;
                *(Vec3*)(targetSlot + 52 - 64) = cand.relPos;
            }
        }
    }

    char* spawned = (char*)CreateActor__6CLevelCFPCcPCc(level, lbl_80276FF4, lbl_802740E4);
    if (spawned == 0) {
        *(float*)(self + 4) = lbl_80277024;
        return;
    }

    Vec3 fwd;
    Vec3 right;
    ForwardInWorld__6CActorCFv(&fwd, *(void**)(self + 60));
    RightwardInWorld__6CActorCFv(&right, *(void**)(self + 60));

    if (*(void**)(spawned + 276) == 0) {
        AddPhysics__6CActorFv(spawned);
    }
    *(Vec3*)(*(char**)(spawned + 276) + 28) = fwd;

    if (*(void**)(spawned + 276) == 0) {
        AddPhysics__6CActorFv(spawned);
    }
    char* phys276 = *(char**)(spawned + 276);
    *(float*)(phys276 + 28) *= lbl_80277010;
    *(float*)(phys276 + 32) *= lbl_80277010;
    *(float*)(phys276 + 36) *= lbl_80277010;

    char* targetActor = *(char**)(self + 104);
    if (targetActor == 0) {
        targetActor = *(char**)(self + 64);
    }

    if (targetActor != 0) {
        Vec3 tgtPos = *(Vec3*)(targetActor + 72);
        if (targetActor == *(char**)(self + 104)) {
            int histCount = *(int*)(self + 52);
            char* histArray = self + 12;
            if (histCount > 9) {
                *(int*)(self + 52) = histCount - 1;
                x_memcpy__FPvPCvi(histArray, self + 16, (histCount - 1) << 2);
            }
            *(void**)(histArray + (*(int*)(self + 52) << 2)) = targetActor;
            *(int*)(self + 52) += 1;
        }
    } else {
        Vec3 offset;
        offset.x = fwd.x * lbl_80277014;
        offset.y = fwd.y * lbl_80277014;
        offset.z = fwd.z * lbl_80277014;

        char* pActor60 = *(char**)(self + 60);
        Vec3* pPos72 = (Vec3*)(pActor60 + 72);
        offset.x += pPos72->x;
        offset.y += pPos72->y;
        offset.z += pPos72->z;
    }

    char* pActor60 = *(char**)(self + 60);
    *(int*)(self + 56) = 1;
    *(int*)(pActor60 + 14400) = 1;
    *(float*)(self + 8) = lbl_80277018;

    char* p14388 = *(char**)(self + 60) + 14388;
    *(Vec3*)p14388 = *(Vec3*)&box.min; // or targetPos

    Vec3 spawnPos;
    pActor60 = *(char**)(self + 60);
    spawnPos = *(Vec3*)(pActor60 + 72);
    spawnPos.y += lbl_8027701C;

    float rightMul = (*(int*)(self + 56) != 0) ? lbl_80277020 : lbl_8027701C;
    Vec3 rightOffset;
    rightOffset.x = right.x * rightMul;
    rightOffset.y = right.y * rightMul;
    rightOffset.z = right.z * rightMul;

    spawnPos.x += rightOffset.x;
    spawnPos.y += rightOffset.y;
    spawnPos.z += rightOffset.z;

    SetPosition__6CActorFRC7vector3(spawned, &spawnPos);
    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);

    AddAssociatesIntermediate(spawned);
    link__t8safe_ptr1Z6CActorP6CActor(spawned + 36, targetActor);

    *(float*)(self + 4) = lbl_80277024;
}
}
