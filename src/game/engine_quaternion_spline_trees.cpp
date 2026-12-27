// Vexx (GJXP51) - container members, particle maps, swooshes and curves
#include "game/stl_containers.hpp"
#include "game/x_tree.hpp"

extern "C" {
void __dt__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(void*, int);
void* __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__(void*, void*);
void x_free__FPv(void*);
}
struct WordEntry {
    x_std::StringHash key;
    int value;
};
struct ShapeEntry {
    x_std::StringHash key;
    double words[24];               // 8
};
struct EffectItems : x_std::list<int> {
    EffectItems(const EffectItems& other) {
        __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__(this, const_cast<EffectItems*>(&other));
    }
    ~EffectItems() { __dt__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(this, 2); }
};
struct Effect {
    int word0, word4;
    EffectItems items;              // 8
    float scale;                    // 28
};
struct EffectEntry {
    x_std::StringHash key;
    Effect effect;
};
struct Bytes52 {
    int words[13];
};
struct Bytes120 {
    int words[30];
};
struct Bytes392 {
    int words[98];
};
struct Bytes56 {
    int words[14];
};
struct Bytes64 {
    int words[16];
};
struct TwoNames {
    NameText first, second;
};
// Swoosh point: the buffer is inside the item until it grows.
struct SwooshPoint {
    int words[7];
    void* points;                   // 28
    int buffer[22];
    ~SwooshPoint() {
        if (points != buffer)
            x_free__FPv(points);
    }
};
template <class T> struct ListStep {
    typedef x_std::list<T> List;
    typename List::link* position;
    ListStep(typename List::link* p) : position(p) {}
    ListStep& operator=(const ListStep& other) {
        position = other.position;
        return *this;
    }
    T& operator*() const { return static_cast<typename List::node*>(static_cast<void*>(position))->value; }
    ListStep& operator++() {
        *this = ListStep(position->next);
        return *this;
    }
    bool operator!=(const ListStep& other) const { return position != other.position; }
};
inline unsigned int larger(unsigned int a, unsigned int b) { return a < b ? b : a; }
template <class T> inline bool stepDiffers(const ListStep<T>& step, typename x_std::list<T>::link* end) {
    return step.position != end;
}
typedef ListStep<ResourceRequest> RequestIterator;
inline RequestIterator findRequest(RequestIterator first, RequestIterator last, unsigned int index) {
    for (; first != last; ++first) {
        if ((*first).index == index)
            break;
    }
    return first;
}

// Heap listener lists: a list of blocks with a virtual interface.
struct BlockList : x_std::list<int> {
    int table;                      // 20: table of virtual functions
    int (*retry)(BlockList*, int, int);  // 24
    int argument;                   // 28
};
struct BlockPool : x_std::list<int> {
    int table;                      // 20
    BlockList large;                // 24
};
struct LinkedNode {
    int words[7];
    LinkedNode* previous;           // 28
    LinkedNode* next;               // 32
};
struct LinkedList {
    int count;
    LinkedNode* head;
    LinkedNode* tail;
};
struct Slot16 {
    int word0, word4;
    int used;                       // 8
    int word12;
    ~Slot16() { used = 0; }
};
struct SlotOwner {
    int words[4];
    char* data;                     // 16
    int word20;
    Slot16* slots;                  // 24
    char* array28;
    char* array32;
    int words36[4];
    const void* table;              // 52
};
struct Iff {
    const char* name;
    int word4;
    // 8
    struct Node {
        int word0, word4, parent, words[3];
    }
    * nodes;
    int words12[2];
    int current;                    // 20
    int stack[256];                 // 24
    int depth;                      // 1048
};
extern "C" void clear__Q25x_std6stringFv(void*);
struct TaskCounter {
    int word0, limit4, limit8, word12;
    int name[1];                    // 16
    int word20;
    void Reset() {
        word0 = 0;
        word12 = 0;
        limit4 = 24;
        limit8 = 24;
        clear__Q25x_std6stringFv(name);
        word20 = 0;
    }
};
struct RenderTable {
    int words[15];
    Pair* first;                    // 60
    int word64;
    int count;                      // 68
};

// A resource table whose table of virtual functions is set by hand: retail repeats the class per resource type.
// The allocator is an empty class, which this compiler copies as one byte.
struct EmptyAllocator {
    EmptyAllocator() {}
};
struct RangeStart {
    EmptyAllocator alloc;
    void* first;
    void* last;
    void* capacity;
    RangeStart() : alloc(EmptyAllocator()), first(0), last(0), capacity(0) {}
};
struct LinkStart {
    LinkStart* next;
    LinkStart* previous;
    LinkStart() : next(0), previous(0) {}
};
struct ListStart {
    int word0;
    struct Anchor {
        EmptyAllocator alloc;
        LinkStart root;
        Anchor() : alloc(EmptyAllocator()) {}
    } anchor;                       // 4
    unsigned int count;             // 16
    ListStart() {
        count = 0;
        anchor.root.next = &anchor.root;
        anchor.root.previous = &anchor.root;
    }
};
struct TableStart {
    RangeStart entries;
    ListStart paks;                 // 16
    int pakBytes;                   // 36
    void* loader;                   // 40
    void* receive;                  // 44
    int word48;
    ListStart requests;             // 52
    TableStart(void* loader_, void* receive_) : loader(loader_), receive(receive_) {}
};
struct TableParts {
    x_std::vector<ResourceEntry> entries;
    x_std::list<ResourcePak*> paks;  // 16
    int pakBytes;                   // 36
    void* loader;                   // 40
    void* receive;                  // 44
    int word48;
    x_std::list<ResourceRequest> requests;  // 52
    const void* table;              // 72
    ResourceTable* whole() { return reinterpret_cast<ResourceTable*>(this); }
};
template <class T> inline void emptyFront(x_std::list<T>* items) {
    while (items->count != 0)
        items->pop_front();
}
struct EntryHandle {
    unsigned int index;
    ResourceTable* table;
    EntryHandle(unsigned int index_, ResourceTable* table_) : index(index_), table(table_) {
        table->AddReference(index);
    }
    EntryHandle(const EntryHandle& other) : index(other.index), table(other.table) { table->AddReference(index); }
};
struct Row44 {
    int words[11];
};
struct PartShape {
    int words0[4];
    NameText name;                  // 16
    int word20;
    NameText file;                  // 24
    int word28, word32;
    Row44 rows[4];                  // 36
    int word212, word216, word220, word224, word228;
    void Assign(const PartShape& other) {
        words0[0] = other.words0[0];
        words0[1] = other.words0[1];
        words0[2] = other.words0[2];
        words0[3] = other.words0[3];
        name = other.name;
        word20 = other.word20;
        file = other.file;
        word28 = other.word28;
        word32 = other.word32;
        Row44* to = rows;
        int left = 3;
        const Row44* from = other.rows;
        for (; left != -1; --left, ++to, ++from)
            *to = *from;
        word212 = other.word212;
        word216 = other.word216;
        word220 = other.word220;
        word224 = other.word224;
        word228 = other.word228;
    }
};
struct Counters {
    int word0;
    int words4[58];
    TaskCounter tasks;              // 236
    int word260, word264;
    char* names;                    // 268
    int word272, word276, word280, word284;
};
// Marks the used slots of a buffer. `highest` is the last slot in use, or -1.
struct Buffer456 {
    char bytes[456];
};
struct Buffer560 {
    char bytes[560];
};
struct SlotBits {
    int* first;
    int* last;
    int highest;
    int Highest() const { return highest; }
    void Shrink() {
        if (highest == -1)
            return;
        int* word = first + (highest >> 5);
        while (*word == 0 && word >= first)
            --word;
        if (word < first) {
            highest = -1;
        } else {
            unsigned int mask = 0x80000000;
            int bit = 31;
            while (!(*word & mask)) {
                mask >>= 1;
                --bit;
            }
            highest = (reinterpret_cast<char*>(word) - reinterpret_cast<char*>(first)) * 8 + bit;
        }
    }
    void Set(int slot, int count) {
        if (slot > highest)
            highest = slot;
        int* word = first + (slot >> 5);
        int mask = 1 << (slot & 31);
        do {
            if (mask == 0) {
                mask = 1;
                ++word;
            }
            *word |= mask;
            mask <<= 1;
        } while (--count > 0);
    }
};
struct MemoryMap {
    int words0[48];
    int active;                     // 192
    Buffer456* bottom;              // 196
    Buffer560* top;                 // 200
    int words204[2];
    SlotBits low;                   // 212
    SlotBits high;                  // 224
    bool IsActive() const { return active != 0; }
    void LowEnd(void*& end) {
        int slot = low.Highest();
        if (slot == -1)
            end = bottom;
        else
            end = bottom + slot + 1;
    }
    Buffer560* TopAt(int count) { return top - count; }
};
struct IntValue {
    int value;
    IntValue(const IntValue& other) : value(other.value) {}
};
struct Radian3 {
    float x, y, z;
};
struct Quaternion {
    float x, y, z, w;
};
extern "C" {
void x_sincos__FfRfRf(float, float&, float&);
Quaternion __ml__FRC10quaternionRC10quaternion(const Quaternion&, const Quaternion&);
}
// Half-angle rotation about one axis, applied in front of `value`.
inline void turnBy(Quaternion& value, float x, float y, float z, float w) {
    Quaternion turn;
    turn.x = x;
    turn.y = y;
    turn.z = z;
    turn.w = w;
    value = __ml__FRC10quaternionRC10quaternion(turn, value);
}

typedef x_std::tree<WordEntry> WordTree;
typedef x_std::tree<ShapeEntry> ShapeTree;
typedef x_std::tree<EffectEntry> EffectTree;
struct InsertResult {
    WordTree::iterator where;
    bool added;                     // 8
    InsertResult(const WordTree::iterator& where_, const bool& added_) : where(where_), added(added_) {}
};
struct WordVector {
    int word0;
    int* first;
    int* last;
    int* capacity;
};

