// Vexx (GJXP51) - Span Area 3: engine_audio_render_context_suite
// Range: 0x80246370 - 0x8024F6EC (37756 bytes, 294 functions)

#include "game/x_list.hpp"

typedef x_std::vector<int> IntVector;  // elements of 4 bytes
struct Item16 { int a, b, c, d; };
struct Vector3 {
    float x, y, z;
    Vector3() { x = y = z = 0.0f; }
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
    OctreeBase();  // fn_80247998
};
struct OctreeNode : OctreeBase {
    int childCount;           // 32
    OctreeNode* children[8];  // 36
    OctreeNode();  // fn_802477E8
    ~OctreeNode();  // fn_8024783C
    void DeleteChildren();  // fn_80247928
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
    void SpeedUsedToDetermineWalkingMode();
};

class SL_3DParms {
public:
    void Load3DParmsFromBuffer(const char* buffer);
    int values[13];
};

// INFERRED (from here to the first function): a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset
// of a field, the number of a virtual function or the position of an argument. The types come from how the code uses the values.
struct Argument0_CPlayerObjectSpeedUsedToDetermineWalkingMode;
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

struct Argument0_CPlayerObjectSpeedUsedToDetermineWalkingMode {
    char unknown0[124];
    int field124;
};

struct Argument0___dt__Q220CNamedItemSearchTree5CNodeFv {
    char unknown0[128];
    int field128;
    int field132;
};

extern "C" {
int Add__20CNamedItemSearchTreeFPCcRb(int, int, int);
void sym_dl__19CGameClassAllocatorPv(Argument0___dt__Q220CNamedItemSearchTree5CNodeFv*);
void fn_8012F590(Argument0_fn_80248B94*, int, void*);
void fn_801AA3C0(void*, int, int, int);
void fn_801AA428(void*, int, int, int);
void fn_801AA490(void*, int, int, int);
void fn_801AA608(void*, int, int, int);
void fn_801AA670(void*, int, int, int);
void fn_80208A08(void*, int, int, int);
void fn_80248C64();
void fn_8024DEBC(x_std::vector<Item8>*, unsigned int index, unsigned int count, const Item8& value);
void sym_dt__Q220CNamedItemSearchTree5CNodeFv(Argument0___dt__Q220CNamedItemSearchTree5CNodeFv*, int);
}



