// Vexx (GJXP51) - level focus, state flags, render list and level fragments
// Range: 0x80052340 - 0x80052C50 (2320 bytes, 32 functions)

struct Actor;
struct ActorPtr {
    int previous, next;
    Actor* actor;
    bool IsSet() const {
        bool set = true;
        if (!actor)
            set = false;
        return set;
    }
};

struct Resources {
    char pad0[20];
    int id;
};

struct ActorBase {
    char pad0[32];
    Actor* next;                    // 32
    char pad36[8];
    unsigned short renderIndex;     // 44
    char pad46[86];
    Actor* children;                // 132
    int word136;
    int childCount;                 // 140
    char pad144[364];
    Resources* resources;           // 508
    char pad512[96];

    Actor* FirstChild() const { return childCount ? children : 0; }
};
struct Actor : ActorBase {
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12();
    virtual void HandleEvent(int event, int sender, const int* data);     // 13
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44();
    virtual void LoadResources(int id, int unused);                       // 45
};

struct ActorList {
    int allocator;
    Actor** first;
    Actor** last;
};

// Slots hold actor handles; slot 0 means "not in the list".
struct RenderList {
    int* slots;
    int& operator[](int index) { return slots[index]; }
};

struct Level {
    char pad0[192];
    int allocator192;
    Actor** firstActor;             // 196
    Actor** lastActor;              // 200
    char pad204[128];
    RenderList renderList;          // 332
    char pad336[172];
    ActorPtr focus[9];              // 508
    ActorPtr previousFocus[9];      // 616
    char pad724[60];
    int state;                      // 784
    char pad788[16];
    ActorList reserved;             // 804
    char pad816[4];
    int word820;
    int word824;
    char pad828[16];
    unsigned char updated;                  // 844
    unsigned char pendingReload;            // 845
    unsigned char allowsOthersToUpdate;     // 846
    unsigned char dead;                     // 847
    unsigned char isPortalTarget;           // 848
    unsigned char byte849;
    unsigned char pendingStandby;           // 850
    unsigned char rendered;                 // 851
    unsigned char wasJustMovedOffStandby;   // 852
    unsigned char byte853;
    unsigned char wasJustLoaded;            // 854

    bool IsIdle() const {
        bool idle = false;
        if (state == 0 || state == 11)
            idle = true;
        return idle;
    }
};

struct Loader {
    char pad0[28];
    int busy;
};
struct Game {
    char pad0[156];
    Loader* loader;
};

enum { FRAGMENT_EMPTY = 0, FRAGMENT_LOADING = 1, FRAGMENT_LOADED = 3 };

struct Fragment {
    Actor* actor;                   // 0
    int word4, word8;
    int state;                      // 12
    int word16;
    int updated;                    // 20
    int rendered;                   // 24
};

struct StringHash { int value; };

extern void* m_EmptyData__Q25x_std6string __asm__("m_EmptyData__Q25x_std6string");
extern "C" void Delete__Q25x_std6stringFv(void*);
extern "C" void __builtin_delete(void*);

struct String {
    void* data;
    ~String() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};
struct FragmentName {
    int word0;
    String level;
    String fragment;
};
struct FragmentNames {
    int allocator;
    FragmentName** first;
    FragmentName** last;
    FragmentName*& Back() { return *(last - 1); }
    int Size() const { return last - first; }
};

extern "C" {
extern Game* _g_Game;

ActorPtr& __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(ActorPtr&, const ActorPtr&);
void link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, Actor*);
Actor* __rf__17safe_ptrCFv(const ActorPtr*);
Actor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorPtr*);
void __as__11CStringHashFPCc(StringHash*, const char*);
Actor** fn_802262E4(Actor** first, Actor** last, Actor* const* value);
void push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(ActorList*, Actor* const*);
void fn_80050530(int, int);
int ResourcesAreLoaded__6CActorCFv(const Actor*);
void SetNeverUpdates__6CActorFi(Actor*, int);
void SetRendered__6CActorFi(Actor*, int);
void UnloadGeometry__6CActorFv(Actor*);
void UnloadActorResources__FP6CActor(Actor*);
void __ct__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FRCQ25x_std28allocator_P14CLevelFragment_(FragmentNames*, const char*);
void reserve__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUi(FragmentNames*, int);
void fn_8022695C(FragmentNames*);
void fn_80226388(FragmentNames*, int);

