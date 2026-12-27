// Vexx (GJXP51) - types and functions that engine_audio_render_context_suite.cpp and engine_audio_containers_suite.cpp share
#ifndef GAME_ENGINE_AUDIO_CONTEXT_TYPES_HPP
#define GAME_ENGINE_AUDIO_CONTEXT_TYPES_HPP

#include "game/x_list.hpp"

typedef x_std::vector<int> IntVector;  // elements of 4 bytes
struct Item16 { int a, b, c, d; };
extern "C" const float lbl_8026E140;  // 0.0f, in the .rodata of the file that made this shared inline copy
struct Vector3 {
    float x, y, z;
    Vector3() { x = y = z = lbl_8026E140; }
};
struct VectorPair { Vector3 first, second; };
class InPlace;
inline void* operator new(unsigned int, InPlace* place) { return place; }
struct ListLink { ListLink* next; ListLink* previous; };
struct Item4 { int a; };
struct Item8 { int a, b; };
struct Item12 { int a[3]; };
// The same item with a copy constructor: the copies then go field by field.
struct CopiedItem12 {
    int a, b, c;
    CopiedItem12(const CopiedItem12& other) : a(other.a), b(other.b), c(other.c) {}
};
struct Item24 { int a[6]; };
struct Item36 { int a[9]; };
struct Item120 { int a[30]; };
// An actor in an actor chain. The destructor is the 91st virtual function; the names of the others are not needed here.
struct ChainedActorBase {
    char unknown0[32];
    struct ChainedActor* next;      // 32
    struct ChainedActor* previous;  // 36
    char unknown40[568];
    virtual void Slot0() = 0;  // the virtual table pointer is at 608
};
// Ten virtual functions of group N.
template <int N> struct SlotGroup {};
template <int N> struct ActorSlots : ActorSlots<N - 1> {
    virtual void Slot0(SlotGroup<N>*) = 0;
    virtual void Slot1(SlotGroup<N>*) = 0;
    virtual void Slot2(SlotGroup<N>*) = 0;
    virtual void Slot3(SlotGroup<N>*) = 0;
    virtual void Slot4(SlotGroup<N>*) = 0;
    virtual void Slot5(SlotGroup<N>*) = 0;
    virtual void Slot6(SlotGroup<N>*) = 0;
    virtual void Slot7(SlotGroup<N>*) = 0;
    virtual void Slot8(SlotGroup<N>*) = 0;
    virtual void Slot9(SlotGroup<N>*) = 0;
};
template <> struct ActorSlots<0> : ChainedActorBase {
    virtual void First1() = 0;
    virtual void First2() = 0;
    virtual void First3() = 0;
    virtual void First4() = 0;
    virtual void First5() = 0;
    virtual void First6() = 0;
    virtual void First7() = 0;
    virtual void First8() = 0;
    virtual void First9() = 0;
};
struct ChainedActor : ActorSlots<8> {
    virtual ~ChainedActor();
};
struct ActorChain {
    ChainedActor* first;
    ChainedActor* last;
    int count;
    ChainedActor** NextSlot(ChainedActor* actor) { return actor ? &actor->next : &first; }
    ChainedActor** PreviousSlot(ChainedActor* actor) {
        if (actor == 0)
            return &last;
        return &actor->previous;
    }
};
struct ActorChainIterator {
    ChainedActor* actor;
    ActorChain* chain;
};
// A node of the collision octree: what it holds, then its eight children.
struct OctreeBase {
    int words[8];
    OctreeBase();  // __ct__20CCollisionOctreeNodeFv
};
struct OctreeNode : OctreeBase {
    int childCount;           // 32
    OctreeNode* children[8];  // 36
    OctreeNode();  // __ct__37COneWayOctree_20CCollisionOctreeNode_Fv
    ~OctreeNode();  // __dt__37COneWayOctree_20CCollisionOctreeNode_Fv
    void DeleteChildren();  // DeleteChildren__37COneWayOctree_20CCollisionOctreeNode_Fv
    // Takes a child out of the node and gives it to the caller.
    OctreeNode* Detach(int octant) {
        OctreeNode* child = children[octant];
        if (child) {
            children[octant] = 0;
            --childCount;
        }
        return child;
    }
};
class CGameClassAllocator {
public:
    static void operator delete(void* memory);
};
extern "C" void __builtin_delete(void* memory);

struct ListPosition;
struct IntNode : ListLink { int value; };
struct ItemList {
    int words[2];
    ListLink root;       // 8
    unsigned int count;  // 16

