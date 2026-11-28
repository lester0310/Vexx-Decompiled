// Vexx (GJXP51) - Span Area 1: spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3
// Address: 0x801B71BC - 0x801B74F8 (size 0x33C)
// Symbol: SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3 (SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3)

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

struct quaternion {
    float X, Y, Z, W;
};

extern "C" {
    void ForwardInWorld__6CActorCFv(vector3*, const void*);
    float x_1oversqrt__Ff(float);
    void SetTrackingId__6CActorFPCv(void*, const void*);
    void* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void*, const char*, const char*, const vector3*, const vector3*);
    void SetPosition__6CActorFRC7vector3(void*, const vector3*);
    void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
    void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
    void* Add_ActorInfoList(void*, void*);
}

extern "C" int SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3(void* self, const vector3& dir) {
    vector3 fwd;
    ForwardInWorld__6CActorCFv(&fwd, self);

    float fwdLenSq = fwd.X * fwd.X + fwd.Y * fwd.Y + fwd.Z * fwd.Z;
    if (fwdLenSq >= 1.0e-25f) {
        float inv = x_1oversqrt__Ff(fwdLenSq);
        fwd.X *= inv;
        fwd.Y *= inv;
        fwd.Z *= inv;
    }

    vector3 perp = dir;
    float perpLenSq = perp.X * perp.X + perp.Y * perp.Y + perp.Z * perp.Z;
    if (perpLenSq >= 1.0e-25f) {
        float inv = x_1oversqrt__Ff(perpLenSq);
        perp.X *= inv;
        perp.Y *= inv;
        perp.Z *= inv;
    }

    SetTrackingId__6CActorFPCv(self, self);

    for (int i = 0; i < 5; i++) {
        void* child = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
            self,
            "YabuSpawn",
            "$\\Data\\Actors\\creatures_boss_characters\\YABU\\Yabu_In_Game\\ShadowWraith\\ShadowWraith.atr",
            0,
            0
        );

        vector3 scaled = perp;
        float factor = (float)i + 3.0f;
        scaled.X *= factor;
        scaled.Y *= factor;
        scaled.Z *= factor;

        vector3 spawnPos = *(vector3*)((char*)self + 72);
        spawnPos.X += scaled.X;
        spawnPos.Z += scaled.Z;

        fwd.X *= 1.25f;
        fwd.Y *= 1.25f;
        fwd.Z *= 1.25f;

        spawnPos.X += fwd.X;
        spawnPos.Z += fwd.Z;
        spawnPos.Y = *(float*)((char*)self + 76) + 0.1f;

        SetPosition__6CActorFRC7vector3(child, &spawnPos);

        *(unsigned char*)((char*)child + 50) |= 2;
        if (*(int*)((char*)child + 244) != 0) {
            *(int*)((char*)child + 244) = 0;
            vector3 childAngles;
            BuildAngles__15CSchizoRotationFRC10quaternion(&childAngles, (const quaternion*)((char*)child + 248));
            *(vector3*)((char*)child + 264) = childAngles;
        }

        vector3 yabuAngles;
        if (*(int*)((char*)self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&yabuAngles, (const quaternion*)((char*)self + 248));
        } else {
            yabuAngles = *(vector3*)((char*)self + 264);
        }

        *(float*)((char*)child + 268) = yabuAngles.Y;
        *(float*)((char*)child + 1308) = 10.0f;

        link__t8safe_ptr1Z6CActorP6CActor((char*)child + 1432, self);
        void* entry = Add_ActorInfoList((char*)self + 1492, child);
        *(float*)entry = -1.0f;
    }

    return 5;
}
