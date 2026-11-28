// Vexx (GJXP51) - Span Area 1: spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3
// Address: 0x801B74F8 - 0x801B77A0 (size 0x2A8)
// Symbol: SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3 (SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3)

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

struct quaternion {
    float X, Y, Z, W;
};

extern "C" {
    extern void* lbl_8031EB48;
    void* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void*, const char*, const char*, const vector3*, const vector3*);
    void* __cl__Ct8safe_ptr1Z6CActor(void*);
    float x_1oversqrt__Ff(float);
    float x_frand__Fff(float, float);
    void x_sincos__FfRfRf(float, float*, float*);
    void SetPosition__6CActorFRC7vector3(void*, const vector3*);
    void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
    float x_atan2__Fff(float, float);
    void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
    void* Add_ActorInfoList(void*, void*);
}

extern "C" void SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3(void* self, const vector3& dir) {
    for (int i = 0; i < 20; i++) {
        void* child = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
            self,
            "YabuSpawn",
            "$\\Data\\Actors\\creatures_boss_characters\\YABU\\Yabu_In_Game\\Shadow",
            0,
            0
        );

        vector3 offset;
        offset.X = *(float*)((char*)self + 72);
        offset.Y = dir.Y;
        offset.Z = dir.Z;

        char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
        offset.X -= *(float*)(target + 72);
        offset.Y -= *(float*)(target + 76);
        offset.Z -= *(float*)(target + 80);
        offset.Y = 0.0f;

        float lenSq = offset.X * offset.X + offset.Z * offset.Z;
        if (lenSq >= 1e-25f) {
            float inv = x_1oversqrt__Ff(lenSq);
            offset.X *= inv;
            offset.Z *= inv;
        }

        float dist = x_frand__Fff(3.0f, 10.0f);
        offset.X *= dist;
        offset.Z *= dist;

        float angle = x_frand__Fff(0.0f, 6.2831855f);
        float s, c;
        x_sincos__FfRfRf(angle, &s, &c);

        float newX = c * offset.X + s * offset.Z;
        float newZ = c * offset.Z - s * offset.X;
        offset.X = newX;
        offset.Z = newZ;

        char* target2 = (char*)__cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
        vector3 spawnPos(
            *(float*)(target2 + 72) + offset.X,
            dir.Y + 0.1f,
            *(float*)(target2 + 80) + offset.Z
        );
        SetPosition__6CActorFRC7vector3(child, &spawnPos);

        *(unsigned char*)((char*)child + 50) |= 2;
        if (*(int*)((char*)child + 244) != 0) {
            *(int*)((char*)child + 244) = 0;
            vector3 angles;
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)child + 248));
            *(vector3*)((char*)child + 264) = angles;
        }

        float yaw = x_atan2__Fff(dir.X, dir.Z) + 3.14159f;
        *(float*)((char*)child + 268) = yaw;
        *(float*)((char*)child + 1308) = 100.0f;

        link__t8safe_ptr1Z6CActorP6CActor((char*)child + 1432, self);
        void* entry = Add_ActorInfoList((char*)self + 1492, child);
        *(float*)entry = -1.0f;
    }
}