    IntNode* newNode(const int& value) {
        IntNode* node;
        if (!x_std::x_std_allocator_function)
            node = static_cast<IntNode*>(x_std_allocate(sizeof(IntNode)));
        else
            node = static_cast<IntNode*>(x_std::x_std_allocator_function(sizeof(IntNode)));
        new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
        return node;
    }
    void link(ListLink* node, ListLink* place) {
        ListLink* previous = place->previous;
        previous->next = node;
        node->previous = previous;
        place->previous = node;
        node->next = place;
        ++count;
    }
    void unlink(ListLink* entry) {
        ListLink* next = entry->next;
        ListLink* previous = entry->previous;
        next->previous = previous;
        previous->next = next;
        --count;
        x_std::deallocate(entry);
    }
    void clear() {
        while (count != 0) {
            ListLink* entry = root.next;
            if (entry != &root)
                unlink(entry);
        }
    }
    void pushBack(const int& value) { link(newNode(value), &root); }
    ListLink* insert(ListLink* place, const int& value) {
        IntNode* node = newNode(value);
        link(node, place);
        return node;
    }
    ListPosition erase(ListPosition position);
};
struct ListPosition {
    ListLink* position;
    ListPosition(ListLink* link) : position(link) {}
};
inline ListPosition ItemList::erase(ListPosition position) {
    ListLink* place = position.position;
    ListLink* entry = place;
    if (entry != &root) {
        place = place->next;
        unlink(entry);
    }
    return ListPosition(place);
}
// The same, for the copies that keep the position in one variable.
inline ListPosition eraseLink(ItemList* self, ListLink* position) {
    ListLink* entry = position;
    if (entry != &self->root) {
        position = position->next;
        ListLink* next = entry->next;
        ListLink* previous = entry->previous;
        next->previous = previous;
        previous->next = next;
        --self->count;
        x_std::deallocate(entry);
    }
    return ListPosition(position);
}
struct ListAnchor {
    x_std::allocator alloc;
    void* next;
    void* previous;
    ListAnchor(const x_std::allocator& source) : alloc(source), next(0), previous(0) {}
};
struct ListHeader {
    int word0;
    ListAnchor anchor;   // 4
    unsigned int count;  // 16
    ListHeader(const x_std::allocator& source) : anchor(source) {
        anchor.next = &anchor.next;
        anchor.previous = &anchor.next;
        count = 0;
    }
    ListHeader* init() { return new (reinterpret_cast<InPlace*>(this)) ListHeader(anchor.alloc); }
};

// Objects with a virtual table behind their fields; one kind owns an object of the other kind.
struct RenderObject {
    char fields[52];
    virtual ~RenderObject();
    virtual int Size() const;
};
struct Object52 {
    char fields[52];
    void* table;
};
struct Object60 {
    char fields[60];
    void* table;
};
struct Owner60 {
    char fields[56];
    RenderObject* child;
    void* table;
};

// Objects that the accessors below read and write. Only the offsets, sizes and kinds of the fields are known.
struct Object1 {
    char unknown0[52];
    int field52;
    char unknown56[8];
    int field64;
    int field68;
    float field72;
    float field76;
    float field80;
    unsigned int field84;
    int field88;
    unsigned short field92;
};
struct Object2 {
    char unknown0[64];
    float field64;
    float field68;
    int field72;
    unsigned short field76;
};
struct Object3 {
    int field0;
    unsigned short field4;
    char unknown6[58];
    int field64;
    int field68;
    float field72;
    float field76;
    unsigned int field80;
};

class CPlayerObject {
public:
};

class SL_3DParms {
public:
    void Load3DParmsFromBuffer(const char* buffer);
    int values[13];
};

// INFERRED (from here to the first function): a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset
// of a field, the number of a virtual function or the position of an argument. The types come from how the code uses the values.
struct CPerformanceView;
struct Argument1_KillSimpleParticle;
struct Argument2_KillSimpleParticle;
struct Argument3_KillSimpleParticle;
struct Argument0___dt__Q220CNamedItemSearchTree5CNodeFv;
struct Argument0___ml__17safe_ptrCFv;
struct Argument0_fn_80248B94;
struct Argument0_fn_8024E4F4;
struct Argument0_fn_8024F5C4;
struct Argument1_fn_8024F5C4;
struct Argument0_get__17safe_ptrCFv;
struct ParticleOwner;
struct ParticleOwner72;

struct ParticleOwner72 {
    char unknown0[40];
    int field40;
};

struct Argument0_fn_8024E4F4 {
    char unknown0[4];
    int field4;
};

struct Argument0_fn_80248B94 {
    char unknown0[12];
    int field12;
};

struct Argument3_KillSimpleParticle {
    char unknown0[4];
    int field4;
};

struct Argument0_get__17safe_ptrCFv {
    char unknown0[8];
    int field8;
};

struct Argument1_KillSimpleParticle {
    char unknown0[8];
    int field8;
};

struct Argument0___ml__17safe_ptrCFv {
    char unknown0[8];
    int field8;
};

struct Argument2_KillSimpleParticle {
    char unknown0[244];
    int field244;
};

struct Argument1_fn_8024F5C4 {
    char unknown0[4];
    int field4;
    int field8;
    int field12;
};

struct Argument0_fn_8024F5C4 {
    char unknown0[4];
    int field4;
    int field8;
    int field12;
};

struct ParticleOwner {
    char unknown0[72];
    ParticleOwner72* field72;
    char unknown76[432];
    int field508;
};

struct CPerformanceView {
    char unknown0[124];
    int m_abortWith;  // 124
};

struct Argument0___dt__Q220CNamedItemSearchTree5CNodeFv {
    char unknown0[128];
    int field128;
    int field132;
};

extern "C" {
int Add__20CNamedItemSearchTreeFPCcRb(int, int, int);
void sym_dl__19CGameClassAllocatorPv(Argument0___dt__Q220CNamedItemSearchTree5CNodeFv*);
void __ct__20CNamedItemSearchTreeFPFPvPCv_PCcPCv(Argument0_fn_80248B94*, int, void*);
void __ct__13CAsteroidBeltFPCcPCcPCc(void*, int, int, int);
void __ct__14CCentralIslandFPCcPCcPCc(void*, int, int, int);
void __ct__7CCloudsFPCcPCcPCc(void*, int, int, int);
void __ct__7CMeteorFPCcPCcPCc(void*, int, int, int);
void __ct__12COuterIslandFPCcPCcPCc(void*, int, int, int);
void __ct__9CBackdropFPCcPCcPCc(void*, int, int, int);
void Name__34CNamedTypedItemSearchTree_6CActor_FPvPCv();
void insert__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUiUiRC11DiskRequest(x_std::vector<Item8>*, unsigned int index, unsigned int count, const Item8& value);
void sym_dt__Q220CNamedItemSearchTree5CNodeFv(Argument0___dt__Q220CNamedItemSearchTree5CNodeFv*, int);
}

#endif