extern "C" {
// 0x80246370 (156 bytes): fn_80246370
void fn_80246370(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024640C (40 bytes): fn_8024640C
IntVector* fn_8024640C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246434 (156 bytes): fn_80246434
void fn_80246434(x_std::vector<Item8>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802464D0 (120 bytes): fn_802464D0
void fn_8022C85C(x_std::vector<Item8>* self, unsigned int count);
void fn_802464D0(x_std::vector<Item8>* self, const Item8& value) {
    if (!(self->capacity > self->last))
        fn_8022C85C(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80246548 (40 bytes): fn_80246548
IntVector* fn_80246548(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246570 (156 bytes): fn_80246570
void fn_80246570(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024660C (292 bytes): fn_8024660C
void fn_8024660C(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80246730 (40 bytes): fn_80246730
IntVector* fn_80246730(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246758 (112 bytes): fn_80246758
void fn_8024660C(x_std::vector<Item4>* self, unsigned int count);
void fn_80246758(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_8024660C(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x802467C8 (148 bytes): fn_802467C8
Item4* fn_802467C8(x_std::vector<Item4>* self, Item4* position) { return self->erase(position); }
}

extern "C" {
// 0x8024685C (16 bytes): fn_8024685C
void fn_8024685C(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024686C (912 bytes): fn_8024686C
void fn_8024686C(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x80246BFC (176 bytes): fn_80246BFC
void fn_8024686C(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value);
void fn_80246BFC(x_std::vector<Item8>* self, unsigned int count, Item8 value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        fn_8024686C(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x80246CAC (40 bytes): fn_80246CAC
IntVector* fn_80246CAC(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246CD4 (156 bytes): fn_80246CD4
void fn_80246CD4(x_std::vector<Item8>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80246D70 (912 bytes): fn_80246D70
void fn_80246D70(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x80247100 (176 bytes): fn_80247100
void fn_80246D70(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value);
void fn_80247100(x_std::vector<Item8>* self, unsigned int count, Item8 value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        fn_80246D70(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x802471B0 (40 bytes): fn_802471B0
IntVector* fn_802471B0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x802471D8 (8 bytes): __ml__17safe_ptrCFv
int __ml__17safe_ptrCFv(Argument0___ml__17safe_ptrCFv* argument0) {
    return argument0->field8;
}
}

extern "C" {
// 0x802471E0 (52 bytes): fn_802471E0
extern void* lbl_802AF7D8[];
void fn_802471E0(Object52* self, int flags) {
    self->table = lbl_802AF7D8;
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80247214 (68 bytes): fn_80247214
void fn_80247214(x_std::vector<Item36>* self) { self->clear(); }
}

extern "C" {
// 0x80247258 (400 bytes): fn_80247258
void fn_80247258(x_std::vector<Item36>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x802473E8 (40 bytes): fn_802473E8
IntVector* fn_802473E8(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247410 (108 bytes): fn_80247410
void fn_80247214(x_std::vector<Item36>* self);
void fn_80247410(x_std::vector<Item36>* self, int flags) {
    fn_80247214(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024747C (212 bytes): fn_8024747C
void fn_80247258(x_std::vector<Item36>* self, unsigned int count);
void fn_8024747C(x_std::vector<Item36>* self, const Item36& value) {
    if (!(self->capacity > self->last))
        fn_80247258(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80247550 (156 bytes): fn_80247550
void fn_80247550(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802475EC (112 bytes): fn_802475EC
void fn_80221E9C(x_std::vector<Item4>* self, unsigned int count);
void fn_802475EC(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_80221E9C(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024765C (40 bytes): fn_8024765C
IntVector* fn_8024765C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247684 (16 bytes): fn_80247684
void fn_80247684(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80247694 (148 bytes): fn_80247694
Item4* fn_80247694(x_std::vector<Item4>* self, Item4* position) { return self->erase(position); }
}

extern "C" {
// 0x80247728 (4 bytes): fn_80247728
void fn_80247728() {
}
}

extern "C" {
// 0x8024772C (40 bytes): fn_8024772C
struct LocalRecord { int words[8]; };
void fn_80247754(LocalRecord* record);
int fn_8024772C() {
    LocalRecord record;
    fn_80247754(&record);
    return 4;
}
}

extern "C" {
// 0x80247754 (4 bytes): fn_80247754
void fn_80247754(LocalRecord* record) {
}
}

extern "C" {
// 0x80247758 (112 bytes): fn_80247758
void fn_802216DC(x_std::vector<Item4>* self, unsigned int count);
void fn_80247758(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_802216DC(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x802477C8 (32 bytes): fn_802477C8
void fn_802477C8(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x802477E8 (84 bytes): fn_802477E8
}
OctreeNode::OctreeNode() {
    childCount = 0;
    for (int i = 0; i < 8; ++i)
        children[i] = 0;
}
extern "C" {
}

extern "C" {
// 0x8024783C (124 bytes): fn_8024783C
}
OctreeNode::~OctreeNode() {
    for (int i = 0; i < 8; ++i)
        delete Detach(i);
}
extern "C" {
}

extern "C" {
// 0x802478B8 (112 bytes): fn_802478B8
void fn_802478B8(OctreeNode* self, int octant, OctreeNode* child) {
    delete self->Detach(octant);
    self->children[octant] = child;
    ++self->childCount;
}
}

extern "C" {
// 0x80247928 (112 bytes): fn_80247928
}
void OctreeNode::DeleteChildren() {
    for (int i = 0; i < 8; ++i) {
        if (children[i]) {
            children[i]->DeleteChildren();
            if (children[i]) {
                children[i] = 0;
                --childCount;
            }
        }
    }
}
extern "C" {
}

extern "C" {
// 0x80247998 (44 bytes): fn_80247998
VectorPair* fn_80247998(VectorPair* self) { return new (reinterpret_cast<InPlace*>(self)) VectorPair; }
}

extern "C" {
// 0x802479C4 (68 bytes): fn_802479C4
void fn_80122740(void* self, int argument);
void fn_802479C4(void* self, int flags) {
    fn_80122740(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80247A08 (68 bytes): fn_80247A08
void fn_80247A08(void* self, int flags) {
    fn_80122740(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80247A4C (52 bytes): fn_80247A4C
int* fn_80247A4C(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x80247A80 (156 bytes): fn_80247A80
void fn_80247A80(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80247B1C (292 bytes): fn_80247B1C
void fn_80247B1C(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80247C40 (112 bytes): fn_80247C40
void fn_80247B1C(x_std::vector<Item4>* self, unsigned int count);
void fn_80247C40(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_80247B1C(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80247CB0 (40 bytes): fn_80247CB0
IntVector* fn_80247CB0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247CD8 (16 bytes): fn_80247CD8
void fn_80247CD8(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80247CE8 (68 bytes): fn_80247CE8
void fn_80247CE8(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x80247D2C (148 bytes): fn_80247D2C
void fn_80247D2C(x_std::vector<char>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80247DC0 (320 bytes): fn_80247DC0
void fn_80247DC0(x_std::vector<Item12>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80247F00 (288 bytes): fn_80247F00
void fn_80247F00(x_std::vector<char>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80248020 (772 bytes): fn_80248020
void fn_80248020(x_std::vector<char>* self, unsigned int index, unsigned int count, const char& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x80248324 (152 bytes): fn_80248324
void fn_80248020(x_std::vector<char>* self, unsigned int index, unsigned int count, const char& value);
void fn_80248324(x_std::vector<char>* self, unsigned int count, char value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        fn_80248020(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x802483BC (140 bytes): fn_802483BC
void fn_80247DC0(x_std::vector<Item12>* self, unsigned int count);
void fn_802483BC(x_std::vector<Item12>* self, const Item12& value) {
    if (!(self->capacity > self->last))
        fn_80247DC0(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80248448 (40 bytes): fn_80248448
IntVector* fn_80248448(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248470 (108 bytes): fn_80248470
void fn_80247CE8(x_std::vector<Item12>* self);
void fn_80248470(x_std::vector<Item12>* self, int flags) {
    fn_80247CE8(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802484DC (40 bytes): fn_802484DC
IntVector* fn_802484DC(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248504 (48 bytes): fn_80248504
void fn_80248504(x_std::vector<char>* self) { self->clear(); }
}

extern "C" {
// 0x80248534 (52 bytes): fn_80248534
Item12* fn_80248534(Item12* first, Item12* last, const int& value) {
    for (; first != last; ++first) {
        if (first->a[0] == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x80248568 (52 bytes): fn_80248568
Item12* fn_80248568(Item12* first, Item12* last, const int& value) {
    for (; first != last; ++first) {
        if (first->a[0] == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x8024859C (1056 bytes): fn_8024859C
void fn_8024859C(x_std::vector<Item16>* self, unsigned int index, unsigned int count, const Item16& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x802489BC (124 bytes): fn_802489BC
void fn_0x80222D50(x_std::vector<Item16>* self);
void fn_8024859C(x_std::vector<Item16>* self, unsigned int index, unsigned int count, const Item16& value);
void fn_802489BC(x_std::vector<Item16>* self, unsigned int count, const Item16& value) {
    unsigned int length = self->size();
    if (count == 0)
        fn_0x80222D50(self);
    else if (count > length)
        fn_8024859C(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x80248A38 (40 bytes): fn_80248A38
IntVector* fn_80248A38(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248A60 (72 bytes): fn_80248A60
struct Range16 {
    int word0, word4;
    unsigned int key;  // 8
    int word12;
};
Range16* fn_80248A60(Range16* first, Range16* last, const Range16& value) {
    int count = last - first;
    while (count != 0) {
        int half = static_cast<unsigned int>(count) >> 1;
        Range16* middle = first + half;
        if (middle->key < value.key) {
            first = middle + 1;
            int rest = count - 1;
            count = rest - half;
        } else
            count = half;
    }
    return first;
}
}

extern "C" {
// 0x80248AA8 (32 bytes): fn_80248AA8
void* Find__20CNamedItemSearchTreeFPCc(void* self, const char* name);
void* fn_80248AA8(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248AC8 (32 bytes): fn_80248AC8
void* fn_80248AC8(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248AE8 (172 bytes): fn_80248AE8
ActorChainIterator fn_80248AE8(ActorChain* self, ActorChainIterator it, int destroy) {
    ChainedActor* actor = it.actor;
    if (actor) {
        ChainedActor* next = actor->next;
        ChainedActor* previous = actor->previous;
        ChainedActor** back = self->PreviousSlot(next);
        *self->NextSlot(previous) = next;
        *back = previous;
        if (destroy)
            delete actor;
        --self->count;
        it.actor = next;
    }
    return it;
}
}

extern "C" {
// 0x80248B94 (68 bytes): fn_80248B94
int fn_80248B94(Argument0_fn_80248B94* argument0, int argument1) {
    fn_8012F590(argument0, reinterpret_cast<int>(fn_80248C64), &argument0->field12);
    argument0->field12 = argument1;
    return reinterpret_cast<int>(argument0);
}
}

extern "C" {
// 0x80248BD8 (32 bytes): fn_80248BD8
void* fn_80248BD8(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248BF8 (32 bytes): Add_pointer__20CNamedItemSearchTreeFPCcRb
int Add_pointer__20CNamedItemSearchTreeFPCcRb(int argument0, int argument1, int argument2) {
    return Add__20CNamedItemSearchTreeFPCcRb(argument0, argument1, argument2);
}
}

extern "C" {
// 0x80248C18 (76 bytes): fn_80248C18
ChainedActor* fn_80248C18(ActorChain* self) {
    ActorChain* none = 0;
    ChainedActor* actor = self->last;
    ChainedActor* previous = *(actor ? &actor->previous : &none->last);
    if (previous == 0) {
        self->last = previous;
        self->first = previous;
    } else {
        self->last = previous;
        previous->next = 0;
    }
    --self->count;
    return actor;
}
}

extern "C" {
// 0x80248C64 (40 bytes): fn_80248C64
void fn_80248C64(void* argument, void (*const* function)(void*)) { (*function)(argument); }
}

extern "C" {
// 0x80248C8C (156 bytes): fn_80248C8C
void fn_80248C8C(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80248D28 (292 bytes): fn_80248D28
void fn_80248D28(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80248E4C (40 bytes): fn_80248E4C
IntVector* fn_80248E4C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248E74 (16 bytes): fn_80248E74
void fn_80248E74(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80248E84 (112 bytes): fn_80248E84
void fn_80248D28(x_std::vector<Item4>* self, unsigned int count);
void fn_80248E84(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_80248D28(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80248EF4 (56 bytes): fn_80248EF4
void fn_80248EF4(x_std::vector<Item16>* self) { self->clear(); }
}

extern "C" {
// 0x80248F2C (316 bytes): fn_80248F2C
void fn_80248F2C(x_std::vector<Item16>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80249068 (136 bytes): fn_80249068
void fn_80248F2C(x_std::vector<Item16>* self, unsigned int count);
void fn_80249068(x_std::vector<Item16>* self, const Item16& value) {
    if (!(self->capacity > self->last))
        fn_80248F2C(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x802490F0 (40 bytes): fn_802490F0
IntVector* fn_802490F0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80249118 (108 bytes): fn_80249118
void fn_80248EF4(x_std::vector<Item16>* self);
void fn_80249118(x_std::vector<Item16>* self, int flags) {
    fn_80248EF4(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x80249184 (8 bytes): CPlayerObject::SpeedUsedToDetermineWalkingMode
extern "C" {
int sym_CPlayerObject_SpeedUsedToDetermineWalkingMode(Argument0_CPlayerObjectSpeedUsedToDetermineWalkingMode* argument0) {
    return argument0->field124;
}
}

extern "C" {
// 0x8024918C (12 bytes): fn_8024918C
ListPosition fn_8024918C(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x80249198 (56 bytes): fn_80249198
ListHeader* fn_80249198(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x802491D0 (148 bytes): fn_802491D0
void fn_802491D0(ItemList* self) { self->clear(); }
}

extern "C" {
// 0x80249264 (208 bytes): fn_80249264
void fn_80249264(x_std::list<Item120>* self, const Item120& value) {
    self->push_back(value);
}
}

extern "C" {
// 0x80249334 (2976 bytes): fn_80249334
void fn_80249334() {
}
}

extern "C" {
// 0x80249ED4 (68 bytes): KillSimpleParticle
void KillSimpleParticle(ParticleOwner* self, Argument1_KillSimpleParticle* argument1, Argument2_KillSimpleParticle* argument2, Argument3_KillSimpleParticle* argument3) {
    argument1->field8 = argument1->field8 & -1073741825;
    argument2->field244 = argument2->field244 - 1;
    self->field72->field40 = self->field72->field40 - 1;
    self->field508 = self->field508 - 1;
    argument3->field4 = argument3->field4 - 1;
}
}

extern "C" {
// 0x80249F18 (1452 bytes): fn_80249F18
void fn_80249F18() {
}
}

extern "C" {
// 0x8024A4C4 (2104 bytes): fn_8024A4C4
void fn_8024A4C4() {
}
}

extern "C" {
// 0x8024ACFC (4 bytes): fn_8024ACFC
void fn_8024ACFC() {
}
}

extern "C" {
// 0x8024AD00 (168 bytes): fn_8024AD00
void fn_8024AD00(ItemList* self, int flags) {
    self->clear();
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024ADA8 (16 bytes): fn_8024ADA8
ListPosition fn_8024ADA8(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024ADB8 (12 bytes): fn_8024ADB8
ListPosition fn_8024ADB8(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024ADC4 (156 bytes): fn_8024ADC4
ListPosition fn_8024ADC4(ItemList* self, ListPosition position, const int& value) { return self->insert(position.position, value); }
}

extern "C" {
// 0x8024AE60 (140 bytes): fn_8024AE60
ListPosition fn_8024AE60(ItemList* self, ListPosition position) { return eraseLink(self, position.position); }
}

extern "C" {
// 0x8024AEEC (16 bytes): fn_8024AEEC
ListPosition fn_8024AEEC(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024AEFC (12 bytes): fn_8024AEFC
ListPosition fn_8024AEFC(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024AF08 (56 bytes): fn_8024AF08
ListHeader* fn_8024AF08(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x8024AF40 (144 bytes): fn_8024AF40
void fn_8024AF40(ItemList* self, const int& value) { self->pushBack(value); }
}

extern "C" {
// 0x8024AFD0 (100 bytes): __dt__Q220CNamedItemSearchTree5CNodeFv
void sym_dt__Q220CNamedItemSearchTree5CNodeFv(Argument0___dt__Q220CNamedItemSearchTree5CNodeFv* argument0, int argument1) {
    if (argument0->field128 != 0) {
        sym_dt__Q220CNamedItemSearchTree5CNodeFv(reinterpret_cast<Argument0___dt__Q220CNamedItemSearchTree5CNodeFv*>(argument0->field128), 3);
    }
    if (argument0->field132 != 0) {
        sym_dt__Q220CNamedItemSearchTree5CNodeFv(reinterpret_cast<Argument0___dt__Q220CNamedItemSearchTree5CNodeFv*>(argument0->field132), 3);
    }
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}
}

extern "C" {
// 0x8024B034 (68 bytes): fn_8024B034
void fn_8024B034(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024B078 (984 bytes): fn_8024B078
void fn_8024B078(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024B450 (136 bytes): fn_8024B450
void fn_8024B034(x_std::vector<Item12>* self);
void fn_8024B078(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value);
void fn_8024B450(x_std::vector<Item12>* self, unsigned int count, const Item12& value) {
    unsigned int length = self->size();
    if (count == 0)
        fn_8024B034(self);
    else if (count > length)
        fn_8024B078(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x8024B4D8 (40 bytes): fn_8024B4D8
IntVector* fn_8024B4D8(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024B500 (108 bytes): fn_8024B500
void fn_8024B500(x_std::vector<Item12>* self, int flags) {
    fn_8024B034(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024B56C (156 bytes): fn_8024B56C
void fn_8024B56C(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024B608 (292 bytes): fn_8024B608
void fn_8024B608(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024B72C (40 bytes): fn_8024B72C
IntVector* fn_8024B72C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024B754 (16 bytes): fn_8024B754
void fn_8024B754(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024B764 (112 bytes): fn_8024B764
void fn_8024B608(x_std::vector<Item4>* self, unsigned int count);
void fn_8024B764(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_8024B608(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024B7D4 (68 bytes): fn_8024B7D4
void fn_8024B7D4(void* self, int flags) {
    fn_80122740(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024B818 (160 bytes): fn_8024B818
}
struct BitmapFormat {
    int word0, word4;
    int bitsPerPixel;    // 8
    int bitsPerColor;    // 12: of the palette. INFERRED
    int words[9];
};
extern "C" const BitmapFormat lbl_80270420[];
class x_bitmap {
public:
    void SetupBitmap(int format, int width, int height, int physicalWidth, int physicalHeight, int owned, int size, void* data, int paletteOwned,
                     int paletteSize, void* palette, int colors, int levels);
};
extern "C" {
void fn_8024B818(x_bitmap* self, int format, int width, int height, int owned, void* data, void* palette, int colors, int levels) {
    self->SetupBitmap(format, width, height, width, height, owned, lbl_80270420[format].bitsPerPixel * width * height / 8, data, owned,
                      lbl_80270420[format].bitsPerColor * colors / 8, palette, colors, levels);
}
}

extern "C" {
// 0x8024B8B8 (316 bytes): fn_8024B8B8
void fn_8024B8B8(x_std::vector<Item16>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024B9F4 (56 bytes): fn_8024B9F4
void fn_8024B9F4(x_std::vector<Item16>* self) { self->clear(); }
}

extern "C" {
// 0x8024BA2C (136 bytes): fn_8024BA2C
void fn_8024B8B8(x_std::vector<Item16>* self, unsigned int count);
void fn_8024BA2C(x_std::vector<Item16>* self, const Item16& value) {
    if (!(self->capacity > self->last))
        fn_8024B8B8(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024BAB4 (108 bytes): fn_8024BAB4
void fn_8024B9F4(x_std::vector<Item16>* self);
void fn_8024BAB4(x_std::vector<Item16>* self, int flags) {
    fn_8024B9F4(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024BB20 (40 bytes): fn_8024BB20
IntVector* fn_8024BB20(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024BB48 (16 bytes): fn_8024BB48
void fn_8024BB48(x_std::vector<Item16>* self) { self->pop_back(); }
}

extern "C" {
// 0x8024BB58 (4 bytes): fn_8024BB58
void fn_8024BB58() {
}
}

extern "C" {
// 0x8024BB5C (840 bytes): fn_8024BB5C
void fn_8024BB5C(x_std::vector<Item4>* self, unsigned int index, unsigned int count, const Item4& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024BEA4 (16 bytes): fn_8024BEA4
void fn_8024BEA4(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024BEB4 (80 bytes): fn_8024BEB4
void fn_8024BB5C(x_std::vector<Item4>* self, unsigned int index, unsigned int count, const Item4& value);
Item4* fn_8024BEB4(x_std::vector<Item4>* self, Item4* position, const Item4& value) {
    unsigned int index = static_cast<unsigned int>(position - self->first);
    fn_8024BB5C(self, index, 1, value);
    return self->begin() + index;
}
}

extern "C" {
// 0x8024BF04 (148 bytes): fn_8024BF04
Item4* fn_8024BF04(x_std::vector<Item4>* self, Item4* position) { return self->erase(position); }
}

extern "C" {
// 0x8024BF98 (112 bytes): fn_8024BF98
void fn_0x802215B8(x_std::vector<Item4>* self, unsigned int count);
void fn_8024BF98(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_0x802215B8(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024C008 (68 bytes): fn_8024C008
void fn_8024C008(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024C04C (320 bytes): fn_8024C04C
void fn_8024C04C(x_std::vector<Item12>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024C18C (68 bytes): fn_8024C18C
void fn_8024C18C(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024C1D0 (320 bytes): fn_8024C1D0
void fn_8024C1D0(x_std::vector<Item12>* self, unsigned int count) {
    reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->reserve(count);
}
}

extern "C" {
// 0x8024C310 (300 bytes): fn_8024C310
void fn_8024C310(x_std::vector<Item8>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024C43C (120 bytes): fn_8024C43C
void fn_8024C310(x_std::vector<Item8>* self, unsigned int count);
void fn_8024C43C(x_std::vector<Item8>* self, const Item8& value) {
    if (!(self->capacity > self->last))
        fn_8024C310(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024C4B4 (16 bytes): fn_8024C4B4
int fn_8024C4B4(const ItemList* self) { return self->count == 0; }
}

extern "C" {
// 0x8024C4C4 (148 bytes): fn_8024C4C4
void fn_8024C4C4(ItemList* self) { self->clear(); }
}

extern "C" {
// 0x8024C558 (168 bytes): fn_8024C558
void fn_8024C558(ItemList* self, int flags) {
    self->clear();
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024C600 (16 bytes): fn_8024C600
ListPosition fn_8024C600(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024C610 (12 bytes): fn_8024C610
ListPosition fn_8024C610(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024C61C (56 bytes): fn_8024C61C
ListHeader* fn_8024C61C(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x8024C654 (144 bytes): fn_8024C654
void fn_8024C654(ItemList* self, const int& value) { self->pushBack(value); }
}

extern "C" {
// 0x8024C6E4 (140 bytes): fn_8024C6E4
ListPosition fn_8024C6E4(ItemList* self, ListPosition position) { return eraseLink(self, position.position); }
}

extern "C" {
// 0x8024C770 (8 bytes): fn_8024C770
unsigned int fn_8024C770(const ItemList* self) { return self->count; }
}

extern "C" {
// 0x8024C778 (984 bytes): fn_8024C778
void fn_8024C778(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value) {
    reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->insert(index, count, reinterpret_cast<const CopiedItem12&>(value));
}
}

extern "C" {
// 0x8024CB50 (180 bytes): fn_8024CB50
Item12* fn_8024CB50(x_std::vector<Item12>* self, Item12* position) { return reinterpret_cast<Item12*>(reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->erase(reinterpret_cast<CopiedItem12*>(position))); }
}

extern "C" {
// 0x8024CC04 (108 bytes): fn_8024CC04
void fn_8024C18C(x_std::vector<Item12>* self);
void fn_8024CC04(x_std::vector<Item12>* self, int flags) {
    fn_8024C18C(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024CC70 (140 bytes): fn_8024CC70
void fn_8024C1D0(x_std::vector<Item12>* self, unsigned int count);
void fn_8024CC70(x_std::vector<Item12>* self, const Item12& value) {
    if (!(self->capacity > self->last))
        fn_8024C1D0(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024CCFC (92 bytes): fn_8024CCFC
void fn_8024C778(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value);
Item12* fn_8024CCFC(x_std::vector<Item12>* self, Item12* position, const Item12& value) {
    unsigned int index = static_cast<unsigned int>(position - self->first);
    fn_8024C778(self, index, 1, value);
    return self->begin() + index;
}
}

// 0x8024CD58 (288 bytes): SL_3DParms::Load3DParmsFromBuffer
extern "C" void* x_memcpy_pointer(void*, const void*, int);
void SL_3DParms::Load3DParmsFromBuffer(const char* buffer) {
    x_memcpy_pointer(&values[0], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[1], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[2], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[3], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[4], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[5], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[6], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[7], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[8], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[9], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[10], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[11], buffer, 4);
    buffer += 4;
    x_memcpy_pointer(&values[12], buffer, 4);
    buffer += 4;
}

extern "C" {
// 0x8024CE78 (52 bytes): fn_8024CE78
extern void* lbl_802B1EB0[];
void fn_8024CE78(Object52* self, int flags) {
    self->table = lbl_802B1EB0;
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024CEAC (8 bytes): fn_8024CEAC
int fn_8024CEAC() { return 52; }
}

extern "C" {
// 0x8024CEB4 (120 bytes): fn_8024CEB4
extern void* lbl_802B1D50[];
void fn_8024CEB4(Owner60* self, int flags) {
    self->table = lbl_802B1D50;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024CF2C (8 bytes): fn_8024CF2C
int fn_8024CF2C() { return 52; }
}

extern "C" {
// 0x8024CF34 (8 bytes): fn_8024CF34
int fn_8024CF34(const Object1* self) { return self->field52; }
}

extern "C" {
// 0x8024CF3C (8 bytes): fn_8024CF3C
void fn_8024CF3C(Object1* self, int value) { self->field52 = value; }
}

extern "C" {
// 0x8024CF44 (8 bytes): fn_8024CF44
int fn_8024CF44() { return 0; }
}

extern "C" {
// 0x8024CF4C (4 bytes): fn_8024CF4C
void fn_8024CF4C() {
}
}

extern "C" {
// 0x8024CF50 (8 bytes): fn_8024CF50
int fn_8024CF50() { return 0; }
}

extern "C" {
// 0x8024CF58 (4 bytes): fn_8024CF58
void fn_8024CF58() {
}
}

extern "C" {
// 0x8024CF5C (8 bytes): fn_8024CF5C
int fn_8024CF5C() { return 0; }
}

extern "C" {
// 0x8024CF64 (4 bytes): fn_8024CF64
void fn_8024CF64() {
}
}

extern "C" {
// 0x8024CF68 (12 bytes): fn_8024CF68
float fn_8024CF68() { return 0.0f; }
}

extern "C" {
// 0x8024CF74 (4 bytes): fn_8024CF74
void fn_8024CF74() {
}
}

extern "C" {
// 0x8024CF78 (12 bytes): fn_8024CF78
float fn_8024CF78() { return 0.0f; }
}

extern "C" {
// 0x8024CF84 (4 bytes): fn_8024CF84
void fn_8024CF84() {
}
}

extern "C" {
// 0x8024CF88 (12 bytes): fn_8024CF88
float fn_8024CF88() { return 0.0f; }
}

extern "C" {
// 0x8024CF94 (4 bytes): fn_8024CF94
void fn_8024CF94() {
}
}

extern "C" {
// 0x8024CF98 (12 bytes): fn_8024CF98
float fn_8024CF98() { return 0.0f; }
}

extern "C" {
// 0x8024CFA4 (4 bytes): fn_8024CFA4
void fn_8024CFA4() {
}
}

extern "C" {
// 0x8024CFA8 (8 bytes): fn_8024CFA8
int fn_8024CFA8() { return 1; }
}

extern "C" {
// 0x8024CFB0 (4 bytes): fn_8024CFB0
void fn_8024CFB0() {
}
}

extern "C" {
// 0x8024CFB4 (12 bytes): fn_8024CFB4
float fn_8024CFB4() { return 0.0f; }
}

extern "C" {
// 0x8024CFC0 (4 bytes): fn_8024CFC0
void fn_8024CFC0() {
}
}

extern "C" {
// 0x8024CFC4 (12 bytes): fn_8024CFC4
float fn_8024CFC4() { return 0.0f; }
}

extern "C" {
// 0x8024CFD0 (4 bytes): fn_8024CFD0
void fn_8024CFD0() {
}
}

extern "C" {
// 0x8024CFD4 (12 bytes): fn_8024CFD4
float fn_8024CFD4() { return 1.0f; }
}

extern "C" {
// 0x8024CFE0 (4 bytes): fn_8024CFE0
void fn_8024CFE0() {
}
}

extern "C" {
// 0x8024CFE4 (12 bytes): fn_8024CFE4
float fn_8024CFE4() { return 0.0f; }
}

extern "C" {
// 0x8024CFF0 (4 bytes): fn_8024CFF0
void fn_8024CFF0() {
}
}

extern "C" {
// 0x8024CFF4 (12 bytes): fn_8024CFF4
float fn_8024CFF4() { return 0.0f; }
}

extern "C" {
// 0x8024D000 (4 bytes): fn_8024D000
void fn_8024D000() {
}
}

extern "C" {
// 0x8024D004 (8 bytes): fn_8024D004
int fn_8024D004() { return 0; }
}

extern "C" {
// 0x8024D00C (4 bytes): fn_8024D00C
void fn_8024D00C() {
}
}

extern "C" {
// 0x8024D010 (8 bytes): fn_8024D010
int fn_8024D010() { return 0; }
}

extern "C" {
// 0x8024D018 (8 bytes): fn_8024D018
int fn_8024D018() { return 0; }
}

extern "C" {
// 0x8024D020 (4 bytes): fn_8024D020
void fn_8024D020() {
}
}

extern "C" {
// 0x8024D024 (8 bytes): fn_8024D024
int fn_8024D024() { return 0; }
}

extern "C" {
// 0x8024D02C (4 bytes): fn_8024D02C
void fn_8024D02C() {
}
}

extern "C" {
// 0x8024D030 (8 bytes): fn_8024D030
int fn_8024D030() { return 0; }
}

extern "C" {
// 0x8024D038 (4 bytes): fn_8024D038
void fn_8024D038() {
}
}

extern "C" {
// 0x8024D03C (8 bytes): fn_8024D03C
int fn_8024D03C() { return 0; }
}

extern "C" {
// 0x8024D044 (4 bytes): fn_8024D044
void fn_8024D044() {
}
}

extern "C" {
// 0x8024D048 (8 bytes): fn_8024D048
int fn_8024D048() { return 0; }
}

extern "C" {
// 0x8024D050 (120 bytes): fn_8024D050
void fn_8024D050(Owner60* self, int flags) {
    self->table = lbl_802B1D50;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D0C8 (76 bytes): fn_8024D0C8
int fn_8024D0C8(const Owner60* self) {
    int size;
    if (!self->child)
        size = 76;
    else
        size = self->child->Size() + 76;
    return size;
}
}

extern "C" {
// 0x8024D114 (8 bytes): fn_8024D114
int fn_8024D114(const Object1* self) { return self->field64; }
}

extern "C" {
// 0x8024D11C (8 bytes): fn_8024D11C
void fn_8024D11C(Object1* self, int value) { self->field64 = value; }
}

extern "C" {
// 0x8024D124 (8 bytes): fn_8024D124
int fn_8024D124(const Object1* self) { return self->field68; }
}

extern "C" {
// 0x8024D12C (8 bytes): fn_8024D12C
void fn_8024D12C(Object1* self, int value) { self->field68 = value; }
}

extern "C" {
// 0x8024D134 (8 bytes): fn_8024D134
float fn_8024D134(const Object1* self) { return self->field72; }
}

extern "C" {
// 0x8024D13C (8 bytes): fn_8024D13C
void fn_8024D13C(Object1* self, float value) { self->field72 = value; }
}

extern "C" {
// 0x8024D144 (8 bytes): fn_8024D144
float fn_8024D144(const Object1* self) { return self->field76; }
}

extern "C" {
// 0x8024D14C (8 bytes): fn_8024D14C
float fn_8024D14C(const Object1* self) { return self->field80; }
}

extern "C" {
// 0x8024D154 (8 bytes): fn_8024D154
unsigned int fn_8024D154(const Object1* self) { return self->field84 & 0xFF; }
}

extern "C" {
// 0x8024D15C (8 bytes): fn_8024D15C
unsigned int fn_8024D15C(const Object1* self) { return self->field84; }
}

extern "C" {
// 0x8024D164 (24 bytes): fn_8024D164
void fn_8024D164(Object1* self, unsigned int value) { self->field84 = (self->field84 & ~0xFF) | (value & 0xFF); }
}

extern "C" {
// 0x8024D17C (8 bytes): fn_8024D17C
unsigned int fn_8024D17C(const Object1* self) { return (self->field84 >> 8) & 0xFF; }
}

extern "C" {
// 0x8024D184 (24 bytes): fn_8024D184
void fn_8024D184(Object1* self, unsigned int value) { self->field84 = (self->field84 & ~0xFF00) | ((value & 0xFF) << 8); }
}

extern "C" {
// 0x8024D19C (8 bytes): fn_8024D19C
int fn_8024D19C(const Object1* self) { return self->field88; }
}

extern "C" {
// 0x8024D1A4 (8 bytes): fn_8024D1A4
void fn_8024D1A4(Object1* self, int value) { self->field88 = value; }
}

extern "C" {
// 0x8024D1AC (8 bytes): fn_8024D1AC
unsigned short fn_8024D1AC(const Object1* self) { return self->field92; }
}

extern "C" {
// 0x8024D1B4 (8 bytes): fn_8024D1B4
void fn_8024D1B4(Object1* self, unsigned short value) { self->field92 = value; }
}

extern "C" {
// 0x8024D1BC (120 bytes): fn_8024D1BC
void fn_8024D1BC(Owner60* self, int flags) {
    self->table = lbl_802B1D50;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D234 (76 bytes): fn_8024D234
int fn_8024D234(const Owner60* self) {
    int size;
    if (!self->child)
        size = 60;
    else
        size = self->child->Size() + 60;
    return size;
}
}

extern "C" {
// 0x8024D280 (8 bytes): fn_8024D280
float fn_8024D280(const Object2* self) { return self->field64; }
}

extern "C" {
// 0x8024D288 (8 bytes): fn_8024D288
float fn_8024D288(const Object2* self) { return self->field68; }
}

extern "C" {
// 0x8024D290 (8 bytes): fn_8024D290
int fn_8024D290(const Object2* self) { return self->field72; }
}

extern "C" {
// 0x8024D298 (8 bytes): fn_8024D298
void fn_8024D298(Object2* self, int value) { self->field72 = value; }
}

extern "C" {
// 0x8024D2A0 (8 bytes): fn_8024D2A0
unsigned short fn_8024D2A0(const Object2* self) { return self->field76; }
}

extern "C" {
// 0x8024D2A8 (8 bytes): fn_8024D2A8
void fn_8024D2A8(Object2* self, unsigned short value) { self->field76 = value; }
}

extern "C" {
// 0x8024D2B0 (120 bytes): fn_8024D2B0
void fn_8024D2B0(Owner60* self, int flags) {
    self->table = lbl_802B1D50;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D328 (8 bytes): fn_8024D328
int fn_8024D328() { return 64; }
}

extern "C" {
// 0x8024D330 (120 bytes): fn_8024D330
void fn_8024D330(Owner60* self, int flags) {
    self->table = lbl_802B1D50;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D3A8 (8 bytes): fn_8024D3A8
int fn_8024D3A8() { return 72; }
}

extern "C" {
// 0x8024D3B0 (8 bytes): fn_8024D3B0
int fn_8024D3B0(const Object3* self) { return self->field64; }
}

extern "C" {
// 0x8024D3B8 (8 bytes): fn_8024D3B8
int fn_8024D3B8(const Object3* self) { return self->field68; }
}

extern "C" {
// 0x8024D3C0 (8 bytes): fn_8024D3C0
float fn_8024D3C0(const Object3* self) { return self->field72; }
}

extern "C" {
// 0x8024D3C8 (8 bytes): fn_8024D3C8
float fn_8024D3C8(const Object3* self) { return self->field76; }
}

extern "C" {
// 0x8024D3D0 (8 bytes): fn_8024D3D0
void fn_8024D3D0(Object3* self, int value) { self->field64 = value; }
}

extern "C" {
// 0x8024D3D8 (8 bytes): fn_8024D3D8
void fn_8024D3D8(Object3* self, int value) { self->field68 = value; }
}

extern "C" {
// 0x8024D3E0 (8 bytes): fn_8024D3E0
void fn_8024D3E0(Object3* self, float value) { self->field72 = value; }
}

extern "C" {
// 0x8024D3E8 (8 bytes): fn_8024D3E8
void fn_8024D3E8(Object3* self, float value) { self->field76 = value; }
}

extern "C" {
// 0x8024D3F0 (8 bytes): fn_8024D3F0
unsigned int fn_8024D3F0(const Object3* self) { return self->field80 & 0xFF; }
}

extern "C" {
// 0x8024D3F8 (8 bytes): fn_8024D3F8
unsigned int fn_8024D3F8(const Object3* self) { return self->field80; }
}

extern "C" {
// 0x8024D400 (24 bytes): fn_8024D400
void fn_8024D400(Object3* self, unsigned int value) { self->field80 = (self->field80 & ~0xFF) | (value & 0xFF); }
}

extern "C" {
// 0x8024D418 (8 bytes): fn_8024D418
unsigned int fn_8024D418(const Object3* self) { return (self->field80 >> 8) & 0xFF; }
}

extern "C" {
// 0x8024D420 (24 bytes): fn_8024D420
void fn_8024D420(Object3* self, unsigned int value) { self->field80 = (self->field80 & ~0xFF00) | ((value & 0xFF) << 8); }
}

extern "C" {
// 0x8024D438 (52 bytes): fn_8024D438
extern void* lbl_802B17B0[];
void fn_8024D438(Object60* self, int flags) {
    self->table = lbl_802B17B0;
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024D46C (8 bytes): fn_8024D46C
int fn_8024D46C() { return 60; }
}

extern "C" {
// 0x8024D474 (56 bytes): fn_8024D474
void fn_8024D474(x_std::vector<Item8>* self) { self->clear(); }
}

extern "C" {
// 0x8024D4AC (68 bytes): fn_8024D4AC
void fn_8024D4AC(x_std::vector<Item24>* self) { self->clear(); }
}

extern "C" {
// 0x8024D4F0 (156 bytes): fn_8024D4F0
void fn_8024D4F0(x_std::vector<Item8>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024D58C (1212 bytes): fn_8024D58C
void fn_8024D58C(x_std::vector<Item24>* self, unsigned int index, unsigned int count, const Item24& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024DA48 (136 bytes): fn_8024DA48
void fn_8024D4AC(x_std::vector<Item24>* self);
void fn_8024D58C(x_std::vector<Item24>* self, unsigned int index, unsigned int count, const Item24& value);
void fn_8024DA48(x_std::vector<Item24>* self, unsigned int count, const Item24& value) {
    unsigned int length = self->size();
    if (count == 0)
        fn_8024D4AC(self);
    else if (count > length)
        fn_8024D58C(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x8024DAD0 (840 bytes): fn_8024DAD0
void fn_8024DAD0(x_std::vector<Item4>* self, unsigned int index, unsigned int count, const Item4& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024DE18 (164 bytes): fn_8024DE18
void fn_8024DE18(x_std::vector<Item4>* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        fn_8024DAD0(self, length, count - length, reinterpret_cast<const Item4&>(value));
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x8024DEBC (912 bytes): fn_8024DEBC
void fn_8024DEBC(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024E24C (40 bytes): fn_8024E24C
IntVector* fn_8024E24C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E274 (108 bytes): fn_8024E274
void fn_8024C008(x_std::vector<Item12>* self);
void fn_8024E274(x_std::vector<Item12>* self, int flags) {
    fn_8024C008(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024E2E0 (40 bytes): fn_8024E2E0
IntVector* fn_8024E2E0(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E308 (40 bytes): fn_8024E308
IntVector* fn_8024E308(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E330 (108 bytes): fn_8024E330
void fn_8024D474(x_std::vector<Item8>* self);
void fn_8024E330(x_std::vector<Item8>* self, int flags) {
    fn_8024D474(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024E39C (40 bytes): fn_8024E39C
IntVector* fn_8024E39C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E3C4 (108 bytes): fn_8024E3C4
void fn_8024E3C4(x_std::vector<Item24>* self, int flags) {
    fn_8024D4AC(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024E430 (40 bytes): fn_8024E430
IntVector* fn_8024E430(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E458 (156 bytes): fn_8024E458
Item8* fn_8024E458(x_std::vector<Item8>* self, Item8* position) {
    return self->erase(position);
}
}

extern "C" {
// 0x8024E4F4 (80 bytes): fn_8024E4F4
int fn_8024E4F4(Argument0_fn_8024E4F4* argument0, int argument1, int argument2) {
    int value18 = argument0->field4;
    fn_8024DEBC(reinterpret_cast<x_std::vector<Item8>*>(argument0), argument1 - value18 >> 3, 1, *reinterpret_cast<const Item8*>(argument2));
    return argument0->field4 + (argument1 - value18 >> 3 << 3);
}
}

extern "C" {
// 0x8024E544 (8 bytes): fn_8024E544
void fn_8024E544(Object3* self, int value) { self->field0 = value; }
}

extern "C" {
// 0x8024E54C (8 bytes): fn_8024E54C
void fn_8024E54C(Object3* self, unsigned short value) { self->field4 = value; }
}

extern "C" {
// 0x8024E554 (984 bytes): fn_8024E554
void fn_8024E554(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024E92C (180 bytes): fn_8024E92C
Item12* fn_8024E92C(x_std::vector<Item12>* self, Item12* position) { return reinterpret_cast<Item12*>(reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->erase(reinterpret_cast<CopiedItem12*>(position))); }
}

extern "C" {
// 0x8024E9E0 (140 bytes): fn_8024E9E0
void fn_8024C04C(x_std::vector<Item12>* self, unsigned int count);
void fn_8024E9E0(x_std::vector<Item12>* self, const Item12& value) {
    if (!(self->capacity > self->last))
        fn_8024C04C(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024EA6C (92 bytes): fn_8024EA6C
void fn_8024E554(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value);
Item12* fn_8024EA6C(x_std::vector<Item12>* self, Item12* position, const Item12& value) {
    unsigned int index = static_cast<unsigned int>(position - self->first);
    fn_8024E554(self, index, 1, value);
    return self->begin() + index;
}
}

extern "C" {
// 0x8024EAC8 (316 bytes): fn_8024EAC8
void fn_8024EAC8(x_std::vector<Item16>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024EC04 (56 bytes): fn_8024EC04
void fn_8024EC04(x_std::vector<Item16>* self) { self->clear(); }
}

extern "C" {
// 0x8024EC3C (156 bytes): fn_8024EC3C
void fn_8024EC3C(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024ECD8 (292 bytes): fn_8024ECD8
void fn_8024ECD8(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024EDFC (32 bytes): fn_8024EDFC
void* fn_8024EDFC(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x8024EE1C (184 bytes): fn_8024EE1C
extern void* m_EmptyData__Q25x_std6string;
extern const void* _g_JinxedGame;
extern const char lbl_80272E70[], lbl_80272E78[];
const char* DataFileName__5CGameCFPCc(const void* game, const char* name);
char* x_strstr__FPCcT0(const char* text, const char* part);
int fn_80044B58(void* self, void* argument, const char* fileName);
struct String {
    char* data;
    String(const char* text) __asm__("__ct__Q25x_std6stringFPCc");
    ~String() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    void ToUpper() __asm__("x_to_upper__Q25x_std6stringFv");
};
int fn_8024EE1C(void* self, void* argument, const char* name) {
    int result = 0;
    String fileName(DataFileName__5CGameCFPCc(_g_JinxedGame, name));
    fileName.ToUpper();
    if (!x_strstr__FPCcT0(fileName.data, lbl_80272E70) && !x_strstr__FPCcT0(fileName.data, lbl_80272E78))
        result = fn_80044B58(self, argument, fileName.data);
    return result;
}
}

extern "C" {
// 0x8024EED4 (8 bytes): get__17safe_ptrCFv
int get__17safe_ptrCFv(Argument0_get__17safe_ptrCFv* argument0) {
    return argument0->field8;
}
}

extern "C" {
// 0x8024EEDC (40 bytes): fn_8024EEDC
IntVector* fn_8024EEDC(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024EF04 (32 bytes): fn_8024EF04
void fn_8024EF04(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x8024EF24 (32 bytes): fn_8024EF24
void fn_8024EF24(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x8024EF44 (112 bytes): fn_8024EF44
void fn_8024ECD8(x_std::vector<Item4>* self, unsigned int count);
void fn_8024EF44(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_8024ECD8(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024EFB4 (72 bytes): fn_8024EFB4
void fn_8024EFB4(int argument0, int argument1, int argument2) {
    fn_801AA3C0(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024EFFC (72 bytes): fn_8024EFFC
void fn_8024EFFC(int argument0, int argument1, int argument2) {
    fn_801AA428(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F044 (72 bytes): fn_8024F044
void fn_8024F044(int argument0, int argument1, int argument2) {
    fn_801AA490(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F08C (72 bytes): fn_8024F08C
void fn_8024F08C(int argument0, int argument1, int argument2) {
    fn_801AA608(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F0D4 (72 bytes): fn_8024F0D4
void fn_8024F0D4(int argument0, int argument1, int argument2) {
    fn_801AA670(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F11C (72 bytes): fn_8024F11C
void fn_8024F11C(int argument0, int argument1, int argument2) {
    fn_80208A08(operator new(616), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F164 (68 bytes): fn_8024F164
void fn_80079B6C(void* self, int argument);
void fn_8024F164(void* self, int flags) {
    fn_80079B6C(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024F1A8 (68 bytes): fn_8024F1A8
void fn_800793BC(void* self, int argument);
void fn_8024F1A8(void* self, int flags) {
    fn_800793BC(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024F1EC (68 bytes): fn_8024F1EC
void fn_80076ED4(void* self, int argument);
void fn_8024F1EC(void* self, int flags) {
    fn_80076ED4(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024F230 (32 bytes): fn_8024F230
void* fn_8024F230(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x8024F250 (52 bytes): fn_8024F250
struct Range12 {
    int word0, first, last, capacity;
};
inline void Exchange(int& a, int& b) {
    int old = a;
    a = b;
    b = old;
}
void fn_8024F250(Range12* self, Range12* other) {
    Exchange(self->first, other->first);
    Exchange(self->last, other->last);
    Exchange(self->capacity, other->capacity);
}
}

extern "C" {
// 0x8024F284 (68 bytes): fn_8024F284
void fn_8024F284(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024F2C8 (40 bytes): fn_8024F2C8
IntVector* fn_8024F2C8(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024F2F0 (108 bytes): fn_8024F2F0
void fn_8024F284(x_std::vector<Item12>* self);
void fn_8024F2F0(x_std::vector<Item12>* self, int flags) {
    fn_8024F284(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024F35C (156 bytes): fn_8024F35C
void fn_8024F35C(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024F3F8 (292 bytes): fn_8024F3F8
void fn_8024F3F8(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024F51C (40 bytes): fn_8024F51C
IntVector* fn_8024F51C(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024F544 (112 bytes): fn_8024F544
void fn_8024F3F8(x_std::vector<Item4>* self, unsigned int count);
void fn_8024F544(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_8024F3F8(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024F5B4 (16 bytes): fn_8024F5B4
void fn_8024F5B4(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024F5C4 (52 bytes): fn_8024F5C4
void fn_8024F5C4(Argument0_fn_8024F5C4* argument0, Argument1_fn_8024F5C4* argument1) {
    int value4 = argument0->field4;
    argument0->field4 = argument1->field4;
    argument1->field4 = value4;
    int value14 = argument0->field8;
    argument0->field8 = argument1->field8;
    argument1->field8 = value14;
    int value24 = argument0->field12;
    argument0->field12 = argument1->field12;
    argument1->field12 = value24;
}
}

extern "C" {
// 0x8024F5F8 (244 bytes): fn_8024F5F8
extern const char lbl_80274F18[];
void* fn_801386E4(unsigned int size, const char* name, int flags);
struct CSmallBlockAllocator {
    int words[7];
    CSmallBlockAllocator(void* memory, unsigned int size, unsigned int blockSize) __asm__("__20CSmallBlockAllocatorPvUiUi");
};
// Allocator for items of one size.
struct SizeAllocator {
    int words[10];
    SizeAllocator(unsigned int itemSize, int argument1, int argument2, int argument3, CSmallBlockAllocator* blocks) __asm__("fn_802082D0");
};
struct SizeLock {
    SizeLock() {}
};
struct SizeAllocators {
    int word0;
    unsigned int count;       // 4
    SizeLock lock;            // 8
    SizeAllocator** items;    // 12: for the sizes 8, 16, 24 and so on
    CSmallBlockAllocator* blocks;  // 16
    void Init(SizeLock) { blocks = 0; }  // INFERRED: retail copies the empty member for a call that left no other code
};
SizeAllocators* fn_8024F5F8(SizeAllocators* self, int argument0, unsigned int count, int argument1, const SizeLock&, int argument2, int argument3,
                            unsigned int blockCount) {
    self->Init(self->lock);
    if (blockCount) {
        unsigned int size = blockCount * 4096;
        void* memory = fn_801386E4(size, lbl_80274F18, 0);
        self->blocks = new CSmallBlockAllocator(memory, size, 4096);
    }
    self->word0 = argument0;
    self->count = count;
    self->items = new SizeAllocator*[count];
    for (unsigned int i = 0; i < count; ++i)
        self->items[i] = new SizeAllocator((i + 1) * 8, argument1, argument2, argument3, self->blocks);
    return self;
}
}
