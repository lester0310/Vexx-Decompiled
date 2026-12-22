// Vexx (GJXP51) - Span Area 1: fn_8019c594
// Address: 0x8019C594 - 0x8019C774 (size 0x1E0)
// Symbol: fn_8019C594

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct CCollision {
    char pad[52];
    char* hitActor;
    char pad2[48];
};

struct Slot {
    char* obj;
    char* actor;
    char pad[16];
};

struct SlotList {
    int pad;
    Slot* first;
    Slot* last;
    Slot* begin() { return first; }
    Slot* end() { return last; }
    Slot& operator[](int i) { return first[i]; }
    char* Nearest(const vector3& hp) {
        char* target = 0;
        float minDist = 100000.0f;
        Slot* s = begin();
        Slot* e = end();
        for (; s != e; ++s) {
            char* o = s->obj;
            float dx = *(float*)(o + 72) - hp.x;
            float dz = *(float*)(o + 80) - hp.z;
            float d = dx * dx + dz * dz;
            if (d < minDist) {
                target = o;
                minDist = d;
            }
        }
        return target;
    }
};

struct Mgr {
    char pad[0x2A8];
    int count;
    char pad2[804 - 0x2AC];
    char* actors[15];
    int slots[1];
};

struct Self {
    char* level;
    SlotList list;
};

extern "C" {
extern const char* lbl_802A7B38;
extern const char* lbl_802A7B3C;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision* col, void* actor, int mask, const vector3& start, const vector3& end, float radius
);
int x_strcmp__FPCcT0(const char*, const char*);

void fn_8019C594(Self* self) {
    Mgr* mgr = *(Mgr**)(self->level + 0x3AC);
    Slot* s = self->list.begin();
    Slot* e = self->list.end();
    for (; s != e; ++s) {
        s->actor = 0;
    }

    int count = mgr->count;
    for (int i = 0; i < count; ++i) {
        char* level = self->level;
        char* actor = mgr->actors[i];
        CCollision col;
        vector3 dir;
        CCollision* pCol = &col;
        vector3* pDir = &dir;
        pDir->x = 0.0f;
        pDir->y = -20.0f;
        pDir->z = 0.0f;

        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, pCol, actor, 256, *(vector3*)(actor + 0x48), *pDir, 0.25f) != 0)
        {
            if (x_strcmp__FPCcT0(*(const char**)(pCol->hitActor + 0x74), lbl_802A7B38) == 0) {
                int slot = mgr->slots[*(int*)(actor + 0x5BC)] = *(int*)(pCol->hitActor + 0x268);
                self->list[slot].actor = actor;
            } else if (x_strcmp__FPCcT0(*(const char**)(pCol->hitActor + 0x74), lbl_802A7B3C) == 0) {
                mgr->slots[*(int*)(actor + 0x5BC)] =
                    *(int*)(self->list.Nearest(*(vector3*)(pCol->hitActor + 0x48)) + 0x268);
            } else {
                mgr->slots[*(int*)(actor + 0x5BC)] = -1;
            }
        } else {
            mgr->slots[*(int*)(actor + 0x5BC)] = -1;
        }
    }
}
}

// Per-TU copy of a shared header string (223 copies in retail); owning it keeps the unit's .rodata contiguous.
extern const char lbl_8027D670[] = "Blocking on an async load for CRC=%x.\n";
