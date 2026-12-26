// Vexx (GJXP51) - the last functions of Level.cpp: focus, state flags, render list
// Range: 0x80052340 - 0x80052670 (816 bytes, 21 functions). The rest of the original file is scene_level_management_suite.cpp.

// This file also writes the method table of CLevel.
#pragma implementation "level.hpp"

struct CActor;
struct ActorPtr {
    int previous, next;
    CActor* actor;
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
    CActor* next;                    // 32
    char pad36[8];
    unsigned short renderIndex;     // 44
    char pad46[86];
    CActor* children;                // 132
    int word136;
    int childCount;                 // 140
    char pad144[364];
    Resources* resources;           // 508
    char pad512[96];

    CActor* FirstChild() const { return childCount ? children : 0; }
};
struct CActor : ActorBase {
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
    CActor** first;
    CActor** last;
};

// Slots hold actor handles; slot 0 means "not in the list".
struct RenderList {
    int* slots;
    int& operator[](int index) { return slots[index]; }
};

#include "game/vector3_fields.hpp"
#include "game/level.hpp"

inline bool IsIdle(const CLevel* level) {
    bool idle = false;
    if (level->m_loadState == 0 || level->m_loadState == 11)
        idle = true;
    return idle;
}

struct Loader {
    char pad0[28];
    int busy;
};
struct Game {
    char pad0[156];
    Loader* loader;
};

struct StringHash { int value; };

extern "C" {
extern Game* _g_Game;

ActorPtr& __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(ActorPtr&, const ActorPtr&);
void link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, CActor*);
CActor* __rf__17safe_ptrCFv(const ActorPtr*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorPtr*);
void __as__11CStringHashFPCc(StringHash*, const char*);
CActor** find_PUi_Ui___5x_stdFPUiPUiRCUi(CActor** first, CActor** last, CActor* const* value);
void push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(ActorList*, CActor* const*);
void __sinit_scene_level_management_suite_cpp(int, int);

int ResourcesHaveBeenLoaded__6CLevelCFv(const CLevel*);

static inline void sendEvent(const ActorPtr& to, int event, int sender, const int& data) {
    __rf__17safe_ptrCFv(&to)->HandleEvent(event, sender, &data);
}
static inline void sendFocus(const ActorPtr& to, int focused) { sendEvent(to, 25, 0, focused); }

// 0x80052340: change the actor a camera follows, telling the old and the new one
void SetFocus__6CLevelFiP6CActori(CLevel* self, int camera, CActor* actor, int notify) {
    ActorPtr& previous = reinterpret_cast<ActorPtr*>(self->m_previousFocus)[camera];
    ActorPtr& focus = reinterpret_cast<ActorPtr*>(self->m_focus)[camera];
    __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(previous, focus);
    link__t8safe_ptr1Z6CActorP6CActor(&focus, actor);
    if (notify) {
        if (reinterpret_cast<ActorPtr*>(self->m_previousFocus)[camera].IsSet()) {
            sendFocus(previous, 0);
        }
        if (reinterpret_cast<ActorPtr*>(self->m_focus)[camera].IsSet() && actor == __opP6CActor__Ct8safe_ptr1Z6CActor(&focus)) {
            sendFocus(focus, 1);
        }
    }
}

void UpdateLevelLoad__6CLevelFv() {}

void SetUpdated__6CLevelFi(CLevel* self, int value) { self->m_isUpdated = value; }
void CLevel_SetPendingReload(CLevel* self, int value) { self->m_isReloadPending = value; }
void SetAllowsOthersToUpdate__6CLevelFi(CLevel* self, int value) { self->m_allowsOthersToUpdate = value; }
void CLevel_SetDead(CLevel* self, int value) { self->m_isDead = value; }
void CLevel_SetIsPortalTarget(CLevel* self, int value) { self->m_isPortalTarget = value; }
void CLevel_SetPendingStandby(CLevel* self, int value) { self->m_isStandbyPending = value; }
void CLevel_SetRendered(CLevel* self, int value) { self->m_isRendered = value; }
void CLevel_SetWasJustMovedOffStandby(CLevel* self, int value) { self->m_wasJustMovedOffStandby = value; }

int HashedId__6CLevelFPCc(const char* name) {
    StringHash hash;
    __as__11CStringHashFPCc(&hash, name);
    return hash.value;
}

int LastActorId__6CLevelCFv(const CLevel* self) {
    const ActorList* actors = reinterpret_cast<const ActorList*>(&self->m_actorsByNumber);
    return (actors->last - actors->first) - 1;
}

// 0x800524F0: true once, when the level has finished loading
int WasJustLoaded__6CLevelFv(CLevel* self) {
    int loaded = 0;
    if (!self->m_wasJustLoaded) {
        if (IsIdle(self) || (self->m_loadState == 4 && ResourcesHaveBeenLoaded__6CLevelCFv(self))) {
            loaded = 1;
            self->m_wasJustLoaded = loaded;
        }
    }
    return loaded;
}

int ResourcesHaveBeenLoaded__6CLevelCFv(const CLevel* self) {
    int loaded;
    if (_g_Game->loader->busy)
        loaded = self->m_loadState == 11;
    else
        loaded = 1;
    return loaded;
}

void CGame_StartThreadedLevelLoad() {}

void RemoveFromRenderList__6CLevelFR6CActor(CLevel* self, CActor* actor) {
    int index = actor->renderIndex;
    if (index) {
        int empty = 0;
        actor->renderIndex = empty;
        reinterpret_cast<CLevelList<int>&>(self->m_renderedActors)[index] = empty;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetParentId__6CLevelFi(CLevel* self, int value) { self->m_parentId = value; }

void fn_800525D8(CLevel* self, CActor* actor) {
    ActorList& list = reinterpret_cast<ActorList&>(self->m_standbyChildren);
    if (find_PUi_Ui___5x_stdFPUiPUiRCUi(list.first, list.last, &actor) == list.last)
        push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(&list, &actor);
}

// Name INFERRED (not recovered): describes what the code does.
void CLevel_SetState(char* self, int locked) { *reinterpret_cast<int*>(self + 76) = locked; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void PrepareForLevelLoad__6CLevelFP6CActorPCc() {}

void fn_8005263C(CLevel* self, int value) { self->unknown824 = value; }

void _GLOBAL__I_scene_level_management_suite_cpp() { __sinit_scene_level_management_suite_cpp(1, 65535); }
}