extern "C" {
void __builtin_delete(void*);
extern const char lbl_80267218[], lbl_80267238[], lbl_8026644C[];
extern const char __vt__12CScreenProxy[], __vt__12CPAKFileData[], __vt__14CMemoryManager[], lbl_802AA7B0[], lbl_802AA7F0[], lbl_802AA9C8[];
extern const float lbl_80262B14, lbl_80262B18, lbl_80267B9C, lbl_80267BA0;
extern void (*_STDIO_AsyncLoad)(const char*, int, unsigned int, int, int);
void __dt__6CActorFv(void*, int);
int x_fn_malloc__FiPCci(int, const char*, int);
void x_memcpy_pointer(void*, const void*, int);
void Fatal__FPCce(const char*, ...);
unsigned int ToBigEndian__FUi(unsigned int);
void clear__Q25x_std6stringFv(void*);
void x_free__FPv(void*);
void UNREF__FRCi(const int&);
void UNREF__FRCPCc(const char* const&);
void insertNode__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__PQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__(WordTree*, WordTree::node*, WordTree::node*);
void insertNode__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__PQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__(ShapeTree*, ShapeTree::node*, ShapeTree::node*);
void insertNode__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__PQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__(EffectTree*, EffectTree::node*, EffectTree::node*);
void insertNode__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__PQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__(WordTree*, WordTree::node*, WordTree::node*);
void insertNode__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__PQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__(WordTree*, WordTree::node*, WordTree::node*);
void insertNode__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__PQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__(WordTree*, WordTree::node*, WordTree::node*);
void clear__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__Fv(x_std::vector<Bytes392>*);
void erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(x_std::vector<Pair>*, unsigned int, unsigned int);
void erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(x_std::vector<Pair>*, unsigned int, unsigned int);
void erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(x_std::vector<Pair>*, unsigned int, unsigned int);
void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(x_std::vector<int>*, unsigned int);
extern const char __vt__42TResourceManager_Q24Anim15CSkeletonStream_[];
extern const char __vt__38TResourceManager_18CGeometryResources_[];
extern const char __vt__40TResourceManager_Q25Morph12CMorphStream_[];
extern const char __vt__27TResourceManager_8x_bitmap_[];
void x_sincos__FfRfRf(float, float&, float&);
Quaternion __ml__FRC10quaternionRC10quaternion(const Quaternion&, const Quaternion&);
extern const char lbl_80266400[];
int FindBuffer__24CParticleSystemMemoryMapFi(int*, int*);

void __dt__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(x_std::vector<int>* self, int flags);
void reserve__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FUi(x_std::vector<int>* self, unsigned int count);
void __dt__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__Fv(x_std::vector<int>* self, int flags);
void insert__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiUiRCP17CPerformanceGroup(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value);
void resize__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiP17CPerformanceGroup(x_std::vector<int>* self, unsigned int count, int value);
x_std::vector<int>* __ct__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FRCQ25x_std26allocator_P12CPerformance_(x_std::vector<int>* self);
void pop_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(x_std::vector<int>* self);
void push_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FRCP12CPerformance(x_std::vector<int>* self, const int& value);
void pop_back__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__Fv(x_std::vector<int>* self);
int* find_Pi_i___5x_stdFPiPiRCi(int* first, int* last, const int& value);
x_std::vector<int>* __ct__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FRCQ25x_std31allocator_P17CPerformanceGroup_(x_std::vector<int>* self);
int* erase__Q25x_std32vector_i_Q25x_std12allocator_i__FPi(x_std::vector<int>* self, int* position);
void __dt__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__Fv(x_std::vector<int>* self, int flags);
void reserve__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FUi(x_std::vector<int>* self, unsigned int count);
void push_back__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FRCPQ215CPostProcessing17CFullscreenEffect(x_std::vector<int>* self, const int& value);
x_std::vector<int>* __ct__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FRCQ25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect_(x_std::vector<int>* self);
void pop_back__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__Fv(x_std::vector<int>* self);
int* allocate_new__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FUi(x_std::vector<int>* self, int* position);
int* destroy_up_n__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FPPQ215CPostProcessing17CFullscreenEffectUi(int* first, int* last, const int& value);
int* find_PPQ215CPostProcessing17CFullscreenEffect_PQ215CPostProcessing17CFullscreenEffect___5x_stdFPPQ215CPostProcessing17CFullscreenEffectPPQ215CPostProcessing17CFullscreenEffectRCPQ215CPostProcessing17CFullscreenEffect(int* first, int* last, const int& value);
void __dt__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__Fv(x_std::vector<int>* self, int flags);
void reserve__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FUi(x_std::vector<int>* self, unsigned int count);
void clear__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__Fv(x_std::vector<float>* self);
x_std::vector<int>* __ct__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FRCQ25x_std39allocator_PQ215CPostProcessing7CEffect_(x_std::vector<int>* self);
void clear__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__Fv(x_std::vector<float>* self);
void push_back__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FRCPQ215CPostProcessing7CEffect(x_std::vector<int>* self, const int& value);
int* erase__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FPPQ215CPostProcessing7CEffect(x_std::vector<int>* self, int* position);
void clear__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__Fv(x_std::vector<Bytes52>* self);
void reserve__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FUi(x_std::vector<Bytes52>* self, unsigned int count);
Bytes52* erase__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FPQ27CSounds10CSoundList(x_std::vector<Bytes52>* self, Bytes52* position);
void push_back__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FRCQ27CSounds10CSoundList(x_std::vector<Bytes52>* self, const Bytes52& value);
x_std::vector<int>* __ct__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FRCQ25x_std33allocator_Q27CSounds10CSoundList_(x_std::vector<int>* self);
void __dt__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__Fv(x_std::vector<Bytes52>* self, int flags);
void __dt__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(x_std::vector<int>* self, int flags);
void reserve__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FUi(x_std::vector<int>* self, unsigned int count);
void push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(x_std::vector<int>* self, const int& value);
void fill_Pc_c___5x_stdFPcPcRCc(char* first, char* last, const char& value);
x_std::vector<int>* __ct__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCQ25x_std24allocator_P10CTextGroup_(x_std::vector<int>* self);
void pop_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(x_std::vector<int>* self);
void __dt__12CScreenProxyFv(char* self, int flags);
inline void raise(float& value, float low);
PartShape* __as__15CMemoryUnitDataFRC15CMemoryUnitData(PartShape* self, const PartShape& other);
void Reset__Q218CMemoryUnitManager11CommandInfoFv(TaskCounter* self);
void Reset__18CMemoryUnitManagerFv(Counters* self);
void deleteFixup__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__(WordTree* self, WordTree::node* at);
void deleteFixup__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__(ShapeTree* self, ShapeTree::node* at);
void deleteFixup__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__(EffectTree* self, EffectTree::node* at);
void insert__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__8iteratorQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__14const_iteratorQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__14const_iterator(x_std::list<Bytes120>* self, x_std::list<Bytes120>::iterator position,
        x_std::list<Bytes120>::iterator first, x_std::list<Bytes120>::iterator last);
void __dt__Q213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__Fv(void* self, int flags);
void __dt__Q213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__Fv(void* self, int flags);
void __dt__Q213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__Fv(EffectTree::node* self, int flags);
WordTree::iterator begin__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(WordTree* self);
WordTree::iterator end__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(WordTree* self);
ShapeTree::iterator end__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv(ShapeTree* self);
WordTree::iterator find_nearest__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRC11CStringHashRb(WordTree* self, const x_std::StringHash& key, bool& exists);
void* allocate_node__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FUi(void*, unsigned int size);
WordTree::node* __ct__Q213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__FRCQ25x_std31pair_C11CStringHash_P8CPartDef_(WordTree::node* self, const WordEntry& value);
InsertResult* make_pair_Q313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator_b___5x_stdFRCQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added);
ShapeTree::iterator find_nearest__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHashRb(ShapeTree* self, const x_std::StringHash& key, bool& exists);
void* allocate_node__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FUi(void*, unsigned int size);
ShapeTree::node* __ct__Q213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__FRCQ25x_std30pair_C11CStringHash_8CEmitDef_(ShapeTree::node* self, const ShapeEntry& value);
InsertResult* make_pair_Q313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator_b___5x_stdFRCQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added);
void* __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__(void* data, void* source);
void __dt__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(void* data, int flags);
EffectTree::iterator find_nearest__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRC11CStringHashRb(EffectTree* self, const x_std::StringHash& key, bool& exists);
void* x_allocate_char__Q25x_std19allocator_7CEffect_FUi(void*, unsigned int size);
EffectTree::node* __ct__Q213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__FRCQ25x_std29pair_C11CStringHash_7CEffect_(EffectTree::node* self, const EffectEntry& value);
InsertResult* make_pair_Q313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iterator_b___5x_stdFRCQ313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added);
WordTree* __ct__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std21allocator_P8CPartDef_(WordTree* self, const x_std::tree_allocator& source);
ShapeTree* __ct__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std20allocator_8CEmitDef_(ShapeTree* self, const x_std::tree_allocator& source);
EffectTree* __ct__Q25x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRCQ25x_std19less_11CStringHash_RCQ25x_std19allocator_7CEffect_(EffectTree* self, const x_std::tree_allocator& source);
WordTree::iterator find__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRC11CStringHash(WordTree* self, const x_std::StringHash& key);
ShapeTree::iterator find__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHash(ShapeTree* self, const x_std::StringHash& key);
EffectTree::iterator find__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRC11CStringHash(EffectTree* self, const x_std::StringHash& key);
EffectTree::iterator end__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv(EffectTree* self);
bool IsSet__8CEmitDefCFi(const int* self, int mask);
void deleteFixup__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__(WordTree* self, WordTree::node* at);
void deleteFixup__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__(WordTree* self, WordTree::node* at);
WordTree::iterator find__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__CFRC11CStringHash(WordTree* self, const x_std::StringHash& key);
void SetFlag__8CPartDefFii(int* self, int mask, int on);
void SetFlag__8CEmitDefFii(int* self, int mask, int on);
void __dt__Q213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__Fv(void* self, int flags);
void __dt__Q213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__Fv(void* self, int flags);
WordTree::iterator CPartDef__GetPhyRandVelocity(WordTree* self);
WordTree::iterator end__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv(WordTree* self);
WordTree::iterator find_nearest__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRC11CStringHashRb(WordTree* self, const x_std::StringHash& key, bool& exists);
void* allocate_node__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FUi(void*, unsigned int size);
WordTree::node* __ct__Q213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__FRCQ25x_std22pair_C11CStringHash_i_(WordTree::node* self, const WordEntry& value);
InsertResult* make_pair_Q313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added);
WordTree::iterator find__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHash(WordTree* self, const x_std::StringHash& key);
WordTree::iterator find_nearest__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHashRb(WordTree* self, const x_std::StringHash& key, bool& exists);
void* allocate_node__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FUi(void*, unsigned int size);
WordTree::node* __ct__Q213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__FRCQ25x_std32pair_C11CStringHash_P9CGeometry_(WordTree::node* self, const WordEntry& value);
InsertResult* make_pair_Q313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iterator_b___5x_stdFRCQ313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added);
WordTree::iterator end__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__CFv(WordTree* self);
WordTree* __ct__Q25x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRCQ25x_std19less_11CStringHash_RCQ25x_std12allocator_i_(WordTree* self, const x_std::tree_allocator& source);
WordTree* __ct__Q25x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRCQ25x_std19less_11CStringHash_RCQ25x_std22allocator_P9CGeometry_(WordTree* self, const x_std::tree_allocator& source);
void __dt__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(void* data, int flags);
unsigned int size__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__CFv(const x_std::list<int>* self);
void pop_back__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::list<int>* self);
void push_front__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__FRC7matrix4(x_std::list<Bytes64>* self, const Bytes64& value);
ListHeader* __ct__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__FRCQ25x_std19allocator_7matrix4_(ListHeader* self);
x_std::list<int>::iterator begin__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::list<int>* self);
x_std::list<int>::iterator end__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::list<int>* self);
void push_back__Q25x_std30list_i_Q25x_std12allocator_i__FRCi(x_std::list<int>* self, const int& value);
x_std::list<int>::iterator begin__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(x_std::list<int>* self);
void* UpdateHighestBitUsed__24CParticleSystemMemoryMapFi(MemoryMap* self);
void clear__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(x_std::vector<Bytes120>* self);
void __dt__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__Fv(x_std::vector<Pair>* self, int flags);
void insert__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUiUiRC15CRenderParticle(x_std::vector<Bytes120>* self, unsigned int index, unsigned int count, const Bytes120& value);
void resize__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUi15CRenderParticle(x_std::vector<Bytes120>* self, unsigned int count, const Bytes120& value);
void reserve__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUi(x_std::vector<Pair>* self, unsigned int count);
void insert__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiUiRCQ220CRenderParticleTable14IndexTableType(x_std::vector<Pair>* self, unsigned int index, unsigned int count, const Pair& value);
void resize__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiQ220CRenderParticleTable14IndexTableType(x_std::vector<Pair>* self, unsigned int count, const Pair& source);
Pair* CRenderParticleTable__SearchForAlternateHashPosition(RenderTable* self, Pair* down);
void clear__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self);
x_std::list<int>::iterator begin__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self);
x_std::list<int>::iterator end__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self);
x_std::vector<int>* __ct__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FRCQ25x_std28allocator_15CRenderParticle_(x_std::vector<int>* self);
void __dt__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(x_std::vector<Bytes120>* self, int flags);
ListHeader* __ct__Q25x_std30list_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(ListHeader* self);
void __dt__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self, int flags);
x_std::vector<int>* __ct__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FRCQ25x_std51allocator_Q220CRenderParticleTable14IndexTableType_(x_std::vector<int>* self);
void insert__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUiUiRC18CRenderSwooshPoint(x_std::vector<Bytes392>* self, unsigned int index, unsigned int count, const Bytes392& value);
void resize__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUi18CRenderSwooshPoint(x_std::vector<Bytes392>* self, unsigned int count, const Bytes392& value);
void deleteFixup__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__(WordTree* self, WordTree::node* at);
void __dt__Q213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__Fv(void* self, int flags);
WordTree* __ct__Q25x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCQ25x_std14less_P6CLevel_RCQ25x_std12allocator_i_(WordTree* self, const x_std::tree_allocator& source);
x_std::list<int>::iterator begin__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self);
x_std::list<int>::iterator end__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self);
void push_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCP17CSwooshDefinition(x_std::list<int>* self, const int& value);
WordTree::iterator find__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevel(WordTree* self, const x_std::StringHash& key);
WordTree::iterator end__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv(WordTree* self);
WordTree::iterator find_nearest__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevelRb(WordTree* self, const x_std::StringHash& key, bool& exists);
WordTree::node* __ct__Q213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__FRCQ25x_std17pair_CP6CLevel_i_(WordTree::node* self, const WordEntry& value);
InsertResult* make_pair_Q313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added);
ListHeader* __ct__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCQ25x_std31allocator_P17CSwooshDefinition_(ListHeader* self);
bool empty__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__CFv(const x_std::list<int>* self);
void pop_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self);
void __dt__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self, int flags);
int* front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self);
void __dt__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<SwooshPoint>* self, int flags);
x_std::list<int>::iterator begin__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self);
x_std::list<int>::iterator end__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self);
unsigned int size__Q25x_std46list_8CPosType_Q25x_std20allocator_CFv(const x_std::list<int>* self);
x_std::list<int>::iterator erase__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__FQ35x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__8iterator(x_std::list<int>* self, x_std::list<int>::iterator position);
ListHeader* __ct__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__FRCQ25x_std20allocator_8CPosType_(ListHeader* self);
x_std::list<int>::iterator end__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<int>* self);
int* back__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<int>* self);
void PushPoint__7CSwooshFRQ25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__R8CPosType(x_std::list<Bytes120>* self, const Bytes120& value);
x_std::list<int>::iterator begin__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<int>* self);
x_std::list<SwooshPoint>::iterator erase__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__FQ35x_std46list_8CPosType_Q25x_std20allocator_8CPosType__8iterator(x_std::list<SwooshPoint>* self,
        x_std::list<SwooshPoint>::iterator position);
