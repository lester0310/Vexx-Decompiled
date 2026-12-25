// Actor update registration, callbacks and state notifications.
struct UpdateActor;
typedef void (*ActorCallback)(UpdateActor&, float);
struct UpdateEntry {
    int priority;
    ActorCallback callback;
};
struct UpdateList {
    UpdateEntry* first() { return begin; }
    UpdateEntry* last() { return end; }
    int allocator;
    UpdateEntry *begin, *end, *limit;
};
struct ActorUpdateMethods {
    char field0[24];
    short updateOffset, field1A;
    void (*update)(void*, float);
    char field20[72];
    short eventOffset, field6A;
    void (*event)(void*, int, int, int*);
};
struct ActorHealthState { char field0[24]; float timer; };
struct ActorUpdateState { char field0[28]; int enabled; };
struct BouncerState { char field0[112]; float timer; };
struct DamagerState { char field0[28]; float timer; };
struct ActorSpecialties {
    void* getPlatform() { return platform; }
    BouncerState* getBouncer() { return bouncer; }
    DamagerState* getDamager() { return damager; }
    char field0[44];
    BouncerState* bouncer;
    DamagerState* damager;
    char field34[20];
    void* platform;
};
struct UpdateActor {
    char field0[64];
    unsigned flags, options;
    char field48[252];
    ActorUpdateState* state;
    char field148[176];
    void* sounds;
    int field1FC;
    ActorHealthState* health;
    char field204[8];
    ActorSpecialties* specialties;
    char field210[8];
    void* events;
    char field21C[32];
    UpdateList updates;
    char field24C[20];
    ActorUpdateMethods* methods;

    void* getPlatform() {
        if (!specialties) return 0;
        return specialties->getPlatform();
    }
    BouncerState* getBouncer() {
        if (!specialties) return 0;
        return specialties->getBouncer();
    }
    DamagerState* getDamager() {
        if (!specialties) return 0;
        return specialties->getDamager();
    }
    int hasEvents() { return events ? 1 : 0; }
    int hasSounds() { return sounds ? 1 : 0; }
    int hasState() { return state ? 1 : 0; }
    void notify(int id, int* value) {
        methods->event(reinterpret_cast<char*>(this) + methods->eventOffset, id, 0, value);
    }
    int hasContactFlag() const {
        if (!(flags & 256)) return 0;
        return 1;
    }
    int keepParticles() const {
        if (!(options & 4096)) return 0;
        return 1;
    }
};

extern "C" {
void appendUpdate(UpdateList*, const UpdateEntry&);
UpdateEntry* insertUpdate(UpdateList*, UpdateEntry*, const UpdateEntry&);

void AddUpdateFunction__6CActorFiPFR6CActorf_v(UpdateActor* a, int priority, ActorCallback callback) {
    UpdateEntry* pos = a->updates.first();
    int found = 0;
    for (UpdateEntry* it = pos; !found && it != a->updates.last(); ++it) {
        if (it->callback == callback) found = 1;
        else if (priority > it->priority) pos = it + 1;
    }
    if (!found) {
        if (pos == a->updates.last()) {
            UpdateEntry empty = {0, 0};
            appendUpdate(&a->updates, empty);
            pos = a->updates.last() - 1;
        } else {
            UpdateEntry empty = {0, 0};
            pos = insertUpdate(&a->updates, pos, empty);
        }
        pos->callback = callback;
        pos->priority = priority;
    }
}

void UpdateHealth__6CActorFR6CActorf(UpdateActor& a, float dt) {
    float& timer = a.health->timer;
    if (timer > 0.0f) {
        timer -= dt;
        if (timer < 0.0f) timer = 0.0f;
    }
}

int fn_800D239C(const UpdateActor*);
void UpdateActorMode__6CActorFR6CActorf(UpdateActor& a, float dt) {
    int run = 0;
    if (a.hasState() && a.state->enabled && fn_800D239C(&a)) run = 1;
    if (run) a.methods->update(reinterpret_cast<char*>(&a) + a.methods->updateOffset, dt);
}

void* SetBehaviours__6CActorFv(UpdateActor*);
void Update__11CBehavioursFf(void*, float);
void UpdateBehaviours__6CActorFR6CActorf(UpdateActor& a, float dt) {
    Update__11CBehavioursFf(SetBehaviours__6CActorFv(&a), dt);
}

int SagWasReached__18CPlatformBehaviourCFv(void*);
int HasReturned__18CPlatformBehaviourCFv(void*);
void Update__18CPlatformBehaviourFR6CActorf(void*, UpdateActor&, float);
void UpdatePlatformBehaviour__6CActorFR6CActorf(UpdateActor& a, float dt) {
    void* platform = a.getPlatform();
    int sag = SagWasReached__18CPlatformBehaviourCFv(platform);
    int returned = HasReturned__18CPlatformBehaviourCFv(platform);
    Update__18CPlatformBehaviourFR6CActorf(platform, a, dt);
    int changes = 0;
    if (!sag && SagWasReached__18CPlatformBehaviourCFv(platform)) changes |= 1;
    if (!returned && HasReturned__18CPlatformBehaviourCFv(platform)) changes |= 2;
    if (changes) a.notify(35, &changes);
}

inline float larger(float x, float y) { return x >= y ? x : y; }

void UpdateBouncer__6CActorFR6CActorf(UpdateActor& a, float dt) {
    BouncerState* b = a.getBouncer();
    if (b->timer > 0.0f) {
        b->timer = larger(0.0f, b->timer - dt);
    }
}

void UpdateDamager__6CActorFR6CActorf(UpdateActor& a, float dt) {
    DamagerState* d = a.getDamager();
    if (d->timer > 0.0f) {
        d->timer = larger(0.0f, d->timer - dt);
    }
}

void updateEvents(void*, UpdateActor&, float);
void actorTimeUpdate(UpdateActor& a, float dt) {
    if (a.hasEvents()) updateEvents(a.events, a, dt);
}

void unsuppressSound(void*);
void SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(void*, int);
void HandleChangeInUpdateStatus__6CActorFi(UpdateActor* a, int active) {
    if (active) {
        if (a->hasSounds()) unsuppressSound(a->sounds);
        int value = 1;
        a->notify(8, &value);
    } else {
        if (a->hasSounds()) SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(a->sounds, 2);
        int value = 2;
        a->notify(8, &value);
    }
}

void SuppressParticles__6CActorFi(UpdateActor*, int);
void HandleChangeInRenderStatus__6CActorFi(UpdateActor* a, int active) {
    int suppress = 0;
    if (!active && !a->keepParticles()) suppress = 1;
    SuppressParticles__6CActorFi(a, suppress);
}

struct ContactVector { float x, y, z; };
struct ActorContact { char field0[40]; float normalY; };
extern float lbl_8030A040, lbl_8030A044;
ContactVector FaceNormal__10CCollisionCFv(const ActorContact*);

inline int contactType(const UpdateActor* a, int flagged, int normal) {
    return a->hasContactFlag() ? flagged : normal;
}

int DetermineCollisionStatus__6CActorFRC6CActorRC6CActorRC10CCollision(void*, void*, UpdateActor* a, const ActorContact* contact) {
    int result = 0;
    float y = contact->normalY;
    float faceY = FaceNormal__10CCollisionCFv(contact).y;
    if (y >= lbl_8030A040 || faceY >= lbl_8030A040)
        result = static_cast<unsigned char>(contactType(a, 3, 2));
    else if (y >= lbl_8030A044 || faceY >= lbl_8030A044)
        result = static_cast<unsigned char>(contactType(a, 12, 8));
    return result;
}
}