int fn_80052574(const Level*);
int ActorResourcesLoaded__FP6CActor(const Actor*);
void LoadActorResources__FP6CActor(Actor*);

static inline void sendEvent(const ActorPtr& to, int event, int sender, const int& data) {
    __rf__17safe_ptrCFv(&to)->HandleEvent(event, sender, &data);
}
static inline void sendFocus(const ActorPtr& to, int focused) { sendEvent(to, 25, 0, focused); }

// 0x80052340: change the actor a camera follows, telling the old and the new one
void SetFocus__6CLevelFiP6CActori(Level* self, int camera, Actor* actor, int notify) {
    ActorPtr& previous = self->previousFocus[camera];
    ActorPtr& focus = self->focus[camera];
    __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(previous, focus);
    link__t8safe_ptr1Z6CActorP6CActor(&focus, actor);
    if (notify) {
        if (self->previousFocus[camera].IsSet()) {
            sendFocus(previous, 0);
        }
        if (self->focus[camera].IsSet() && actor == __opP6CActor__Ct8safe_ptr1Z6CActor(&focus)) {
            sendFocus(focus, 1);
        }
    }
}

void fn_80052464() {}

void SetUpdated__6CLevelFi(Level* self, int value) { self->updated = value; }
void CLevel_SetPendingReload(Level* self, int value) { self->pendingReload = value; }
void SetAllowsOthersToUpdate__6CLevelFi(Level* self, int value) { self->allowsOthersToUpdate = value; }
void CLevel_SetDead(Level* self, int value) { self->dead = value; }
void CLevel_SetIsPortalTarget(Level* self, int value) { self->isPortalTarget = value; }
void CLevel_SetPendingStandby(Level* self, int value) { self->pendingStandby = value; }
void CLevel_SetRendered(Level* self, int value) { self->rendered = value; }
void CLevel_SetWasJustMovedOffStandby(Level* self, int value) { self->wasJustMovedOffStandby = value; }

int HashedId__6CLevelFPCc(const char* name) {
    StringHash hash;
    __as__11CStringHashFPCc(&hash, name);
    return hash.value;
}

int LastActorId__6CLevelCFv(const Level* self) {
    const ActorList* actors = reinterpret_cast<const ActorList*>(&self->allocator192);
    return (actors->last - actors->first) - 1;
}

// 0x800524F0: true once, when the level has finished loading
int fn_800524F0(Level* self) {
    int loaded = 0;
    if (!self->wasJustLoaded) {
        if (self->IsIdle() || (self->state == 4 && fn_80052574(self))) {
            loaded = 1;
            self->wasJustLoaded = loaded;
        }
    }
    return loaded;
}

int fn_80052574(const Level* self) {
    int loaded;
    if (_g_Game->loader->busy)
        loaded = self->state == 11;
    else
        loaded = 1;
    return loaded;
}

void CGame_StartThreadedLevelLoad() {}

void RemoveFromRenderList__6CLevelFR6CActor(Level* self, Actor* actor) {
    int index = actor->renderIndex;
    if (index) {
        int empty = 0;
        actor->renderIndex = empty;
        self->renderList[index] = empty;
    }
}

void fn_800525D0(Level* self, int value) { self->word820 = value; }

void fn_800525D8(Level* self, Actor* actor) {
    ActorList& list = self->reserved;
    if (fn_802262E4(list.first, list.last, &actor) == list.last)
        push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(&list, &actor);
}

void view_SetMatrixLocked(char* self, int locked) { *reinterpret_cast<int*>(self + 76) = locked; }

void fn_80052638() {}

void fn_8005263C(Level* self, int value) { self->word824 = value; }

void fn_80052644() { fn_80050530(1, 65535); }

