// MATCHING: 53/53 instructions (100%)
// Symbol: DoFireballAttack__Q26Bosses12CMonsterYabuFv

extern "C" {
extern const float MIN_FIREBALL_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
void* Player__6CLevelCFi(void* level, int index);
}

extern "C" int DoFireballAttack__Q26Bosses12CMonsterYabuFv(char* self) {
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float dx = *(float*)(self + 0x48) - *(float*)((char*)player + 0x48);
    float dz = *(float*)(self + 0x50) - *(float*)((char*)player + 0x50);

    int state;
    if (dx * dx + dz * dz < MIN_FIREBALL_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_) {
        *(char*)(self + 0x759) = 1;
        *(char*)(self + 0x75A) = 0;
        state = 34;
        void* obj = *(void**)(self + 0x144);
        int tag = obj ? *(int*)obj : 0;
        if (tag == 34) {
            char* vt = *(char**)(self + 0x260);
            short adj = *(short*)(vt + 0x260);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 0x264);
            fn(self + adj, 0);
        }
    } else {
        state = 26;
    }

    char* vt2 = *(char**)(self + 0x260);
    short adj2 = *(short*)(vt2 + 0x260);
    int (*fn2)(void*, int) = *(int (**)(void*, int))(vt2 + 0x264);
    return fn2(self + adj2, state);
}
