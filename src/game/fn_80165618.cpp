// Vexx (GJXP51) - Span Area 1: fn_80165618
// Address: 0x80165618 - 0x80165884 (size 0x26C)
// Symbol: fn_80165618

struct vector3 {
    float x, y, z;
};

struct CDamageInfo {
    char pad[16];
    void* context;
    char pad2[8];
    void* attacker;
    char pad3[40];
    inline CDamageInfo(float, int) {}
};

struct DebugFlag {
    int words[3];
};

struct HitEvent {
    int id;
    int damaged;
    int pad1;
    int pad2;
};

extern "C" {
extern const float lbl_80276F8C; // 0.0f
extern const float lbl_80276F90; // 0.5f
extern DebugFlag lbl_8030A908;

int fn_800D3DC0(void*, vector3*, void*, int);
void fn_8011B008(void*, int, int);
void __11CDamageInfofi(void*, float, int);
void fn_80165884(void*, void*, void*, void*);

void fn_80165618(char* self, void* r4, char* attacker, char* target) {
    float dmg = *(float*)(self + 4);
    if (dmg == lbl_80276F8C) {
        dmg = lbl_80276F90;
    }

    if (lbl_8030A908.words[2] != 0 && lbl_8030A908.words[0] != 0) {
        volatile char pad[4];
        pad[0] = -1; pad[1] = -1; pad[2] = -1; pad[3] = -1;
    }

    char* p512 = *(char**)(target + 512);
    float invuln = p512 ? *(float*)(p512 + 24) : lbl_80276F8C;
    if (invuln > lbl_80276F8C) {
        return;
    }

    if (attacker != 0) {
        if ((*(int*)(attacker + 64) & 2) == 0) {
            return;
        }
    }

    vector3 hitPos;
    int bone = fn_800D3DC0(target, &hitPos, r4, 64);
    if (bone < 0) {
        return;
    }

    float origDmg = p512 ? *(float*)(p512 + 4) : lbl_80276F8C;

    char* level = *(char**)(target + 88);
    char* prevCtx = *(char**)(level + 436);

    char dmgContext[128];
    fn_8011B008(dmgContext, 0, 0);

    *(int*)(dmgContext + 100) = bone;
    *(void**)(dmgContext + 52) = target;
    *(vector3*)(dmgContext + 24) = hitPos;
    *(void**)(level + 436) = dmgContext;

    char dmgInfo[64];
    __11CDamageInfofi(dmgInfo, *(float*)self, 0);
    *(void**)(dmgInfo + 16) = dmgContext;
    *(void**)(dmgInfo + 8) = attacker;

    typedef void (*TakeDmgFn)(void*, void*, int);
    char* vtbl = *(char**)(target + 608);
    short adj1 = *(short*)(vtbl + 472);
    TakeDmgFn takeDmg = *(TakeDmgFn*)(vtbl + 476);
    takeDmg(target + adj1, dmgInfo, 1);

    char* p512_new = *(char**)(target + 512);
    float curDmg = p512_new ? *(float*)(p512_new + 4) : lbl_80276F8C;
    bool damaged = (curDmg > origDmg);

    HitEvent evt;
    evt.id = *(int*)(self + 32);
    evt.damaged = damaged ? 1 : 0;
    evt.pad1 = 0;
    evt.pad2 = 0;

    typedef void (*OnHitFn)(void*, int, void*, void*);
    short adj2 = *(short*)(vtbl + 104);
    OnHitFn onHit = *(OnHitFn*)(vtbl + 108);
    onHit(target + adj2, 48, attacker, &evt);

    if (attacker != 0) {
        char* aVtbl = *(char**)(attacker + 608);
        short aAdj = *(short*)(aVtbl + 104);
        OnHitFn aOnHit = *(OnHitFn*)(aVtbl + 108);
        aOnHit(attacker + aAdj, 48, target, &evt);
    }

    if (damaged) {
        fn_80165884(self, target, attacker, r4);
    }

    *(char**)(level + 436) = prevCtx;
}
}