void UNREF__FRC8CPosType();
ListHeader* __ct__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__FRCQ25x_std20allocator_P7CSwoosh_(ListHeader* self);
bool empty__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__CFv(const x_std::list<int>* self);
void pop_front__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self);
void __dt__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self, int flags);
int* front__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self);
void push_back__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__FRCP7CSwoosh(x_std::list<int>* self, const int& value);
bool GetCallback__42TResourceManager_Q24Anim15CSkeletonStream_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data);
void clear__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__Fv(x_std::vector<ResourceEntry>* self);
TableParts* __ct__42TResourceManager_Q24Anim15CSkeletonStream_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive);
void __dt__42TResourceManager_Q24Anim15CSkeletonStream_Fv(TableParts* self, int flags);
bool empty__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___CFv(const x_std::list<int>* self);
void pop_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(x_std::list<int>* self);
void push_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__FRCUi(x_std::list<int>* self, const int& value);
int* top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(x_std::list<int>* self);
void SetLoadedStatus__42TResourceManager_Q24Anim15CSkeletonStream_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8);
void HandleObjectDeletion__42TResourceManager_Q24Anim15CSkeletonStream_FUi();
void _RegisterPAKResource__42TResourceManager_Q24Anim15CSkeletonStream_FUiPQ24Anim15CSkeletonStreamP12CPAKFileData(ResourceTable* self, unsigned int hash, unsigned int state, ResourcePak* pak);
int LoadAndParsePAKFile__42TResourceManager_Q24Anim15CSkeletonStream_FPcUiUi();
void __dt__12CPAKFileDataFv(const void** self, int flags);
bool GetCallback__38TResourceManager_18CGeometryResources_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data);
TableParts* __ct__38TResourceManager_18CGeometryResources_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive);
void __dt__38TResourceManager_18CGeometryResources_Fv(TableParts* self, int flags);
void SetLoadedStatus__38TResourceManager_18CGeometryResources_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8);
void HandleObjectDeletion__38TResourceManager_18CGeometryResources_FUi();
int LoadAndParsePAKFile__38TResourceManager_18CGeometryResources_FPcUiUi();
ListHeader* __ct__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ25x_std49allocator_Q224CGeometryResourceManager9CArgsLink_(ListHeader* self);
void clear__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self);
void __dt__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self, int flags);
ListHeader* __ct__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__FRCQ25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink_(ListHeader* self);
void clear__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(x_std::list<int>* self);
void __dt__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(x_std::list<int>* self, int flags);
void Preload__38TResourceManager_18CGeometryResources_FUiPCcb(ResourceTable* self, unsigned int index, const char* source, int async);
x_std::list<int>::iterator begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self);
x_std::list<int>::iterator end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self);
ListStep<int> find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(ListStep<int> first, ListStep<int> last, IntValue value);
void push_back__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ224CGeometryResourceManager9CArgsLink(x_std::list<ResourceRequest>* self, const ResourceRequest& value);
x_std::list<int>::iterator erase__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator(x_std::list<int>* self, x_std::list<int>::iterator position);
void __dt__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(x_std::vector<Pair>* self, int flags);
void reserve__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FUi(x_std::vector<Pair>* self, unsigned int count);
void __dt__14CMemoryManagerFv(BlockList* self, int flags);
void __dt__15CMainHeapMemMgrFv(BlockList* self, int flags);
int AllocateMemory__15CMainHeapMemMgrFUiPCci(BlockList* list, int size, const char* name, int line);
void FreeMemory__15CMainHeapMemMgrFUi(void*, void* block);
int Defragment__15CMainHeapMemMgrFv();
int LookUp__15CMainHeapMemMgrCFUi(void*, int size);
void CMainHeapMemMgr__Report();
void __dt__17CAuxMemoryManagerFv(BlockList* self, int flags);
void CopyIn__17CAuxMemoryManagerFPvPCvi(void*, void* to, const void* from, int size);
void CopyOut__17CAuxMemoryManagerFPvPCvi(void*, void* to, const void* from, int size);
void __dt__25CMainHeapAuxMemoryManagerFv(BlockPool* self, int flags);
void FreeMemory__25CMainHeapAuxMemoryManagerFUi(void*, void* block);
int Defragment__25CMainHeapAuxMemoryManagerFv();
int LookUp__25CMainHeapAuxMemoryManagerCFUi(void*, int size);
void Report__25CMainHeapAuxMemoryManagerCFv();
int AllocateMemory__25CMainHeapAuxMemoryManagerFUiPCci(char* self, int size, const char* name, int line);
void TryAllocate__25CMainHeapAuxMemoryManagerFUiPCci(ResourceLoader* self);
void __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(x_std::list<int>* self, int flags);
ListHeader* __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(ListHeader* self);
void x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(x_std::list<int>* self);
x_std::vector<int>* __ct__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRCQ25x_std19allocator_7AgePair_(x_std::vector<int>* self);
void pop_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(x_std::vector<Pair>* self);
void push_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRC7AgePair(x_std::vector<Pair>* self, const Pair& value);
LinkedList* __ct__15MemoryBlockListFv(LinkedList* self);
void push_front__15MemoryBlockListFP11MemoryBlock(LinkedList* self, LinkedNode* node);
void erase__15MemoryBlockListFP11MemoryBlock(LinkedList* self, LinkedNode* node);
void UNREF__FRC14CMemoryManager();
void UNREF__FRCPv();
bool GetCallback__40TResourceManager_Q25Morph12CMorphStream_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data);
TableParts* __ct__40TResourceManager_Q25Morph12CMorphStream_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive);
void __dt__40TResourceManager_Q25Morph12CMorphStream_Fv(TableParts* self, int flags);
void __dt__Q25Morph12CMorphStreamFv(SlotOwner* self, int flags);
int* __ct__11MorphPtr_i_Fv(int* self);
int* __ct__12MorphPtr_Uc_Fv(int* self);
void SetLoadedStatus__40TResourceManager_Q25Morph12CMorphStream_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8);
void HandleObjectDeletion__40TResourceManager_Q25Morph12CMorphStream_FUi();
int LoadAndParsePAKFile__40TResourceManager_Q25Morph12CMorphStream_FPcUiUi();
void __dt__11MorphPtr_i_Fv(char** self, int flags);
void __dt__12MorphPtr_Uc_Fv(char** self, int flags);
void UNREF__FRCPc();
Pair* erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FP26TResourceHandle_8x_bitmap_(x_std::vector<Pair>* self, Pair* position);
Pair* erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FP37TResourceHandle_18CGeometryResources_(x_std::vector<Pair>* self, Pair* position);
Pair* erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FP41TResourceHandle_Q24Anim15CSkeletonStream_(x_std::vector<Pair>* self, Pair* position);
bool GetCallback__27TResourceManager_8x_bitmap_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data);
TableParts* __ct__27TResourceManager_8x_bitmap_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive);
void __dt__27TResourceManager_8x_bitmap_Fv(TableParts* self, int flags);
void SetLoadedStatus__27TResourceManager_8x_bitmap_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8);
void HandleObjectDeletion__27TResourceManager_8x_bitmap_FUi();
void _RegisterPAKResource__27TResourceManager_8x_bitmap_FUiP8x_bitmapP12CPAKFileData(ResourceTable* self, unsigned int hash, unsigned int state, ResourcePak* pak);
int LoadAndParsePAKFile__27TResourceManager_8x_bitmap_FPcUiUi();
void insert__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUiRCUi(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value);
void resize__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUi(x_std::vector<int>* self, unsigned int count,
        int value);
