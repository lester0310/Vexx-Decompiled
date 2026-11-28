// Vexx (GJXP51) - Span Area 1: fn_8019c594
// Address: 0x8019C594 - 0x8019C774 (size 0x1E0)
// Symbol: fn_8019C594

struct vector3 {
    float x, y, z;
};

struct CCollision {
    char pad[52];
    void* hitActor;
    char pad2[40];
};

extern "C" {
extern const float lbl_8027D660; // 0.0f
extern const float lbl_8027D664; // -20.0f
extern const float lbl_8027D668; // 0.25f
extern const float lbl_8027D66C; // 100000.0f
extern const char* lbl_802A7B38;
extern const char* lbl_802A7B3C;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision* col, void* actor, int mask, const vector3& start, const vector3& end, float radius
);
int x_strcmp__FPCcT0(const char*, const char*);

void fn_8019C594(char* self) {
    void* level = *(void**)self;
    char* list = self + 4;
    char* end = *(char**)(list + 8);
    char* cur = *(char**)(list + 4);
    char* mgr = *(char**)((char*)level + 0x3AC);

    while (cur != end) {
        *(void**)(cur + 4) = 0;
        cur += 24;
    }

    int count = *(int*)(mgr + 0x2A8);
    int negOne = -1;
    volatile int pad[4];
    for (int i = 0; i < count; ++i) {
        char* actor = *(char**)(mgr + 804 + i * 4);
        CCollision col;
        vector3 dir;
        dir.x = lbl_8027D660;
        dir.y = lbl_8027D664;
        dir.z = lbl_8027D660;

        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, &col, actor, 256, *(vector3*)(actor + 0x48), dir, lbl_8027D668) != 0)
        {
            char* hit = (char*)col.hitActor;
            const char* hitName = *(const char**)(hit + 0x74);
            if (x_strcmp__FPCcT0(hitName, lbl_802A7B38) == 0) {
                int slot = *(int*)(hit + 0x268);
                int idx = *(int*)(actor + 0x5BC);
                *(int*)(mgr + 864 + idx * 4) = slot;
                char* targetElem = *(char**)(list + 4) + slot * 24;
                *(void**)(targetElem + 4) = actor;
                continue;
            }
            if (x_strcmp__FPCcT0(hitName, lbl_802A7B3C) == 0) {
                char* target = 0;
                float minDist = lbl_8027D66C;
                char* cur = *(char**)(list + 4);
                char* end = *(char**)(list + 8);
                float hx = *(float*)(hit + 72);
                float hz = *(float*)(hit + 80);
                while (cur != end) {
                    char* elemObj = *(char**)cur;
                    float ex = *(float*)(elemObj + 72);
                    float ez = *(float*)(elemObj + 80);
                    float dx = ez - hz;
                    float dz = ex - hx;
                    float distSq = dx * dx + dz * dz;
                    if (distSq < minDist) {
                        target = elemObj;
                        minDist = distSq;
                    }
                    cur += 24;
                }
                int slot = *(int*)(target + 0x268);
                int idx = *(int*)(actor + 0x5BC);
                *(int*)(mgr + 864 + idx * 4) = slot;
                continue;
            }
        }
        int idx = *(int*)(actor + 0x5BC);
        *(int*)(mgr + 864 + idx * 4) = negOne;
    }
}
}
