extern "C" {
extern int m_AllCreaturesAreBrainDead__9CCreature;
void fn_800D6328(void*, int);
void Update__6CActorFf(void*, float);
void fn_800D62F0(void*, int);
void* Player__6CLevelCFi(void*, int);
float ComputeAngleBetween__13CAngleBetweenCFv(void*);
int x_rand2__Fii(int, int);
void MoveTowardsTarget__9CCreatureFf(void*, float);
void Update__9CCreatureFf(void*, float);

extern float MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;

extern const float lbl_80282938;
extern const float lbl_8028293C;
extern const float lbl_80282940;

static inline int ReadMode(char* self) {
    int* m = *(int**)(self + 324);
    int missing = m == 0;
    int value = 0;
    if (!missing) value = *m;
    return value;
}

static inline void ChangeMode(char* self, int next) {
    char* table = *(char**)(self + 608);
    (*(void (**)(void*, int))(table + 612))(self + *(short*)(table + 608), next);
}

void Update__Q26Bosses12CMonsterYabuFf(char* self, float dt) {
    char* tmp = self;
    if (m_AllCreaturesAreBrainDead__9CCreature != 0) {
        fn_800D6328(self, 6);
        if (ReadMode(self) != 1) ChangeMode(self, 1);
        Update__6CActorFf(self, dt);
        return;
    }

    char* m = *(char**)(self + 324);
    int missing = m == 0;
    tmp = m;
    char* sub = 0;
    if (!missing) sub = *(char**)(tmp + 12);
    if (sub) {
        char* check = 0;
        if (!missing) check = *(char**)(tmp + 12);
        int active = 1;
        if (!(*(int*)(check + 12) & 8)) active = 0;
        if (active) {
            fn_800D6328(self, 6);
            goto player;
        }
    }
    fn_800D62F0(self, 6);

player:
    char* pl = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
    char* hp = *(char**)(pl + 512);
    int dead = 0;
    if (!hp || *(float*)(hp + 4) <= lbl_80282938) dead = 1;
    if (dead) {
        char* obj = *(char**)(self + 324);
        int absent = obj == 0;
        tmp = obj;
        int first = 0;
        if (!absent) first = *(int*)tmp;
        if (first == 32 || ReadMode(self) == 8 || ReadMode(self) == 13) goto done;
        if (ReadMode(self) == 4 || ReadMode(self) == 7 || self[108]) ChangeMode(self, 13);
        goto done;
    }

    {
        tmp = self + 1664;
        *(float*)(tmp + 12) = lbl_8028293C;
        char* timer = tmp;
        if (ReadMode(self) != 1 &&
            (tmp = *(char**)(self + 324), ReadMode(self) != 19) &&
            ReadMode(self) != 24 && ReadMode(self) != 25) {
            if (ReadMode(self) == 4 || ReadMode(self) == 7) {
                tmp = self;
                char* target = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
                float sz = *(float*)(self + 80);
                float sx = *(float*)(self + 72);
                float tx = *(float*)(target + 72);
                float tz = *(float*)(target + 80);
                float dz = sz - tz;
                float dx = sx - tx;
                if (dx*dx + dz*dz <= MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_) {
                    float value = *(float*)(timer + 12);
                    value = value < lbl_80282938 ? ComputeAngleBetween__13CAngleBetweenCFv(timer) : value;
                    if (value > lbl_80282940) {
                        if (*(int*)(self + 1704) <= 0) {
                            int* obj = *(int**)(self + 324);
                            int code = 0;
                            if (obj) code = obj[1];
                            if (code != 29 && x_rand2__Fii(0, 99) <= 59) {
                                self[1883] = 1;
                                ++*(int*)(self + 1704);
                            }
                        }
                        ChangeMode(self, 34);
                    }
                }
            }

            char* t0 = self + 1600;
            char* t1 = self + 1616;
            char* t2 = self + 1632;
            char* t3 = self + 1648;
            *(float*)(t0 + 12) += dt;
            *(float*)(t1 + 12) += dt;
            *(float*)(t2 + 12) += dt;
            *(float*)(t3 + 12) += dt;
        }
        char* table = *(char**)(self + 608);
        (*(void (**)(void*, float))(table + 980))(self + *(short*)(table + 976), dt);
        if (ReadMode(self) == 4 || ReadMode(self) == 7) MoveTowardsTarget__9CCreatureFf(self, dt);
        table = *(char**)(self + 608);
        (*(void (**)(void*))(table + 956))(self + *(short*)(table + 952));
    }
done:
    Update__9CCreatureFf(self, dt);
}
}
