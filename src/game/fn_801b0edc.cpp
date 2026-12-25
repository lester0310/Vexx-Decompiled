struct Timer16 {
    float f00;
    float f04;
    float f08;
    float elapsed;
};

extern "C" {
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern const char lbl_802819A8[];
extern const float lbl_802819B4; // 0.0f
extern const float lbl_802819B8; // -1.0f
extern const float lbl_802819BC; // 0.5f

char* Player__6CLevelCFi(void* level, int idx);
void Update__6CActorFf(void* self, float dt);
void Update__9CCreatureFf(void* self, float dt);
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void* list);
char* Region__6CActorCFi(void* self, int idx);
int x_strcmp__FPCcT0(const char* a, const char* b);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
int fn_80198354(void* player);
int IgnorePlayerOutsideOfRing__Q26Bosses5CSumoCFv(void* self);
int MoveTowardsTarget__9CCreatureFf(void* self, float dt);

void Update__Q26Bosses5CSumoFf(char* self, float dt) {
    if (Player__6CLevelCFi(*(void**)(self + 0x58), 0) == 0)
        return;

    if (m_AllCreaturesAreBrainDead__9CCreature != 0) {
        Update__6CActorFf(self, dt);
        return;
    }

    char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* p512 = *(float**)(player + 0x200);
    int dead = 0;
    if (p512 == 0 || p512[1] <= lbl_802819B4)
        dead = 1;
    if (dead != 0) {
        Update__9CCreatureFf(self, dt);
        return;
    }

    char* sp = self + 0x580;
    if (*(int*)(sp + 8) == 0) {
        char* p520 = *(char**)(self + 0x208);
        int count = (p520 != 0)
                        ? size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(p520 + 0x3C)
                        : 0;
        for (int i = 0; i < count; i++) {
            char* linked = Region__6CActorCFi(self, i);
            if (linked != 0 && x_strcmp__FPCcT0(lbl_802819A8, *(const char**)(linked + 0x74)) == 0) {
                link__t8safe_ptr1Z6CActorP6CActor(self + 0x580, linked);
                break;
            }
        }
    }

    char* sub5e4 = self + 0x5E4;
    float neg1 = lbl_802819B8;
    *(float*)(sub5e4 + 0x0C) = neg1;
    float t = *(float*)(self + 0x5CC);
    if (t >= lbl_802819B4) {
        if (t > lbl_802819BC) {
            *(int*)(player + 0xA5C) = 0x7FFFFFFF;
            *(float*)(self + 0x5CC) = neg1;
        } else {
            *(float*)(self + 0x5CC) = t + dt;
        }
    }

    float zero = lbl_802819B4;
    *(float*)(self + 0x450) = zero;
    *(float*)(self + 0x454) = zero;

    if (*(int*)(self + 0x624) != 0) {
        int* mode = *(int**)(self + 0x144);
        int isNull = (mode == 0);
        int st1 = 0;
        if (!isNull)
            st1 = *mode;
        do {
        } while (0);
        bool inState = (st1 == 4);
        if (!inState) {
            int st2 = 0;
            if (!isNull)
                st2 = **(int**)(self + 0x144);
            inState = (st2 == 21);
        }

        if (inState && (fn_80198354(player) != 0 || IgnorePlayerOutsideOfRing__Q26Bosses5CSumoCFv(self) != 0)) {
            char* m = *(char**)(self + 0x144);
            bool hasM = (m != 0);
            if (hasM)
                *(int*)(m + 0x24) = 0;
            typedef void (*VFnState)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((VFnState)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 2);
        }

        Timer16* t0 = (Timer16*)(self + 0x5F4);
        Timer16* t1 = (Timer16*)(self + 0x604);
        Timer16* t2 = (Timer16*)(self + 0x614);
        t0->elapsed += dt;
        t1->elapsed += dt;
        t2->elapsed += dt;
    }

    MoveTowardsTarget__9CCreatureFf(self, dt);
    typedef void (*VFnF)(void*, float);
    char* vt = *(char**)(self + 0x260);
    ((VFnF)*(void**)(vt + 0x3D4))(self + *(short*)(vt + 0x3D0), dt);
    Update__9CCreatureFf(self, dt);
}
}
