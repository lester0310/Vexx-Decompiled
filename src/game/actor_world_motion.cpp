// Actor region callbacks, world directions, movement and rendering
struct WorldVector { float x, y, z; };
struct ActorEventTable {
    char reserved[104];
    short offset, unused;
    void (*send)(void*, int, void*, int);
};
struct CollisionResponse {
    int enabled, flags, mode;
    char fields[12];
    int result;
    int extra;
    CollisionResponse() : enabled(1), flags(0), mode(4), result(0) {}
};
struct Collision { char fields[104]; };

extern "C" {
extern const WorldVector lbl_80309FAC, lbl_80309FB8, lbl_80309FC4, lbl_80309FD0, lbl_80309FDC;
extern const float lbl_80267C74;
extern char lbl_80309E5C[];
WorldVector UnscaledWorldDirection__6CActorCFRC7vector3(const void*, const WorldVector&);
int Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(
    void*, const WorldVector&, Collision&, CollisionResponse&, void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void SuppressParticles__6CActorFi(void*, int);
void __dt__9CAutoSpinFv(void*, int);

int HandleCollisionFromParticle__6CActorFR9CParticleRC10CCollision() { return 1; }
void HandleEntryIntoRegion__6CActorFR7CRegion() {}
void HandleExitFromRegion__6CActorFR7CRegion(void*, void*) {}

void HandleNudge__6CActorFUif(unsigned char* self, unsigned nudge, float) {
    if (nudge) self[110] = 1;
}

void fn_800D388C() {}

WorldVector ForwardInWorld__6CActorCFv(const void* self) {
    return UnscaledWorldDirection__6CActorCFRC7vector3(self, lbl_80309FAC);
}

WorldVector BackwardInWorld__6CActorCFv(const void* self) {
    return UnscaledWorldDirection__6CActorCFRC7vector3(self, lbl_80309FB8);
}

WorldVector RightwardInWorld__6CActorCFv(const void* self) {
    return UnscaledWorldDirection__6CActorCFRC7vector3(self, lbl_80309FC4);
}

WorldVector LeftwardInWorld__6CActorCFv(const void* self) {
    return UnscaledWorldDirection__6CActorCFRC7vector3(self, lbl_80309FD0);
}

WorldVector UpwardInWorld__6CActorCFv(const void* self) {
    return UnscaledWorldDirection__6CActorCFRC7vector3(self, lbl_80309FDC);
}

void HandleExitByActor__6CActorFR6CActor(char* self, void* argument) {
    if (self[46]) {
        ActorEventTable* table = *reinterpret_cast<ActorEventTable**>(self + 608);
        table->send(self + table->offset, 13, argument, 0);
    }
}

int Move__6CActorFRC7vector3P18CCollisionSubspacei(
    void* self, const WorldVector& delta, void* subspace, int flags) {
    Collision collision;
    CollisionResponse response;
    response.flags = flags;
    return Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(
        self, delta, collision, response, subspace);
}

void ClearShove__6CActorFv(char* self) {
    WorldVector* shove = reinterpret_cast<WorldVector*>(self + 296);
    shove->x = shove->y = shove->z = lbl_80267C74;
}

void HandleBeingCrushed__6CActorFP6CActor() {}
void HandleCrushingOther__6CActorFR6CActor() {}

static inline int hasSetting(char* self, unsigned mask) {
    return (*reinterpret_cast<unsigned*>(self + 68) & mask) ? 1 : 0;
}

void SetRendered__6CActorFi(char* self, int rendered) {
    if (rendered) AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 64);
    else RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 64);
    int independent = hasSetting(self, 4096);
    if (!independent) SuppressParticles__6CActorFi(self, !rendered);
}

void fn_800D3AE0() {
    __dt__9CAutoSpinFv(lbl_80309E5C, 2);
}
}