void insert__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUiPCUi(x_std::vector<int>* self, unsigned int index, unsigned int count, const int* values);
void assign__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FPCUiPCUi(x_std::vector<int>* self, const int* first,
        const int* last);
void clear__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(x_std::vector<float>* self);
WordVector* __ct__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCQ25x_std34vector_Ui_Q25x_std13allocator_Ui__(WordVector* self, const WordVector& other);
void swap__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRQ25x_std34vector_Ui_Q25x_std13allocator_Ui__(WordVector* self, WordVector& other);
void clear__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__Fv(x_std::vector<Bytes56>* self);
void insert__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FUiUiRCQ25CFont6CEntry(x_std::vector<Bytes56>* self, unsigned int index, unsigned int count, const Bytes56& value);
void resize__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FUiQ25CFont6CEntry(x_std::vector<Bytes56>* self, unsigned int count, const Bytes56& value);
x_std::vector<int>* __ct__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FRCQ25x_std26allocator_Q25CFont6CEntry_(x_std::vector<int>* self);
void __dt__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__Fv(x_std::vector<Bytes56>* self, int flags);
void pushCurrentNode__3IffFv(Iff* self);
unsigned int stringToU32__3IffFPCc(const char* text);
void exitForm__3IffFv(Iff* self);
unsigned int ToBigEndian__FUi(unsigned int value);
void __dt__Q25x_std90vector_Q26CActor19CUpdateFunctionInfo_Q25x_std41allocator_Q26CActor19CUpdateFunctionInfo__Fv(x_std::vector<Pair>* self, int flags);
void reserve__Q25x_std90vector_Q26CActor19CUpdateFunctionInfo_Q25x_std41allocator_Q26CActor19CUpdateFunctionInfo__FUi(x_std::vector<Pair>* self, unsigned int count);
void insert__Q25x_std90vector_Q26CActor19CUpdateFunctionInfo_Q25x_std41allocator_Q26CActor19CUpdateFunctionInfo__FUiUiRCQ26CActor19CUpdateFunctionInfo(x_std::vector<Pair>* self, unsigned int index, unsigned int count, const Pair& value);
void __dt__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__Fv(x_std::vector<Pair>* self, int flags);
void reserve__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FUi(x_std::vector<int>* self, unsigned int count);
void reserve__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FUi(x_std::vector<ActorLink>* self, unsigned int count);
ActorLink* erase__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FP17safe_ptr_6CActor_(x_std::vector<ActorLink>* self, ActorLink* position);
void erase__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUi(x_std::vector<TwoNames>* self, unsigned int index, unsigned int count);
void insert__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUiRC25CAnimationStreamFileNames(x_std::vector<TwoNames>* self, unsigned int index, unsigned int count, const TwoNames& value);
void __ct__10quaternionFRC7radian3(Quaternion* self, const Radian3& angles);

