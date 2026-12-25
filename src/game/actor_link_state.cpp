// Actor state notifications, link traversal and geometry dispatch.
struct LinkValue { int type, data; };
struct ActorLinkState { unsigned char enabled; LinkValue value; int stamp; };
struct LinkLevel { char field0[392]; int stamp; };
struct LinkType { char field0[248]; void* links; };
struct LinkEventMethods {
    char field0[104];
    short offset, reserved;
    void (*event)(void*, int, int, LinkValue*);
};
struct GeometryQuery {
    short offset, reserved;
    int (*call)(void*);
};
struct LinkGeometryMethods {
    char field0[80];
    GeometryQuery first, second, third;
};
struct LinkGeometry {
    int field0;
    void* mesh;
    char field8[44];
    LinkGeometryMethods* methods;
};
struct LinkActor {
    char field0[88];
    LinkLevel* level;
    char field5C[52];
    LinkGeometry* geometry;
    char field94[324];
    void* links;
    char field1DC[32];
    LinkType* type;
    char field200[16];
    void* data;
    char field214[20];
    ActorLinkState* state;
    char field22C[52];
    LinkEventMethods* methods;
    void* typeLinks() const {
        if (type) return type->links;
        return 0;
    }
    void notify(LinkValue* value) {
        methods->event(reinterpret_cast<char*>(this) + methods->offset, 19, 0, value);
    }
};
struct LinkIterator {
    void* links;
    short cause;
    char field6[6];
    void* current;
    int valid() const { return current ? 1 : 0; }
};

extern "C" {
void SetJoystick__6CActorFRC9CJoystick(LinkActor*, const LinkValue&);
void MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi(LinkValue*, int);
void ReleaseJoystick__6CActorFv(LinkActor*);
LinkValue* Joystick__6CActorCFv(LinkActor* a) { return &a->state->value; }
const LinkValue* Joystick__6CActorFv(const LinkActor* a) { return &a->state->value; }
void SetJoystickNumber__6CActorFi(LinkActor* a, int id) {
    if (!id) ReleaseJoystick__6CActorFv(a);
    else {
        LinkValue value;
        value.data = id - 1;
        SetJoystick__6CActorFRC9CJoystick(a, value);
    }
}
void ReleaseJoystick__6CActorFv(LinkActor* a) {
    if (a->state) {
        a->state->enabled = 0;
        LinkValue value;
        MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi(&value, 0);
        a->notify(&value);
    }
}
void RestoreJoystick__6CActorFv(LinkActor* a) {
    if (!a->state) {
        LinkValue value;
        value.data = 0;
        SetJoystick__6CActorFRC9CJoystick(a, value);
    } else {
        a->state->enabled = 1;
        int stamp = a->level ? a->level->stamp : 0;
        a->state->stamp = stamp;
        LinkValue value;
        MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi(&value, 1);
        a->notify(&value);
    }
}

extern void* _g_Game;
extern const char lbl_80267AE0[], lbl_80267B08[];
void LogWarning__5CGameFPCce(void*, const char*, ...);
const char* ChooseActorTypeName__6CActorFPCc(void*, const char* name) {
    if (name && name[0] == '<') {
        LogWarning__5CGameFPCce(_g_Game, lbl_80267AE0, name);
        name = 0;
    }
    return name;
}
const char* ChooseParticleName__6CActorFPCc(void*, const char* name) {
    if (name && name[0] == '<') {
        LogWarning__5CGameFPCce(_g_Game, lbl_80267B08, name);
        name = 0;
    }
    return name;
}
void* AnimationLoopNumber__6CActorCFv(const LinkActor* a) {
    void* result = 0;
    void* mesh = a->geometry ? a->geometry->mesh : 0;
    if (mesh) result = a->data;
    return result;
}

int Begin__18CLinkCauseIteratorFPC6CLinkss(LinkIterator*, void*, short);
void __pp__18CLinkCauseIteratorFv(LinkIterator*);
int FindFirstCause__6CActorCFsR18CLinkCauseIterator(const LinkActor* a, short cause, LinkIterator& it) {
    void* links = a->links;
    void* fallback = a->typeLinks();
    if (!Begin__18CLinkCauseIteratorFPC6CLinkss(&it, links, cause))
        Begin__18CLinkCauseIteratorFPC6CLinkss(&it, fallback, cause);
    return it.valid();
}
int FindNextCause__6CActorCFR18CLinkCauseIterator(const LinkActor* a, LinkIterator& it) {
    if (it.current) {
        __pp__18CLinkCauseIteratorFv(&it);
        if (!it.current) {
            void* links = a->links;
            if (it.links == links)
                Begin__18CLinkCauseIteratorFPC6CLinkss(&it, a->typeLinks(), it.cause);
        }
    }
    return it.valid();
}
int fn_800D62B8(LinkActor* a) {
    LinkGeometry* g = a->geometry;
    return g->methods->first.call(reinterpret_cast<char*>(g) + g->methods->first.offset);
}
int fn_800D62F0(LinkActor* a) {
    LinkGeometry* g = a->geometry;
    return g->methods->second.call(reinterpret_cast<char*>(g) + g->methods->second.offset);
}
int fn_800D6328(LinkActor* a) {
    LinkGeometry* g = a->geometry;
    return g->methods->third.call(reinterpret_cast<char*>(g) + g->methods->third.offset);
}
}
