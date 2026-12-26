// Actor and animation event dispatch
// INFERRED: the file name, from the class.
struct EventActor {
    char pad[88];
    void* context;
};

struct LinkSet {
    int unused;
    int animation;
    float duration;
    void* links;
};

struct AnimationLinks {
    int allocator;
    LinkSet** begin;
    LinkSet** end;
    unsigned size() const { return (unsigned)((char*)end - (char*)begin) >> 2; }
};

struct CTimeEvents {
    int unused;
    AnimationLinks* list;
    void* pending;
    void* animationLinks;
    void* timeLinks;
    int mode;
    float previous, current, duration;
    float animationStart, animationEnd;
    int lastAnimation;

    void TriggerActorTimeLinks(EventActor*);
    void TriggerAnimationLinks(EventActor*);
    void UpdateTimeEvents(EventActor*, float);
    void UpdateAnimationEvents(EventActor*, int, float, float);
};

extern "C" {
void __dt__18CPendingLinkEventsFv(void*, int);
void __dl__19CGameClassAllocatorPv(void*);
void Update__18CPendingLinkEventsFfR6CLevelP6CActor(void*, void*, EventActor*);
int GetCurrentAnimationFile__6CActorFv(EventActor*);
void Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses(void*, int, void*, EventActor*, EventActor*, int, void**, int);
void SetTimeLinksListPtr__11CTimeEventsFv(CTimeEvents*);
void SetCurrentAnimationLinks__11CTimeEventsFUi(CTimeEvents*, int);

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026B0D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B104[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026B120[] = "Filename not saved in release builds.";
extern const char lbl_8026B148[] = "Blocking on an async load for CRC=%x.\n";
}

CTimeEvents* __ct__11CTimeEventsFP19CAnimationLinksList(CTimeEvents* self, AnimationLinks* list) {
    self->list = list;
    self->animationLinks = 0;
    self->timeLinks = 0;
    self->previous = 0.0f;
    self->current = 0.0f;
    self->duration = 0.0f;
    self->animationStart = 0.0f;
    self->animationEnd = 0.0f;
    self->lastAnimation = -1;
    self->pending = 0;
    SetTimeLinksListPtr__11CTimeEventsFv(self);
    return self;
}

void __dt__11CTimeEventsFv(CTimeEvents* self, int flags) {
    if (self->pending) __dt__18CPendingLinkEventsFv(self->pending, 3);
    self->pending = 0;
    if (flags & 1) __dl__19CGameClassAllocatorPv(self);
}
}

void CTimeEvents::UpdateTimeEvents(EventActor* actor, float delta) {
    if (pending) Update__18CPendingLinkEventsFfR6CLevelP6CActor(pending, actor->context, actor);
    int active = timeLinks ? 1 : 0;
    if (active) {
        current += delta;
        if (current > duration) current -= duration;
        TriggerActorTimeLinks(actor);
        previous = current;
    }
}

void CTimeEvents::UpdateAnimationEvents(EventActor* actor, int animation, float start, float end) {
    if (animation != lastAnimation) {
        SetCurrentAnimationLinks__11CTimeEventsFUi(this, GetCurrentAnimationFile__6CActorFv(actor));
        lastAnimation = animation;
    }
    animationStart = start;
    animationEnd = end;
    TriggerAnimationLinks(actor);
}

extern "C" void SetTimeLinksListPtr__11CTimeEventsFv(CTimeEvents* self) {
    AnimationLinks* list = self->list;
    if (list && list->size()) {
        for (LinkSet** it = list->begin; it != self->list->end; ++it) {
            if (!(*it)->animation) {
                self->timeLinks = (*it)->links;
                self->duration = (*it)->duration;
                return;
            }
        }
    }
}

extern "C" void SetCurrentAnimationLinks__11CTimeEventsFUi(CTimeEvents* self, int animation) {
    AnimationLinks* list = self->list;
    if (list && list->size()) {
        for (LinkSet** it = list->begin; it != self->list->end; ++it) {
            if ((*it)->animation == animation) {
                self->animationLinks = (*it)->links;
                return;
            }
        }
    }
    self->animationLinks = 0;
}

void CTimeEvents::TriggerActorTimeLinks(EventActor* actor) {
    int active = timeLinks ? 1 : 0;
    if (active) {
        mode = 1;
        Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses(timeLinks, 43, actor->context, actor, actor, 0, &pending, 0);
    }
}

void CTimeEvents::TriggerAnimationLinks(EventActor* actor) {
    int active = animationLinks ? 1 : 0;
    if (active) {
        mode = 2;
        Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses(animationLinks, 43, actor->context, actor, actor, 0, &pending, 0);
    }
}