void __dt__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void __dt__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiUiRCP17CPerformanceGroup(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiP17CPerformanceGroup(x_std::vector<int>* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiUiRCP17CPerformanceGroup(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

x_std::vector<int>* __ct__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FRCQ25x_std26allocator_P12CPerformance_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(x_std::vector<int>* self) { self->pop_back(); }

void push_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FRCP12CPerformance(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FUi(self, self->size() + 1);
    self->append(value);
}

void pop_back__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__Fv(x_std::vector<int>* self) { self->pop_back(); }

int* find_Pi_i___5x_stdFPiPiRCi(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

x_std::vector<int>* __ct__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FRCQ25x_std31allocator_P17CPerformanceGroup_(x_std::vector<int>* self) { return self->init(); }

int* erase__Q25x_std32vector_i_Q25x_std12allocator_i__FPi(x_std::vector<int>* self, int* position) { return self->erase(position); }

void __dt__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void push_back__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FRCPQ215CPostProcessing17CFullscreenEffect(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FRCQ25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__Fv(x_std::vector<int>* self) { self->pop_back(); }

int* allocate_new__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FUi(x_std::vector<int>* self, int* position) { return self->erase(position); }

int* destroy_up_n__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FPPQ215CPostProcessing17CFullscreenEffectUi(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

int* find_PPQ215CPostProcessing17CFullscreenEffect_PQ215CPostProcessing17CFullscreenEffect___5x_stdFPPQ215CPostProcessing17CFullscreenEffectPPQ215CPostProcessing17CFullscreenEffectRCPQ215CPostProcessing17CFullscreenEffect(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

void __dt__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void clear__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__Fv(x_std::vector<float>* self) { self->clear(); }

x_std::vector<int>* __ct__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FRCQ25x_std39allocator_PQ215CPostProcessing7CEffect_(x_std::vector<int>* self) { return self->init(); }

void clear__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__Fv(x_std::vector<float>* self) { self->clear(); }

void push_back__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FRCPQ215CPostProcessing7CEffect(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FUi(self, self->size() + 1);
    self->append(value);
}

int* erase__Q25x_std86vector_PQ215CPostProcessing7CEffect_Q25x_std39allocator_PQ215CPostProcessing7CEffect__FPPQ215CPostProcessing7CEffect(x_std::vector<int>* self, int* position) { return self->erase(position); }

void clear__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__Fv(x_std::vector<Bytes52>* self) { self->clear(); }

void reserve__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FUi(x_std::vector<Bytes52>* self, unsigned int count) { self->reserve(count); }

Bytes52* erase__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FPQ27CSounds10CSoundList(x_std::vector<Bytes52>* self, Bytes52* position) { return self->erase(position); }

void push_back__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FRCQ27CSounds10CSoundList(x_std::vector<Bytes52>* self, const Bytes52& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FUi(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* __ct__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__FRCQ25x_std33allocator_Q27CSounds10CSoundList_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__Fv(x_std::vector<Bytes52>* self, int flags) {
    clear__Q25x_std74vector_Q27CSounds10CSoundList_Q25x_std33allocator_Q27CSounds10CSoundList__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FUi(self, self->size() + 1);
    self->append(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void fill_Pc_c___5x_stdFPcPcRCc(char* first, char* last, const char& value) {
    for (; first != last; ++first)
        *first = value;
}

x_std::vector<int>* __ct__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCQ25x_std24allocator_P10CTextGroup_(x_std::vector<int>* self) { return self->init(); }

void pop_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(x_std::vector<int>* self) { self->pop_back(); }

void __dt__12CScreenProxyFv(char* self, int flags) {
    *reinterpret_cast<const char**>(self + 608) = __vt__12CScreenProxy;
    __dt__6CActorFv(self, flags);
}

inline void raise(float& value, float low) {
    if (value < low)
        value = low;
}
inline void lower(float& value, float high) {
    if (value > high)
        value = high;
}
// Name INFERRED (not recovered): describes what the code does.
void ClampToUnit__7vector3Fv(Vec3* self) {
    float low = lbl_80262B14;
    raise(self->x, low);
    raise(self->y, low);
    raise(self->z, low);
    float high = lbl_80262B18;
    lower(self->x, high);
    lower(self->y, high);
    lower(self->z, high);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
PartShape* __as__15CMemoryUnitDataFRC15CMemoryUnitData(PartShape* self, const PartShape& other) { 
    self->Assign(other);
    return self;
}

// Name INFERRED (not recovered): describes what the code does.
void Reset__Q218CMemoryUnitManager11CommandInfoFv(TaskCounter* self) {
    self->word0 = 0;
    self->limit4 = 24;
    self->limit8 = 24;
    self->word12 = 0;
    clear__Q25x_std6stringFv(self->name);
    self->word20 = 0;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void Reset__18CMemoryUnitManagerFv(Counters* self) {
    self->word0 = 0;
    self->word260 = 0;
    self->word264 = 0;
    self->word272 = 0;
    self->word276 = 0;
    self->word280 = 0;
    self->word284 = 0;
    self->tasks.Reset();
    if (self->names)
        delete[] self->names;
    self->names = 0;
}

void deleteFixup__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__(WordTree* self, WordTree::node* at) { self->balanceErase(at); }

DEFINE_TREE_UNLINK(WordTree, remove__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__RPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__, deleteFixup__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__)

DEFINE_TREE_ERASE(WordTree, clear__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv, remove__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__RPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__)

DEFINE_TREE_DESTROY(WordTree, __dt__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv, clear__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv)

void deleteFixup__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__(ShapeTree* self, ShapeTree::node* at) { self->balanceErase(at); }

DEFINE_TREE_UNLINK(ShapeTree, remove__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__RPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__, deleteFixup__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__)

DEFINE_TREE_ERASE(ShapeTree, clear__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv, remove__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__RPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__)

DEFINE_TREE_DESTROY(ShapeTree, __dt__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv, clear__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv)

void deleteFixup__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__(EffectTree* self, EffectTree::node* at) { self->balanceErase(at); }

DEFINE_TREE_UNLINK(EffectTree, remove__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__RPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__, deleteFixup__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__)

DEFINE_TREE_ERASE(EffectTree, clear__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv, remove__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__RPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__)

DEFINE_TREE_DESTROY(EffectTree, __dt__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv, clear__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv)

DEFINE_TREE_INSERT(WordTree, const x_std::StringHash, insertNode__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__PQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__)

DEFINE_TREE_INSERT(ShapeTree, const x_std::StringHash, insertNode__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__PQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__)

void insert__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__8iteratorQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__14const_iteratorQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__14const_iterator(x_std::list<Bytes120>* self, x_std::list<Bytes120>::iterator position,
        x_std::list<Bytes120>::iterator first, x_std::list<Bytes120>::iterator last) {
    for (; first != last; ++first)
        self->insert(position, *first);
}

DEFINE_TREE_INSERT(EffectTree, const x_std::StringHash, insertNode__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__PQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__)

void __dt__Q213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__Fv(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

DEFINE_TREE_CLEAR(WordTree, erase__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator, clear__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv)

void __dt__Q213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__Fv(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

DEFINE_TREE_CLEAR(ShapeTree, erase__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator, clear__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv)

void __dt__Q213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__Fv(EffectTree::node* self, int flags) {
    self->~node();
    if (flags & 1)
        __builtin_delete(self);
}

DEFINE_TREE_CLEAR(EffectTree, erase__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FQ313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iterator, clear__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv)

WordTree::iterator begin__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(WordTree* self) { return self->begin(); }

WordTree::iterator end__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(WordTree* self) { return self->end(); }

ShapeTree::iterator end__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv(ShapeTree* self) { return self->end(); }

WordTree::iterator find_nearest__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRC11CStringHashRb(WordTree* self, const x_std::StringHash& key, bool& exists) {
    return self->findNearest(key, exists);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void* allocate_node__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FUi(void*, unsigned int size) {
    if (!x_std::x_std_allocator_function)
        return x_std_allocate(size);
    return x_std::x_std_allocator_function(size);
}

WordTree::node* __ct__Q213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__FRCQ25x_std31pair_C11CStringHash_P8CPartDef_(WordTree::node* self, const WordEntry& value) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree::node(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
InsertResult* make_pair_Q313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator_b___5x_stdFRCQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) InsertResult(where, added);
}

ShapeTree::iterator find_nearest__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHashRb(ShapeTree* self, const x_std::StringHash& key, bool& exists) {
    return self->findNearest(key, exists);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void* allocate_node__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FUi(void*, unsigned int size) {
    if (!x_std::x_std_allocator_function)
        return x_std_allocate(size);
    return x_std::x_std_allocator_function(size);
}

ShapeTree::node* __ct__Q213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__FRCQ25x_std30pair_C11CStringHash_8CEmitDef_(ShapeTree::node* self, const ShapeEntry& value) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) ShapeTree::node(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
InsertResult* make_pair_Q313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator_b___5x_stdFRCQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) InsertResult(where, added);
}

void* __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__(void* data, void* source) {
    ListHeader* self = static_cast<ListHeader*>(data);
    x_std::list<Bytes120>* other = static_cast<x_std::list<Bytes120>*>(source);
    self->init();
    insert__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__8iteratorQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__14const_iteratorQ35x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__14const_iterator(reinterpret_cast<x_std::list<Bytes120>*>(self),
            reinterpret_cast<x_std::list<Bytes120>*>(self)->end(), other->begin(), other->end());
    return self;
}

void __dt__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(void* data, int flags) {
    x_std::list<int>* self = static_cast<x_std::list<int>*>(data);
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

EffectTree::iterator find_nearest__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRC11CStringHashRb(EffectTree* self, const x_std::StringHash& key, bool& exists) {
    return self->findNearest(key, exists);
}

void* x_allocate_char__Q25x_std19allocator_7CEffect_FUi(void*, unsigned int size) {
    if (!x_std::x_std_allocator_function)
        return x_std_allocate(size);
    return x_std::x_std_allocator_function(size);
}

EffectTree::node* __ct__Q213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__FRCQ25x_std29pair_C11CStringHash_7CEffect_(EffectTree::node* self, const EffectEntry& value) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) EffectTree::node(value);
}

InsertResult* make_pair_Q313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iterator_b___5x_stdFRCQ313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) InsertResult(where, added);
}

WordTree* __ct__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std21allocator_P8CPartDef_(WordTree* self, const x_std::tree_allocator& source) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree(source);
}

ShapeTree* __ct__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std20allocator_8CEmitDef_(ShapeTree* self, const x_std::tree_allocator& source) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) ShapeTree(source);
}

EffectTree* __ct__Q25x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRCQ25x_std19less_11CStringHash_RCQ25x_std19allocator_7CEffect_(EffectTree* self, const x_std::tree_allocator& source) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) EffectTree(source);
}

WordTree::iterator find__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRC11CStringHash(WordTree* self, const x_std::StringHash& key) {
    return self->find(key);
}

ShapeTree::iterator find__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHash(ShapeTree* self, const x_std::StringHash& key) { return self->find(key); }

EffectTree::iterator find__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRC11CStringHash(EffectTree* self, const x_std::StringHash& key) {
    return self->find(key);
}

EffectTree::iterator end__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv(EffectTree* self) {
    return self->end();
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
bool IsSet__8CEmitDefCFi(const int* self, int mask) { return (self[2] & mask) != 0; }

void deleteFixup__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__(WordTree* self, WordTree::node* at) { self->balanceErase(at); }

DEFINE_TREE_UNLINK(WordTree, remove__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__RPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__, deleteFixup__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__)

DEFINE_TREE_ERASE(WordTree, clear__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__Fv, remove__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__RPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__)

DEFINE_TREE_DESTROY(WordTree, __dt__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__Fv, clear__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__Fv)

void deleteFixup__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__(WordTree* self, WordTree::node* at) { self->balanceErase(at); }

DEFINE_TREE_UNLINK(WordTree, remove__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__RPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__, deleteFixup__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__)

DEFINE_TREE_ERASE(WordTree, clear__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv, remove__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__RPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__)

DEFINE_TREE_DESTROY(WordTree, __dt__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv, clear__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv)

DEFINE_TREE_INSERT(WordTree, const x_std::StringHash, insertNode__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__PQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__)

DEFINE_TREE_INSERT(WordTree, const x_std::StringHash, insertNode__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__PQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__)

WordTree::iterator find__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__CFRC11CStringHash(WordTree* self, const x_std::StringHash& key) {
    WordTree::outer_iterator found(self->lookUp(key));
    return found;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetFlag__8CPartDefFii(int* self, int mask, int on) {
    if (on)
        self[0] |= mask;
    else
        self[0] &= ~mask;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetFlag__8CEmitDefFii(int* self, int mask, int on) {
    if (on)
        self[2] |= mask;
    else
        self[2] &= ~mask;
}

void __dt__Q213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__Fv(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__Fv(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

DEFINE_TREE_CLEAR(WordTree, erase__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FQ313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iterator, clear__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv)

WordTree::iterator CPartDef__GetPhyRandVelocity(WordTree* self) { return self->begin(); }

WordTree::iterator end__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv(WordTree* self) { return self->end(); }

WordTree::iterator find_nearest__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRC11CStringHashRb(WordTree* self, const x_std::StringHash& key, bool& exists) {
    return self->findNearest(key, exists);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void* allocate_node__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FUi(void*, unsigned int size) {
    if (!x_std::x_std_allocator_function)
        return x_std_allocate(size);
    return x_std::x_std_allocator_function(size);
}

WordTree::node* __ct__Q213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__FRCQ25x_std22pair_C11CStringHash_i_(WordTree::node* self, const WordEntry& value) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree::node(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
InsertResult* make_pair_Q313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) InsertResult(where, added);
}

WordTree::iterator find__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHash(WordTree* self, const x_std::StringHash& key) { return self->find(key); }

WordTree::iterator find_nearest__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHashRb(WordTree* self, const x_std::StringHash& key, bool& exists) {
    return self->findNearest(key, exists);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void* allocate_node__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FUi(void*, unsigned int size) {
    if (!x_std::x_std_allocator_function)
        return x_std_allocate(size);
    return x_std::x_std_allocator_function(size);
}

WordTree::node* __ct__Q213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__FRCQ25x_std32pair_C11CStringHash_P9CGeometry_(WordTree::node* self, const WordEntry& value) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree::node(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
InsertResult* make_pair_Q313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iterator_b___5x_stdFRCQ313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) InsertResult(where, added);
}

WordTree::iterator end__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__CFv(WordTree* self) {
    WordTree::outer_iterator found = WordTree::iterator(self->past);
    return found;
}

WordTree* __ct__Q25x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRCQ25x_std19less_11CStringHash_RCQ25x_std12allocator_i_(WordTree* self, const x_std::tree_allocator& source) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree(source);
}

WordTree* __ct__Q25x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRCQ25x_std19less_11CStringHash_RCQ25x_std22allocator_P9CGeometry_(WordTree* self, const x_std::tree_allocator& source) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree(source);
}

void __dt__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(void* data, int flags) {
    x_std::list<int>* self = static_cast<x_std::list<int>*>(data);
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

unsigned int size__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__CFv(const x_std::list<int>* self) { return self->count; }

void pop_back__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::list<int>* self) { self->pop_back(); }

void push_front__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__FRC7matrix4(x_std::list<Bytes64>* self, const Bytes64& value) { self->push_front(value); }

ListHeader* __ct__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__FRCQ25x_std19allocator_7matrix4_(ListHeader* self) {
    return self->init();
}

x_std::list<int>::iterator begin__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<int>::iterator end__Q25x_std44list_7matrix4_Q25x_std19allocator_7matrix4__Fv(x_std::list<int>* self) { return self->end(); }

void push_back__Q25x_std30list_i_Q25x_std12allocator_i__FRCi(x_std::list<int>* self, const int& value) { self->push_back(value); }

x_std::list<int>::iterator begin__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(x_std::list<int>* self) {
    return self->begin();
}

void* UpdateHighestBitUsed__24CParticleSystemMemoryMapFi(MemoryMap* self) {
    if (!self->IsActive())
        return 0;
    SlotBits& high = self->high;
    int slot = FindBuffer__24CParticleSystemMemoryMapFi(high.first, high.last);
    if (slot < 0)
        return 0;
    if (slot > high.highest) {
        void* end;
        self->LowEnd(end);
        void* limit = self->TopAt(slot + 1);
        if (end > limit) {
            self->low.Shrink();
            self->LowEnd(end);
            if (end > limit)
                return 0;
        }
    }
    self->high.Set(slot, 1);
    return self->TopAt(slot + 1);
}

void clear__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(x_std::vector<Bytes120>* self) { self->clear(); }

void __dt__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__Fv(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUiUiRC15CRenderParticle(x_std::vector<Bytes120>* self, unsigned int index, unsigned int count, const Bytes120& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUi15CRenderParticle(x_std::vector<Bytes120>* self, unsigned int count, const Bytes120& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(self);
    else if (count > length)
        insert__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUiUiRC15CRenderParticle(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void reserve__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUi(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

void insert__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiUiRCQ220CRenderParticleTable14IndexTableType(x_std::vector<Pair>* self, unsigned int index, unsigned int count, const Pair& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiQ220CRenderParticleTable14IndexTableType(x_std::vector<Pair>* self, unsigned int count, const Pair& source) {
    Pair value = source;
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiUiRCQ220CRenderParticleTable14IndexTableType(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

Pair* CRenderParticleTable__SearchForAlternateHashPosition(RenderTable* self, Pair* down) {
    Pair* last = self->first + self->count - 1;
    Pair* up = down;
    for (;;) {
        if (down != self->first)
            --down;
        if (up != last) {
            ++up;
        } else if (down == self->first) {
            down = 0;
            break;
        }
        if (down->first == 0)
            break;
        if (up->first == 0) {
            down = up;
            break;
        }
    }
    return down;
}

void clear__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self) { self->clear(); }

x_std::list<int>::iterator begin__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<int>::iterator end__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self) { return self->end(); }

x_std::vector<int>* __ct__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FRCQ25x_std28allocator_15CRenderParticle_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(x_std::vector<Bytes120>* self, int flags) {
    clear__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

ListHeader* __ct__Q25x_std30list_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(ListHeader* self) { return self->init(); }

void __dt__Q25x_std30list_i_Q25x_std12allocator_i__Fv(x_std::list<int>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

x_std::vector<int>* __ct__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FRCQ25x_std51allocator_Q220CRenderParticleTable14IndexTableType_(x_std::vector<int>* self) { return self->init(); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void insert__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUiUiRC18CRenderSwooshPoint(x_std::vector<Bytes392>* self, unsigned int index, unsigned int count, const Bytes392& value) {
    self->insert(index, count, value);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void resize__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUi18CRenderSwooshPoint(x_std::vector<Bytes392>* self, unsigned int count, const Bytes392& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__Fv(self);
    else if (count > length)
        insert__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUiUiRC18CRenderSwooshPoint(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void deleteFixup__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__(WordTree* self, WordTree::node* at) { self->balanceErase(at); }

DEFINE_TREE_UNLINK(WordTree, remove__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__RPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__, deleteFixup__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__)

DEFINE_TREE_ERASE(WordTree, clear__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv, remove__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__RPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__)

DEFINE_TREE_DESTROY(WordTree, __dt__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv, clear__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv)

DEFINE_TREE_INSERT(WordTree, const x_std::StringHash&, insertNode__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__PQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__)

void __dt__Q213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__Fv(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

WordTree* __ct__Q25x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCQ25x_std14less_P6CLevel_RCQ25x_std12allocator_i_(WordTree* self, const x_std::tree_allocator& source) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree(source);
}

x_std::list<int>::iterator begin__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<int>::iterator end__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self) { return self->end(); }

void push_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCP17CSwooshDefinition(x_std::list<int>* self, const int& value) { self->push_front(value); }

WordTree::iterator find__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevel(WordTree* self, const x_std::StringHash& key) { return self->find(key); }

WordTree::iterator end__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv(WordTree* self) { return self->end(); }

WordTree::iterator find_nearest__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevelRb(WordTree* self, const x_std::StringHash& key, bool& exists) {
    return self->findNearest(key, exists);
}

WordTree::node* __ct__Q213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__FRCQ25x_std17pair_CP6CLevel_i_(WordTree::node* self, const WordEntry& value) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) WordTree::node(value);
}

// Name from the official library, identified by use; not in the PS2 symbols.
InsertResult* make_pair_Q313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iteratorRCb(InsertResult* self, const WordTree::iterator& where, const bool& added) {
    return new (reinterpret_cast<x_std::InPlace*>(self)) InsertResult(where, added);
}

ListHeader* __ct__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCQ25x_std31allocator_P17CSwooshDefinition_(ListHeader* self) { return self->init(); }

bool empty__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__CFv(const x_std::list<int>* self) {
    return self->count == 0;
}

void pop_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self) { self->pop_front(); }

void __dt__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

int* front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(x_std::list<int>* self) {
    return &static_cast<x_std::list<int>::node*>(static_cast<void*>(self->root.next))->value;
}

void __dt__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<SwooshPoint>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

x_std::list<int>::iterator begin__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self) {
    return self->begin();
}

x_std::list<int>::iterator end__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self) {
    return self->end();
}

unsigned int size__Q25x_std46list_8CPosType_Q25x_std20allocator_CFv(const x_std::list<int>* self) {
    return self->count;
}

x_std::list<int>::iterator erase__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__FQ35x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__8iterator(x_std::list<int>* self, x_std::list<int>::iterator position) {
    return self->eraseLink(position.position);
}

ListHeader* __ct__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__FRCQ25x_std20allocator_8CPosType_(ListHeader* self) { return self->init(); }

x_std::list<int>::iterator end__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<int>* self) { return self->end(); }

int* back__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<int>* self) {
    return &static_cast<x_std::list<int>::node*>(static_cast<void*>(self->root.previous))->value;
}

void PushPoint__7CSwooshFRQ25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__R8CPosType(x_std::list<Bytes120>* self, const Bytes120& value) {
    self->push_back(value);
}

x_std::list<int>::iterator begin__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<SwooshPoint>::iterator erase__Q25x_std46list_8CPosType_Q25x_std20allocator_8CPosType__FQ35x_std46list_8CPosType_Q25x_std20allocator_8CPosType__8iterator(x_std::list<SwooshPoint>* self,
        x_std::list<SwooshPoint>::iterator position) {
    return self->eraseLink(position.position);
}

void UNREF__FRC8CPosType() {}

ListHeader* __ct__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__FRCQ25x_std20allocator_P7CSwoosh_(ListHeader* self) { return self->init(); }

bool empty__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__CFv(const x_std::list<int>* self) { return self->count == 0; }

void pop_front__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self) { self->pop_front(); }

void __dt__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

int* front__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__Fv(x_std::list<int>* self) {
    return &static_cast<x_std::list<int>::node*>(static_cast<void*>(self->root.next))->value;
}

void push_back__Q25x_std46list_P7CSwoosh_Q25x_std20allocator_P7CSwoosh__FRCP7CSwoosh(x_std::list<int>* self, const int& value) { self->push_back(value); }

bool GetCallback__42TResourceManager_Q24Anim15CSkeletonStream_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data) {
    RequestIterator it = findRequest(self->requests.root.next, &self->requests.root, index);
    if (it.position == self->requests.end().position)
        return false;
    *callback = (*it).callback;
    *data = (*it).data;
    self->requests.erase(it.position);
    return true;
}

void clear__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__Fv(x_std::vector<ResourceEntry>* self) { self->clear(); }

TableParts* __ct__42TResourceManager_Q24Anim15CSkeletonStream_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive) {
    self->table = __vt__42TResourceManager_Q24Anim15CSkeletonStream_;
    new (reinterpret_cast<x_std::InPlace*>(self)) TableStart(loader, receive);
    reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&self->entries, count);
    emptyFront(&self->requests);
    self->word48 = 0;
    emptyFront(&self->paks);
    self->pakBytes = 0;
    return self;
}

void __dt__42TResourceManager_Q24Anim15CSkeletonStream_Fv(TableParts* self, int flags) {
    self->table = __vt__42TResourceManager_Q24Anim15CSkeletonStream_;
    for (unsigned int i = 0; i < self->entries.size(); ++i) {
        ResourceEntry& entry = self->entries.first[i];
        if (!entry.Is(kResourceFailed)) {
            while (entry.references != 0)
                self->whole()->Release(i);
        }
    }
    emptyFront(&self->requests);
    x_std::list<ResourcePak*>* paks = &self->paks;
    while (paks->count != 0) {
        delete paks->back();
        self->paks.pop_back();
    }
    self->requests.clear();
    self->paks.clear();
    clear__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__Fv(&self->entries);
    x_std::deallocate(self->entries.first);
    if (flags & 1)
        __builtin_delete(self);
}

bool empty__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___CFv(const x_std::list<int>* self) { return self->count == 0; }

void pop_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(x_std::list<int>* self) { self->pop_back(); }

void push_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__FRCUi(x_std::list<int>* self, const int& value) { self->push_back(value); }

int* top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(x_std::list<int>* self) {
    return &static_cast<x_std::list<int>::node*>(static_cast<void*>(self->root.previous))->value;
}

void SetLoadedStatus__42TResourceManager_Q24Anim15CSkeletonStream_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8) {
    ResourceEntry& entry = self->Entry(index);
    entry.state = state;
    entry.word8 = word8;
    if (self->words44[1])
        reinterpret_cast<void (*)(unsigned int)>(self->words44[1])(index);
    void (*callback)(void*) = 0;
    void* data = 0;
    while (GetCallback__42TResourceManager_Q24Anim15CSkeletonStream_FUiPPFPv_vPPv(self, index, &callback, &data))
        callback(data);
}

void HandleObjectDeletion__42TResourceManager_Q24Anim15CSkeletonStream_FUi() {}

void _RegisterPAKResource__42TResourceManager_Q24Anim15CSkeletonStream_FUiPQ24Anim15CSkeletonStreamP12CPAKFileData(ResourceTable* self, unsigned int hash, unsigned int state, ResourcePak* pak) {
    ResourceEntry local;
    ResourceEntry& entry = local;
    entry.references = 0;
    entry.state = state;
    entry.word8 = 0;
    entry.hash = hash;
    entry.pak = 0;
    ++entry.references;
    int index = ResourceSystem_FindEmptySlot__FRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(self);
    entry.pak = pak;
    if (index == -1) {
        if (self->entries.capacity <= self->entries.last)
            reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&self->entries, self->entries.size() + 1);
        self->entries.append(entry);
    } else {
        self->At(index) = entry;
    }
}

int LoadAndParsePAKFile__42TResourceManager_Q24Anim15CSkeletonStream_FPcUiUi() { return 0; }

void __dt__12CPAKFileDataFv(const void** self, int flags) {
    self[5] = __vt__12CPAKFileData;
    if (flags & 1)
        __builtin_delete(self);
}

bool GetCallback__38TResourceManager_18CGeometryResources_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data) {
    RequestIterator it = findRequest(self->requests.root.next, &self->requests.root, index);
    if (it.position == self->requests.end().position)
        return false;
    *callback = (*it).callback;
    *data = (*it).data;
    self->requests.erase(it.position);
    return true;
}

TableParts* __ct__38TResourceManager_18CGeometryResources_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive) {
    self->table = __vt__38TResourceManager_18CGeometryResources_;
    new (reinterpret_cast<x_std::InPlace*>(self)) TableStart(loader, receive);
    reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&self->entries, count);
    emptyFront(&self->requests);
    self->word48 = 0;
    emptyFront(&self->paks);
    self->pakBytes = 0;
    return self;
}

void __dt__38TResourceManager_18CGeometryResources_Fv(TableParts* self, int flags) {
    self->table = __vt__38TResourceManager_18CGeometryResources_;
    for (unsigned int i = 0; i < self->entries.size(); ++i) {
        ResourceEntry& entry = self->entries.first[i];
        if (!entry.Is(kResourceFailed)) {
            while (entry.references != 0)
                self->whole()->Release(i);
        }
    }
    emptyFront(&self->requests);
    x_std::list<ResourcePak*>* paks = &self->paks;
    while (paks->count != 0) {
        delete paks->back();
        self->paks.pop_back();
    }
    self->requests.clear();
    self->paks.clear();
    clear__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__Fv(&self->entries);
    x_std::deallocate(self->entries.first);
    if (flags & 1)
        __builtin_delete(self);
}

DEFINE_RESOURCE_NAMED(EntryHandle, ReserveResource__38TResourceManager_18CGeometryResources_FPCc)

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
DEFINE_RESOURCE_READ(LoadFile__38TResourceManager_18CGeometryResources_FUiPCc, lbl_80266400)

void SetLoadedStatus__38TResourceManager_18CGeometryResources_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8) {
    ResourceEntry& entry = self->Entry(index);
    entry.state = state;
    entry.word8 = word8;
    if (self->words44[1])
        reinterpret_cast<void (*)(unsigned int)>(self->words44[1])(index);
    void (*callback)(void*) = 0;
    void* data = 0;
    while (GetCallback__38TResourceManager_18CGeometryResources_FUiPPFPv_vPPv(self, index, &callback, &data))
        callback(data);
}

void HandleObjectDeletion__38TResourceManager_18CGeometryResources_FUi() {}

int LoadAndParsePAKFile__38TResourceManager_18CGeometryResources_FPcUiUi() { return 0; }

ListHeader* __ct__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ25x_std49allocator_Q224CGeometryResourceManager9CArgsLink_(ListHeader* self) { return self->init(); }

void clear__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self) { self->clear(); }

void __dt__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* __ct__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__FRCQ25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink_(ListHeader* self) { return self->init(); }

void clear__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(x_std::list<int>* self) { self->clear(); }

void __dt__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(x_std::list<int>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

void Preload__38TResourceManager_18CGeometryResources_FUiPCcb(ResourceTable* self, unsigned int index, const char* source, int async) {
    ResourceEntry& entry = self->Entry(index);
    if (entry.Is(kResourceUnloaded) || !entry.IsPending())
        return;
    entry.state = kResourceUnloaded;
    if (!async)
        self->Load(index, source);
    else
        _STDIO_AsyncLoad(source, self->words44[0], index, 0, -1);
}

x_std::list<int>::iterator begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<int>::iterator end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(x_std::list<int>* self) { return self->end(); }

ListStep<int> find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(ListStep<int> first, ListStep<int> last, IntValue value) {
    x_std::list<int>::link* end = last.position;
    const int wanted = value.value;
    for (; stepDiffers(first, end); ++first) {
        if (*first == wanted)
            break;
    }
    return first;
}

void push_back__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ224CGeometryResourceManager9CArgsLink(x_std::list<ResourceRequest>* self, const ResourceRequest& value) {
    typedef x_std::list<ResourceRequest> List;
    List::node* entry = self->newNode();
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) ResourceRequest(value);
    List::link* position = &self->root;
    List::link* previous = position->previous;
    previous->next = &entry->links;
    entry->links.previous = previous;
    position->previous = &entry->links;
    entry->links.next = position;
    ++self->count;
}

x_std::list<int>::iterator erase__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator(x_std::list<int>* self, x_std::list<int>::iterator position) {
    return self->eraseLink(position.position);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void reserve__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FUi(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

void __dt__14CMemoryManagerFv(BlockList* self, int flags) {
    self->table = reinterpret_cast<int>(__vt__14CMemoryManager);
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(self);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(self, 2);
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__15CMainHeapMemMgrFv(BlockList* self, int flags) {
    self->table = reinterpret_cast<int>(__vt__14CMemoryManager);
    self->retry = 0;
    self->argument = 0;
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(self);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(self, 2);
    if (flags & 1)
        __builtin_delete(self);
}

int AllocateMemory__15CMainHeapMemMgrFUiPCci(BlockList* list, int size, const char* name, int line) {
    UNREF__FRCi(line);
    UNREF__FRCPCc(name);
    for (;;) {
        int block = x_fn_malloc__FiPCci(size, name, line);
        if (block)
            return block;
        if (!list->retry)
            return 0;
        list->retry(list, list->argument, size);
    }
}

void FreeMemory__15CMainHeapMemMgrFUi(void*, void* block) { x_free__FPv(block); }

int Defragment__15CMainHeapMemMgrFv() { return 0; }

int LookUp__15CMainHeapMemMgrCFUi(void*, int size) { return size; }

void CMainHeapMemMgr__Report() { x_printf__FPCce(lbl_8026644C); }

void __dt__17CAuxMemoryManagerFv(BlockList* self, int flags) {
    self->table = reinterpret_cast<int>(__vt__14CMemoryManager);
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(self);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(self, 2);
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void CopyIn__17CAuxMemoryManagerFPvPCvi(void*, void* to, const void* from, int size) { x_memcpy_pointer(to, from, size); }

// Name INFERRED (not recovered): describes what the code does.
void CopyOut__17CAuxMemoryManagerFPvPCvi(void*, void* to, const void* from, int size) { x_memcpy_pointer(to, from, size); }

// Name INFERRED (not recovered): describes what the code does.
void __dt__25CMainHeapAuxMemoryManagerFv(BlockPool* self, int flags) {
    self->large.table = reinterpret_cast<int>(lbl_802AA7B0);
    self->table = reinterpret_cast<int>(lbl_802AA7F0);
    BlockList* large = &self->large;
    large->table = reinterpret_cast<int>(__vt__14CMemoryManager);
    large->retry = 0;
    large->argument = 0;
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(large);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(large, 2);
    self->table = reinterpret_cast<int>(__vt__14CMemoryManager);
    x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(self);
    __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(self, 2);
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void FreeMemory__25CMainHeapAuxMemoryManagerFUi(void*, void* block) { x_free__FPv(block); }

// Name INFERRED (not recovered): describes what the code does.
int Defragment__25CMainHeapAuxMemoryManagerFv() { return 0; }

// Name INFERRED (not recovered): describes what the code does.
int LookUp__25CMainHeapAuxMemoryManagerCFUi(void*, int size) { return size; }

// Name INFERRED (not recovered): describes what the code does.
void Report__25CMainHeapAuxMemoryManagerCFv() { x_printf__FPCce(lbl_8026644C); }

// Name INFERRED (not recovered): describes what the code does.
int AllocateMemory__25CMainHeapAuxMemoryManagerFUiPCci(char* self, int size, const char* name, int line) {
    BlockList* list = reinterpret_cast<BlockList*>(self + 24);
    UNREF__FRCi(line);
    UNREF__FRCPCc(name);
    for (;;) {
        int block = x_fn_malloc__FiPCci(size, name, line);
        if (block)
            return block;
        if (!list->retry)
            return 0;
        list->retry(list, list->argument, size);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void TryAllocate__25CMainHeapAuxMemoryManagerFUiPCci(ResourceLoader* self) { self->Slot2(); }

void __dt__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(x_std::list<int>* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(ListHeader* self) { return self->init(); }

void x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(x_std::list<int>* self) {
    while (self->count != 0)
        self->pop_back();
}

// Name INFERRED (not recovered): describes what the code does.
x_std::vector<int>* __ct__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRCQ25x_std19allocator_7AgePair_(x_std::vector<int>* self) { return self->init(); }

// Name INFERRED (not recovered): describes what the code does.
void pop_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__Fv(x_std::vector<Pair>* self) { self->pop_back(); }

// Name INFERRED (not recovered): describes what the code does.
void push_back__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FRC7AgePair(x_std::vector<Pair>* self, const Pair& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std46vector_7AgePair_Q25x_std19allocator_7AgePair__FUi(self, self->size() + 1);
    self->append(value);
}

// Name INFERRED (not recovered): describes what the code does.
LinkedList* __ct__15MemoryBlockListFv(LinkedList* self) {
    self->count = 0;
    self->head = 0;
    self->tail = 0;
    return self;
}

// Name INFERRED (not recovered): describes what the code does.
void push_front__15MemoryBlockListFP11MemoryBlock(LinkedList* self, LinkedNode* node) {
    node->next = self->head;
    if (self->head)
        self->head->previous = node;
    else
        self->tail = node;
    self->head = node;
    ++self->count;
}

// Name INFERRED (not recovered): describes what the code does.
void erase__15MemoryBlockListFP11MemoryBlock(LinkedList* self, LinkedNode* node) {
    if (node == self->head) {
        self->head = node->next;
        if (self->head)
            self->head->previous = 0;
        else
            self->tail = 0;
    } else if (node == self->tail) {
        self->tail = node->previous;
        self->tail->next = 0;
    } else {
        node->previous->next = node->next;
        node->next->previous = node->previous;
    }
    node->next = 0;
    node->previous = 0;
    --self->count;
}

void UNREF__FRC14CMemoryManager() {}

// Name INFERRED (not recovered): describes what the code does.
void UNREF__FRCPv() {}

bool GetCallback__40TResourceManager_Q25Morph12CMorphStream_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data) {
    RequestIterator it = findRequest(self->requests.root.next, &self->requests.root, index);
    if (it.position == self->requests.end().position)
        return false;
    *callback = (*it).callback;
    *data = (*it).data;
    self->requests.erase(it.position);
    return true;
}

TableParts* __ct__40TResourceManager_Q25Morph12CMorphStream_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive) {
    self->table = __vt__40TResourceManager_Q25Morph12CMorphStream_;
    new (reinterpret_cast<x_std::InPlace*>(self)) TableStart(loader, receive);
    reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&self->entries, count);
    emptyFront(&self->requests);
    self->word48 = 0;
    emptyFront(&self->paks);
    self->pakBytes = 0;
    return self;
}

void __dt__40TResourceManager_Q25Morph12CMorphStream_Fv(TableParts* self, int flags) {
    self->table = __vt__40TResourceManager_Q25Morph12CMorphStream_;
    for (unsigned int i = 0; i < self->entries.size(); ++i) {
        ResourceEntry& entry = self->entries.first[i];
        if (!entry.Is(kResourceFailed)) {
            while (entry.references != 0)
                self->whole()->Release(i);
        }
    }
    emptyFront(&self->requests);
    x_std::list<ResourcePak*>* paks = &self->paks;
    while (paks->count != 0) {
        delete paks->back();
        self->paks.pop_back();
    }
    self->requests.clear();
    self->paks.clear();
    clear__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__Fv(&self->entries);
    x_std::deallocate(self->entries.first);
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void __dt__Q25Morph12CMorphStreamFv(SlotOwner* self, int flags) {
    self->table = lbl_802AA9C8;
    delete[] self->data;
    self->data = 0;
    delete[] self->slots;
    self->slots = 0;
    __dt__12MorphPtr_Uc_Fv(&self->array32, 2);
    __dt__11MorphPtr_i_Fv(&self->array28, 2);
    if (flags & 1)
        __builtin_delete(self);
}

int* __ct__11MorphPtr_i_Fv(int* self) {
    *self = 0;
    return self;
}

int* __ct__12MorphPtr_Uc_Fv(int* self) {
    *self = 0;
    return self;
}

void SetLoadedStatus__40TResourceManager_Q25Morph12CMorphStream_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8) {
    ResourceEntry& entry = self->Entry(index);
    entry.state = state;
    entry.word8 = word8;
    if (self->words44[1])
        reinterpret_cast<void (*)(unsigned int)>(self->words44[1])(index);
    void (*callback)(void*) = 0;
    void* data = 0;
    while (GetCallback__40TResourceManager_Q25Morph12CMorphStream_FUiPPFPv_vPPv(self, index, &callback, &data))
        callback(data);
}

void HandleObjectDeletion__40TResourceManager_Q25Morph12CMorphStream_FUi() {}

int LoadAndParsePAKFile__40TResourceManager_Q25Morph12CMorphStream_FPcUiUi() { return 0; }

void __dt__11MorphPtr_i_Fv(char** self, int flags) {
    delete[] *self;
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__12MorphPtr_Uc_Fv(char** self, int flags) {
    delete[] *self;
    if (flags & 1)
        __builtin_delete(self);
}

void UNREF__FRCPc() {}

Pair* erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FP26TResourceHandle_8x_bitmap_(x_std::vector<Pair>* self, Pair* position) {
    erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUiUi(self, position - self->first, 1);
    return position;
}

Pair* erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FP37TResourceHandle_18CGeometryResources_(x_std::vector<Pair>* self, Pair* position) {
    erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FUiUi(self, position - self->first, 1);
    return position;
}

Pair* erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FP41TResourceHandle_Q24Anim15CSkeletonStream_(x_std::vector<Pair>* self, Pair* position) {
    erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(self, position - self->first, 1);
    return position;
}

bool GetCallback__27TResourceManager_8x_bitmap_FUiPPFPv_vPPv(ResourceTable* self, unsigned int index, void (**callback)(void*), void** data) {
    RequestIterator it = findRequest(self->requests.root.next, &self->requests.root, index);
    if (it.position == self->requests.end().position)
        return false;
    *callback = (*it).callback;
    *data = (*it).data;
    self->requests.erase(it.position);
    return true;
}

TableParts* __ct__27TResourceManager_8x_bitmap_FR14CMemoryManagerUiPFPCvUiPv_v(TableParts* self, void* loader, unsigned int count, void* receive) {
    self->table = __vt__27TResourceManager_8x_bitmap_;
    new (reinterpret_cast<x_std::InPlace*>(self)) TableStart(loader, receive);
    reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&self->entries, count);
    emptyFront(&self->requests);
    self->word48 = 0;
    emptyFront(&self->paks);
    self->pakBytes = 0;
    return self;
}

void __dt__27TResourceManager_8x_bitmap_Fv(TableParts* self, int flags) {
    self->table = __vt__27TResourceManager_8x_bitmap_;
    for (unsigned int i = 0; i < self->entries.size(); ++i) {
        ResourceEntry& entry = self->entries.first[i];
        if (!entry.Is(kResourceFailed)) {
            while (entry.references != 0)
                self->whole()->Release(i);
        }
    }
    emptyFront(&self->requests);
    x_std::list<ResourcePak*>* paks = &self->paks;
    while (paks->count != 0) {
        delete paks->back();
        self->paks.pop_back();
    }
    self->requests.clear();
    self->paks.clear();
    clear__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__Fv(&self->entries);
    x_std::deallocate(self->entries.first);
    if (flags & 1)
        __builtin_delete(self);
}

void SetLoadedStatus__27TResourceManager_8x_bitmap_FUiUiUi(ResourceTable* self, unsigned int index, unsigned int state, int word8) {
    ResourceEntry& entry = self->Entry(index);
    entry.state = state;
    entry.word8 = word8;
    if (self->words44[1])
        reinterpret_cast<void (*)(unsigned int)>(self->words44[1])(index);
    void (*callback)(void*) = 0;
    void* data = 0;
    while (GetCallback__27TResourceManager_8x_bitmap_FUiPPFPv_vPPv(self, index, &callback, &data))
        callback(data);
}

void HandleObjectDeletion__27TResourceManager_8x_bitmap_FUi() {}

void _RegisterPAKResource__27TResourceManager_8x_bitmap_FUiP8x_bitmapP12CPAKFileData(ResourceTable* self, unsigned int hash, unsigned int state, ResourcePak* pak) {
    ResourceEntry local;
    ResourceEntry& entry = local;
    entry.references = 0;
    entry.state = state;
    entry.word8 = 0;
    entry.hash = hash;
    entry.pak = 0;
    ++entry.references;
    int index = ResourceSystem_FindEmptySlot__FRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(self);
    entry.pak = pak;
    if (index == -1) {
        if (self->entries.capacity <= self->entries.last)
            reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&self->entries, self->entries.size() + 1);
        self->entries.append(entry);
    } else {
        self->At(index) = entry;
    }
}

int LoadAndParsePAKFile__27TResourceManager_8x_bitmap_FPcUiUi() { return 0; }

void insert__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUiRCUi(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUi(x_std::vector<int>* self, unsigned int count,
        int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUiRCUi(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void insert__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUiPCUi(x_std::vector<int>* self, unsigned int index, unsigned int count, const int* values) {
    self->insertRange(index, count, values);
}

void assign__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FPCUiPCUi(x_std::vector<int>* self, const int* first,
        const int* last) {
    self->clear();
    if (last > first)
        insert__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUiUiPCUi(self, 0, last - first, first);
}

void clear__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(x_std::vector<float>* self) { self->clear(); }

WordVector* __ct__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCQ25x_std34vector_Ui_Q25x_std13allocator_Ui__(WordVector* self, const WordVector& other) {
    self->word0 = other.word0;
    self->first = 0;
    self->last = 0;
    self->capacity = 0;
    reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(reinterpret_cast<x_std::vector<int>*>(self), other.last - other.first);
    assign__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FPCUiPCUi(reinterpret_cast<x_std::vector<int>*>(self),
            other.first, other.last);
    return self;
}

void swap__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRQ25x_std34vector_Ui_Q25x_std13allocator_Ui__(WordVector* self, WordVector& other) {
    int* held = self->first;
    self->first = other.first;
    other.first = held;
    held = self->last;
    self->last = other.last;
    other.last = held;
    held = self->capacity;
    self->capacity = other.capacity;
    other.capacity = held;
}

void clear__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__Fv(x_std::vector<Bytes56>* self) { self->clear(); }

void insert__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FUiUiRCQ25CFont6CEntry(x_std::vector<Bytes56>* self, unsigned int index, unsigned int count, const Bytes56& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FUiQ25CFont6CEntry(x_std::vector<Bytes56>* self, unsigned int count, const Bytes56& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__Fv(self);
    else if (count > length)
        insert__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FUiUiRCQ25CFont6CEntry(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

x_std::vector<int>* __ct__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__FRCQ25x_std26allocator_Q25CFont6CEntry_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__Fv(x_std::vector<Bytes56>* self, int flags) {
    clear__Q25x_std60vector_Q25CFont6CEntry_Q25x_std26allocator_Q25CFont6CEntry__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void pushCurrentNode__3IffFv(Iff* self) {
    self->stack[self->depth] = self->current;
    ++self->depth;
    if (self->depth > 255)
        Fatal__FPCce(lbl_80267218, self->depth, 256, self->name);
}

unsigned int stringToU32__3IffFPCc(const char* text) {
    unsigned int value = 0;
    if (text[0]) {
        value = text[0] << 24;
        if (text[1]) {
            value |= (text[1] << 16) & 0xFF0000;
            if (text[2]) {
                value |= (text[2] << 8) & 0xFF00;
                if (text[3])
                    value |= text[3] & 0xFF;
            }
        }
    }
    return ToBigEndian__FUi(value);
}

void exitForm__3IffFv(Iff* self) {
    --self->depth;
    if (self->depth >= 0)
        self->current = self->nodes[self->stack[self->depth]].parent;
    else
        Fatal__FPCce(lbl_80267238, self->depth, 256, self->name);
}

// Name INFERRED (not recovered): describes what the code does.
unsigned int ToBigEndian__FUi(unsigned int value) { return value; }

void __dt__Q25x_std90vector_Q26CActor19CUpdateFunctionInfo_Q25x_std41allocator_Q26CActor19CUpdateFunctionInfo__Fv(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std90vector_Q26CActor19CUpdateFunctionInfo_Q25x_std41allocator_Q26CActor19CUpdateFunctionInfo__FUi(x_std::vector<Pair>* self, unsigned int count) {
    self->reserve(count);
}

void insert__Q25x_std90vector_Q26CActor19CUpdateFunctionInfo_Q25x_std41allocator_Q26CActor19CUpdateFunctionInfo__FUiUiRCQ26CActor19CUpdateFunctionInfo(x_std::vector<Pair>* self, unsigned int index, unsigned int count, const Pair& value) {
    self->insert(index, count, value);
}

void __dt__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__Fv(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FUi(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void reserve__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FUi(x_std::vector<ActorLink>* self, unsigned int count) {
    ActorLink* oldFirst = self->first;
    unsigned int space = static_cast<unsigned int>(self->capacity - oldFirst);
    if (space >= count)
        return;
    ActorLink* oldLast = self->last;
    unsigned int size = count;
    if (size < 10)
        size = 10;
    count = size;
    count = larger(count, space + space);
    ActorLink* newFirst = self->allocateItems(count);
    ActorLink* newLast = newFirst + (oldLast - oldFirst);
    self->capacity = newFirst + count;
    self->first = newFirst;
    self->last = newLast;
    for (ActorLink *to = newFirst, *from = oldFirst; to < newLast; ++to, ++from)
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) ActorLink(*from);
    for (ActorLink* item = oldFirst; item < oldLast; ++item)
        item->~ActorLink();
    x_std::deallocate(oldFirst);
}

ActorLink* erase__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FP17safe_ptr_6CActor_(x_std::vector<ActorLink>* self, ActorLink* position) {
    return self->erase(position);
}

void erase__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUi(x_std::vector<TwoNames>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void insert__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUiRC25CAnimationStreamFileNames(x_std::vector<TwoNames>* self, unsigned int index, unsigned int count, const TwoNames& value) {
    self->insert(index, count, value);
}

// Turns about z, then x, then y. The constants belong to an earlier file.
void __ct__10quaternionFRC7radian3(Quaternion* self, const Radian3& angles) {
    const float half = lbl_80267B9C;
    float sineZ, cosineZ;
    x_sincos__FfRfRf(angles.z * half, sineZ, cosineZ);
    const float zero = lbl_80267BA0;
    turnBy(*self, zero, zero, sineZ, cosineZ);
    float sineX, cosineX;
    x_sincos__FfRfRf(angles.x * half, sineX, cosineX);
    turnBy(*self, sineX, zero, zero, cosineX);
    float sineY, cosineY;
    x_sincos__FfRfRf(angles.y * half, sineY, cosineY);
    turnBy(*self, zero, sineY, zero, cosineY);
}
}
