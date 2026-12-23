// Span 3: 0x800D5BB0 - 0x800D6824
#include "actor_behavior.hpp"

extern "C" {
// 0x800D5BB0 (204 bytes): fn_800D5BB0
void fn_800D5BB0() {
}
}

extern "C" {
// 0x800D5C7C (56 bytes): fn_800D5C7C
void fn_800D5C7C() {
}
}

extern "C" {
// 0x800D5CB4 (64 bytes): fn_800D5CB4
void fn_800D5CB4() {
}
}

extern "C" {
// 0x800D5CF4 (64 bytes): fn_800D5CF4
void fn_800D5CF4() {
}
}

extern "C" {
// 0x800D5D34 (64 bytes): fn_800D5D34
void fn_800D5D34() {
}
}

extern "C" {
// 0x800D5D74 (64 bytes): fn_800D5D74
void fn_800D5D74() {
}
}

extern "C" {
// 0x800D5DB4 (124 bytes): AddFollowingParticle__6CActorFP5CEmit
void AddFollowingParticle__6CActorFP5CEmit() {
}
}

extern "C" {
// 0x800D5E30 (168 bytes): RemoveFollowingParticle__6CActorFP5CEmit
void RemoveFollowingParticle__6CActorFP5CEmit() {
}
}

// 0x800D5ED8 (168 bytes): CActor::ParticleFollowingRemove
void CActor::ParticleFollowingRemove() {
}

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
    void* getMesh() { return mesh; }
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
    void* mesh() const {
        if (geometry) return geometry->getMesh();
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
void fn_800D0570(LinkActor*, const LinkValue&);
void fn_8005E3B4(LinkValue*, int);
void fn_800D5FD4(LinkActor*);
LinkValue* fn_800D5F80(LinkActor* a) { return &a->state->value; }
const LinkValue* fn_800D5F8C(const LinkActor* a) { return &a->state->value; }
void fn_800D5F98(LinkActor* a, int id) {
    if (!id) fn_800D5FD4(a);
    else {
        LinkValue value;
        value.data = id - 1;
        fn_800D0570(a, value);
    }
}
void fn_800D5FD4(LinkActor* a) {
    if (a->state) {
        a->state->enabled = 0;
        LinkValue value;
        fn_8005E3B4(&value, 0);
        a->notify(&value);
    }
}
void fn_800D6044(LinkActor* a) {
    if (!a->state) {
        LinkValue value;
        value.data = 0;
        fn_800D0570(a, value);
    } else {
        a->state->enabled = 1;
        a->state->stamp = a->level ? a->level->stamp : 0;
        LinkValue value;
        fn_8005E3B4(&value, 1);
        a->notify(&value);
    }
}

extern void* _g_Game;
extern const char lbl_80267AE0[], lbl_80267B08[];
void LogWarning__5CGameFPCce(void*, const char*, ...);
const char* fn_800D60E0(void*, const char* name) {
    if (name && name[0] == '<') {
        LogWarning__5CGameFPCce(_g_Game, lbl_80267AE0, name);
        name = 0;
    }
    return name;
}
const char* fn_800D6130(void*, const char* name) {
    if (name && name[0] == '<') {
        LogWarning__5CGameFPCce(_g_Game, lbl_80267B08, name);
        name = 0;
    }
    return name;
}
void* fn_800D6180(const LinkActor* a) {
    void* result = 0;
    if (a->mesh()) result = a->data;
    return result;
}

int Begin__18CLinkCauseIteratorFPC6CLinkss(LinkIterator*, void*, short);
void __pp__18CLinkCauseIteratorFv(LinkIterator*);
int fn_800D61AC(const LinkActor* a, short cause, LinkIterator& it) {
    void* fallback = a->typeLinks();
    if (!Begin__18CLinkCauseIteratorFPC6CLinkss(&it, a->links, cause))
        Begin__18CLinkCauseIteratorFPC6CLinkss(&it, fallback, cause);
    return it.valid();
}
int FindNextCause__6CActorCFR18CLinkCauseIterator(const LinkActor* a, LinkIterator& it) {
    if (it.current) {
        __pp__18CLinkCauseIteratorFv(&it);
        if (!it.current && it.links == a->links)
            Begin__18CLinkCauseIteratorFPC6CLinkss(&it, a->typeLinks(), it.cause);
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

// 0x800D6360 (60 bytes): CActor::RemoveUpdateGridPlacement
void CActor::RemoveUpdateGridPlacement() {
}

extern "C" {
// 0x800D639C (60 bytes): RemoveRenderGridPlacement__6CActorFv
void RemoveRenderGridPlacement__6CActorFv() {
}
}

extern "C" {
// 0x800D63D8 (120 bytes): SetCollisionGridPlacement__6CActorFv
void SetCollisionGridPlacement__6CActorFv() {
}
}

extern "C" {
// 0x800D6450 (36 bytes): fn_800D6450
void fn_800D6450() {
}
}

extern "C" {
// 0x800D6474 (176 bytes): SetRenderGridPlacement__6CActorFv
void SetRenderGridPlacement__6CActorFv() {
}
}

extern "C" {
// 0x800D6524 (136 bytes): fn_800D6524
void fn_800D6524() {
}
}

// 0x800D65AC (44 bytes): CActor::SetAnimationMultiplier
void CActor::SetAnimationMultiplier() {
}

extern "C" {
// 0x800D65D8 (56 bytes): fn_800D65D8
void fn_800D65D8() {
}
}

extern "C" {
// 0x800D6610 (88 bytes): fn_800D6610
void fn_800D6610() {
}
}

extern "C" {
// 0x800D6668 (200 bytes): fn_800D6668
void fn_800D6668() {
}
}

extern "C" {
// 0x800D6730 (84 bytes): fn_800D6730
void fn_800D6730() {
}
}

extern "C" {
// 0x800D6784 (12 bytes): fn_800D6784
void fn_800D6784() {
}
}

extern "C" {
// 0x800D6790 (4 bytes): fn_800D6790
void fn_800D6790() {
}
}

extern "C" {
// 0x800D6794 (116 bytes): fn_800D6794
void fn_800D6794() {
}
}

extern "C" {
// 0x800D6808 (4 bytes): fn_800D6808
void fn_800D6808() {
}
}

extern "C" {
// 0x800D680C (24 bytes): fn_800D680C
void fn_800D680C() {
}
}