static inline int allLoaded(const Actor* actor) {
    if (ResourcesAreLoaded__6CActorCFv(actor)) {
        for (const Actor* child = actor->FirstChild(); child; child = child->next)
            if (!ActorResourcesLoaded__FP6CActor(child))
                return 0;
        return 1;
    }
    return 0;
}
static inline void loadAll(Actor* actor) {
    if (actor->resources)
        actor->LoadResources(actor->resources->id, 0);
    for (Actor* child = actor->FirstChild(); child; child = child->next)
        LoadActorResources__FP6CActor(child);
}

// 0x80052670: switch the fragment on once its actor's resources are in memory
void Update__14CLevelFragmentFv(Fragment* self) {
    if (self->state == FRAGMENT_LOADING && !_g_Game->loader->busy && allLoaded(self->actor)) {
        self->state = FRAGMENT_LOADED;
        SetNeverUpdates__6CActorFi(self->actor, self->updated == 0);
        SetRendered__6CActorFi(self->actor, self->rendered);
    }
}

static inline void startLoading(Fragment* self) {
    if (self->state != FRAGMENT_LOADING && self->state != FRAGMENT_LOADED) {
        loadAll(self->actor);
        self->state = FRAGMENT_LOADING;
    }
}

void SetRendered__14CLevelFragmentFi(Fragment* self, int rendered) {
    Actor* actor = self->actor;
    self->rendered = rendered;
    if (actor) {
        if (rendered) {
            int loaded = self->state == FRAGMENT_LOADED;
            if (loaded) {
                SetRendered__6CActorFi(actor, rendered);
            } else if (self->state != FRAGMENT_LOADING && !loaded) {
                loadAll(actor);
                self->state = FRAGMENT_LOADING;
            }
        } else {
            SetRendered__6CActorFi(actor, 0);
        }
    }
}

void SetUpdated__14CLevelFragmentFi(Fragment* self, int updated) {
    Actor* actor = self->actor;
    self->updated = updated;
    if (actor) {
        if (updated) {
            int loaded = self->state == FRAGMENT_LOADED;
            if (loaded) {
                SetNeverUpdates__6CActorFi(actor, 0);
            } else if (self->state != FRAGMENT_LOADING && !loaded) {
                loadAll(actor);
                self->state = FRAGMENT_LOADING;
            }
        } else {
            SetNeverUpdates__6CActorFi(actor, 1);
        }
    }
}

void SetActor__14CLevelFragmentFP6CActor(Fragment* self, Actor* actor) { self->actor = actor; }

void LoadActorResources__FP6CActor(Actor* actor) { loadAll(actor); }

int ActorResourcesLoaded__FP6CActor(const Actor* actor) { return allLoaded(actor); }

void fn_80052A14(Fragment* self) { startLoading(self); }

// 0x80052AB8: switch the fragment off and free its actor's resources
void Unload__14CLevelFragmentFv(Fragment* self) {
    if (self->state == FRAGMENT_LOADING) {
        self->word16 = 0;
    } else {
    SetNeverUpdates__6CActorFi(self->actor, 1);
    SetRendered__6CActorFi(self->actor, 0);
    Actor* actor = self->actor;
    UnloadGeometry__6CActorFv(actor);
    for (Actor* child = actor->FirstChild(); child; child = child->next)
        UnloadActorResources__FP6CActor(child);
    self->state = FRAGMENT_EMPTY;
    self->word16 = 0;
    self->updated = 0;
    self->rendered = 0;
    }
}

FragmentNames* __ct__15CLevelFragmentsFv(FragmentNames* self) {
    char allocator;
    __ct__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FRCQ25x_std28allocator_P14CLevelFragment_(self, &allocator);
    reserve__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUi(self, 10);
    return self;
}

void __dt__15CLevelFragmentsFv(FragmentNames* self, int flags) {
    if (self->last > self->first) {
        do {
            delete self->Back();
            fn_8022695C(self);
        } while (self->last > self->first);
    }
    fn_80226388(self, 2);
    if (flags & 1)
        __builtin_delete(self);
}
}
