// Retail text 0x800865E4..0x800870E8.
// INFERRED: the file name, from the class.
struct x_std_PlacementNewDummy;
void* operator new(unsigned int, x_std_PlacementNewDummy*);

struct XString {
    const char* data;
};

struct CStringHash;
extern "C" {
void __as__11CStringHashFPCc(CStringHash*, const char*);
CStringHash* __as__11CStringHashFRCQ25x_std6string(CStringHash*, const XString*);
}

struct CStringHash {
    unsigned int hash;
    inline CStringHash() {}
    inline CStringHash(const char* s) { __as__11CStringHashFPCc(this, s); }
    inline void operator=(const XString& s) { __as__11CStringHashFRCQ25x_std6string(this, &s); }
};

struct vector3 {
    float x;
    float y;
    float z;
    inline vector3() {}
    inline vector3(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};

struct matrix4 {
    float m[4][4];
    inline void Identity(float zero, float one) {
        m[3][2] = zero;
        m[3][1] = zero;
        m[3][0] = zero;
        m[2][3] = zero;
        m[2][1] = zero;
        m[2][0] = zero;
        m[1][3] = zero;
        m[1][2] = zero;
        m[1][0] = zero;
        m[0][3] = zero;
        m[0][2] = zero;
        m[0][1] = zero;
        m[3][3] = one;
        m[2][2] = one;
        m[1][1] = one;
        m[0][0] = one;
    }
};

struct CPartDef {
    unsigned int unk00;
    CStringHash hash; // 0x04
};

struct CEmitDef {
    double raw[24]; // align 8, size 192 (0xC0); CStringHash key at offset 0
};

struct CEffectItemList {
    unsigned int words[5]; // 20 bytes
    inline CEffectItemList() {}
    CEffectItemList(const CEffectItemList&);
    ~CEffectItemList();
};

struct CEffect {
    CStringHash key;       // 0x00
    unsigned int unk04;    // 0x04
    CEffectItemList items; // 0x08..0x1B (20 bytes)
    float unk1C;           // 0x1C -> sizeof == 0x20 (32)
    inline CEffect() {}
    inline CEffect(const CEffect& o) : key(o.key), unk04(o.unk04), items(o.items), unk1C(o.unk1C) {}
};

struct CEffectItem {
    CPartDef* partDef; // 0x00
    CEmitDef* emitDef; // 0x04
    int hasMatrix;     // 0x08
    int pad0C;         // 0x0C
    matrix4 mat;       // 0x10..0x4F (64 bytes)
    vector3 v1;        // 0x50..0x5B (12 bytes)
    vector3 v2;        // 0x5C..0x67 (12 bytes)
    vector3 v3;        // 0x68..0x73 (12 bytes) -> sizeof == 0x74 (116)

    inline CEffectItem(CPartDef* p, CEmitDef* e, int hm, const matrix4& m,
                       vector3 a, vector3 b, vector3 c) {
        partDef = p;
        emitDef = e;
        hasMatrix = hm;
        mat = m;
        v1 = a;
        v2 = b;
        v3 = c;
    }
};

struct PartDefPair {
    CStringHash first; // 0x00
    CPartDef* second;  // 0x04 -> sizeof == 0x08
};

struct PartDefNode {
    PartDefNode* left;   // 0x00
    PartDefNode* right;  // 0x04
    PartDefNode* parent; // 0x08
    PartDefPair value;   // 0x0C..0x13
    int color;           // 0x14 -> sizeof == 0x18 (24)
    PartDefNode(const PartDefPair&);
    ~PartDefNode();
};

struct PartDefTree {
    unsigned char pad00[8];
    PartDefNode* nil;   // 0x08
    unsigned char pad0C[48];
    unsigned int count; // 0x3C -> sizeof == 0x40 (64)
};

struct UninitTag {};
struct PartDefIter {
    PartDefNode* node;
    PartDefTree* tree;
    inline PartDefIter() : node(0), tree(0) {}
    inline PartDefIter(UninitTag) {}
    inline PartDefIter(PartDefNode* n, PartDefTree* t) : node(n), tree(t) {}
    inline PartDefIter(const PartDefIter& o) : node(o.node), tree(o.tree) {}
    inline int operator!=(const PartDefIter& o) const { return (o.node != node) ? 1 : 0; }
    inline void next() {
        if (node->right != tree->nil) {
            node = node->right;
            while (node->left != tree->nil)
                node = node->left;
        } else {
            PartDefNode* p = node->parent;
            while (p != tree->nil && node == p->right) {
                node = p;
                p = p->parent;
            }
            node = p;
        }
    }
};

struct PartDefInsertRet {
    PartDefIter first;
    int second;
    inline PartDefInsertRet() {}
    inline PartDefInsertRet(const PartDefIter& it, int ok) : first(it), second(ok) {}
};

struct EmitDefPair {
    CStringHash first; // 0x00
    unsigned int pad;  // 0x04
    CEmitDef second;   // 0x08..0xC7 -> align 8, sizeof == 0xC8 (200)
    EmitDefPair() {}
    EmitDefPair(const CEmitDef& e) : first(*reinterpret_cast<const CStringHash*>(&e)), second(e) {}
};

struct EmitDefNode {
    EmitDefNode* left;   // 0x00
    EmitDefNode* right;  // 0x04
    EmitDefNode* parent; // 0x08
    unsigned int pad0C;  // 0x0C
    EmitDefPair value;   // 0x10..0xD7
    int color;           // 0xD8
    unsigned int padDC;  // 0xDC -> align 8, sizeof == 0xE0 (224)
    EmitDefNode(const EmitDefPair&);
    ~EmitDefNode();
};

struct EmitDefTree {
    unsigned char pad00[260];
    unsigned int count; // 0x104 -> sizeof == 0x108 (264)
};

struct EmitDefIter {
    EmitDefNode* node;
    EmitDefTree* tree;
    inline EmitDefIter() : node(0), tree(0) {}
    inline EmitDefIter(UninitTag) {}
    inline EmitDefIter(EmitDefNode* n, EmitDefTree* t) : node(n), tree(t) {}
    inline EmitDefIter(const EmitDefIter& o) : node(o.node), tree(o.tree) {}
    inline int operator!=(const EmitDefIter& o) const { return (o.node != node) ? 1 : 0; }
};

struct EmitDefInsertRet {
    EmitDefIter first;
    int second;
    inline EmitDefInsertRet() {}
    inline EmitDefInsertRet(const EmitDefIter& it, int ok) : first(it), second(ok) {}
};

struct EffectPair {
    CStringHash first; // 0x00
    CEffect second;    // 0x04..0x23 -> sizeof == 0x24 (36)
    inline EffectPair(const CStringHash& k, const CEffect& e) : first(k), second(e) {}
};

struct EffectNode {
    EffectNode* left;   // 0x00
    EffectNode* right;  // 0x04
    EffectNode* parent; // 0x08
    EffectPair value;   // 0x0C..0x2F
    int color;          // 0x30 -> sizeof == 0x34 (52)
    EffectNode(const EffectPair&);
    ~EffectNode();
};

struct EffectTree {
    unsigned char pad00[88];
    unsigned int count; // 0x58 -> sizeof == 0x5C (92)
};

struct EffectIter {
    EffectNode* node;
    EffectTree* tree;
    inline EffectIter() : node(0), tree(0) {}
    inline EffectIter(UninitTag) {}
    inline EffectIter(EffectNode* n, EffectTree* t) : node(n), tree(t) {}
    inline EffectIter(const EffectIter& o) : node(o.node), tree(o.tree) {}
    inline int operator!=(const EffectIter& o) const { return (o.node != node) ? 1 : 0; }
};

struct EffectInsertRet {
    EffectIter first;
    int second;
    inline EffectInsertRet() {}
    inline EffectInsertRet(const EffectIter& it, int ok) : first(it), second(ok) {}
};

struct TrailingPair {
    int a;
    int b;
    inline TrailingPair() {
        a = 0;
        b = 0;
    }
};

struct CEffectSysData {
    PartDefTree partDefs; // 0x000..0x03F (64)
    EmitDefTree emitDefs; // 0x040..0x147 (264)
    EffectTree effects;   // 0x148..0x1A3 (92)
    int unk1A4;           // 0x1A4 (420)
    int unk1A8;           // 0x1A8 (424)
    TrailingPair unk1AC;  // 0x1AC..0x1B3 (428..435)
};

template <class T> static inline void x_construct(T* p, const T& v) { new (reinterpret_cast<x_std_PlacementNewDummy*>(p)) T(v); }
struct PartDefInsertRetRaw { PartDefNode* node; PartDefTree* tree; int second; };
struct EmitDefInsertRetRaw { EmitDefNode* node; EmitDefTree* tree; int second; };
struct EffectInsertRetRaw { EffectNode* node; EffectTree* tree; int second; };
static inline void ConstructPartDefNode(PartDefNode* mem, const PartDefPair& val) { PartDefNode tempNode(val); new (reinterpret_cast<x_std_PlacementNewDummy*>(mem)) PartDefNode(tempNode); }
static inline void ConstructEmitDefNode(EmitDefNode* mem, const EmitDefPair& val) { EmitDefNode tempNode(val); new (reinterpret_cast<x_std_PlacementNewDummy*>(mem)) EmitDefNode(tempNode); }
static inline void ConstructEffectNode(EffectNode* mem, const EffectPair& val) { EffectNode tempNode(val); new (reinterpret_cast<x_std_PlacementNewDummy*>(mem)) EffectNode(tempNode); }
static inline void CopyEmitIter(EmitDefIter* dst, const EmitDefIter& src) { dst->node = src.node; dst->tree = src.tree; }
static inline void ConstructEmitDefNodeTmp(EmitDefNode* mem, const EmitDefPair& val) { x_construct(mem, EmitDefNode(val)); }
struct InlinePlacementTag {};
inline void* operator new(unsigned int, void* p, InlinePlacementTag) { return p; }
static inline void ConstructEffectNodeDirect(EffectNode* mem, const EffectPair& val) {
 EffectNode tempNode(val); EffectNode* dst=static_cast<EffectNode*>(operator new(sizeof(EffectNode), reinterpret_cast<x_std_PlacementNewDummy*>(mem)));
 dst->left=tempNode.left; dst->right=tempNode.right; dst->parent=tempNode.parent; dst->value.first=tempNode.value.first; dst->value.second.key=tempNode.value.second.key;
 CEffect* dstEff=&dst->value.second; dstEff->unk04=tempNode.value.second.unk04;
 new (&dst->value.second.items, InlinePlacementTag()) CEffectItemList(tempNode.value.second.items);
 dstEff->unk1C=tempNode.value.second.unk1C; dst->color=tempNode.color;
}
extern "C" {

void __dt__8CPartDefFv(CPartDef*, int);
PartDefIter begin__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(PartDefTree*);
PartDefIter end__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(PartDefTree*);
void erase__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FQ313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iterator(EffectTree*);
void erase__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator(PartDefTree*);
void erase__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator(EmitDefTree*);

PartDefIter find_nearest__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRC11CStringHashRb(PartDefTree*, const CStringHash*, int*);
void* allocate_node__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FUi(void*, unsigned int);
void insertNode__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__PQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__(PartDefTree*, PartDefNode*, PartDefNode*);
void make_pair_Q313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator_b___5x_stdFRCQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iteratorRCb(PartDefInsertRetRaw*, const PartDefIter&, const int&);

void find_nearest__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHashRb(EmitDefIter*, EmitDefTree*, const CStringHash*, int*);
void* allocate_node__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FUi(void*, unsigned int);
void insertNode__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__PQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__(EmitDefTree*, EmitDefNode*, EmitDefNode*);
EmitDefInsertRet make_pair_Q313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator_b___5x_stdFRCQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iteratorRCb(const EmitDefIter&, const int&);

EffectIter xtree_CEffect_find_nearest(EffectTree*, const CStringHash*, int*);
void* xalloc_CEffect_allocate_char(void*, unsigned int);
void insertNode__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__PQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__(EffectTree*, EffectNode*, EffectNode*);
void xstd_make_pair_CEffect(EffectInsertRetRaw*, const EffectIter&, const int&);

void __ct__7CEffectFv(CEffect*);
void AddEffectItem__7CEffectFRC11CEffectItem(CEffect*, const CEffectItem*);

void* __ct__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std21allocator_P8CPartDef_(PartDefTree*, const unsigned char*, const unsigned char*);
void* __ct__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std20allocator_8CEmitDef_(EmitDefTree*, const unsigned char*, const unsigned char*);
void* __ct__Q25x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRCQ25x_std19less_11CStringHash_RCQ25x_std19allocator_7CEffect_(EffectTree*, const unsigned char*, const unsigned char*);
void __dt__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv(EffectTree*, int);
void __dt__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv(EmitDefTree*, int);
void __dt__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(PartDefTree*, int);
void __builtin_delete(void*);

int Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
    CEffect*, void*, float, int, const matrix4*, void*, unsigned int, const void*);

PartDefIter xtree_CPartDef_find(PartDefTree*, const CStringHash*);
EmitDefIter find__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHash(EmitDefTree*, const CStringHash*);
EmitDefIter end__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv(EmitDefTree*);
EffectIter xtree_CEffect_find(EffectTree*, const CStringHash*);
EffectIter xtree_CEffect_end(EffectTree*);

int AddEffect__10CEffectSysFRC7CEffect(CEffectSysData*, const CEffect*);
CEffect* FindEffect__10CEffectSysF11CStringHash(CEffectSysData*, CStringHash);

static inline PartDefIter MapBegin(PartDefTree* tree) { return begin__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(tree); }
static inline PartDefIter MapEnd(PartDefTree* tree) { return end__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(tree); }
static inline int IterNotEq(PartDefNode* endNode, PartDefNode* curNode) { return (endNode != curNode) ? 1 : 0; }
void EmptyAllLists__10CEffectSysFv(CEffectSysData* self) {
    PartDefIter it;
    it = MapBegin(&self->partDefs);
    while (IterNotEq(MapEnd(&self->partDefs).node, it.node)) {
        CPartDef* pd = it.node->value.second;
        if (pd != 0)
            __dt__8CPartDefFv(pd, 3);
        it.next();
    }
    erase__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FQ313x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__8iterator(&self->effects);
    erase__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator(&self->partDefs);
    erase__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator(&self->emitDefs);
}

int CEffectSys_AddPartDef(CEffectSysData* self, CPartDef* partDef) {
    PartDefInsertRetRaw ret; PartDefPair val; val.first = partDef->hash; val.second = partDef;
    UninitTag tag; PartDefIter nearest(tag); int found; nearest.node = 0; nearest.tree = 0; PartDefIter tmp = find_nearest__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRC11CStringHashRb(&self->partDefs, &val.first, &found); nearest.node = tmp.node; nearest.tree = tmp.tree;
    if (found != 0) { ret.node = nearest.node; ret.tree = nearest.tree; ret.second = 0; }
    else { self->partDefs.count++; PartDefNode* mem = static_cast<PartDefNode*>(allocate_node__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FUi(reinterpret_cast<char*>(&self->partDefs) + 1, sizeof(PartDefNode)));
        ConstructPartDefNode(mem, val); insertNode__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FPQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__PQ213x_std_private52x_rb_node_Q25x_std31pair_C11CStringHash_P8CPartDef__(&self->partDefs, mem, nearest.node);
        tmp.node = mem; tmp.tree = &self->partDefs; make_pair_Q313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iterator_b___5x_stdFRCQ313x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__8iteratorRCb(&ret, tmp, 1); }
    return ret.second;
}
static inline void InitEmitIter(EmitDefIter* it) { it->node=0; it->tree=0; }
static inline EmitDefInsertRet InsertEmitDefFromSelf(CEffectSysData* self, const CEmitDef& emitDef) {
 int zero=0;
 EmitDefPair val(emitDef); UninitTag uninit; EmitDefIter nearest(uninit); int found; EmitDefTree* tree; const EmitDefPair* pval;
 { EmitDefIter tmp(uninit); InitEmitIter(&nearest);

 EmitDefIter* ptmp=reinterpret_cast<EmitDefIter*>(reinterpret_cast<char*>(&tmp)+zero);
 tree=&self->emitDefs; pval=&val; find_nearest__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHashRb(ptmp,tree,&pval->first,&found); nearest.node=tmp.node; nearest.tree=tmp.tree; }
 if (found != 0) return EmitDefInsertRet(nearest,0);
 tree->count++; EmitDefNode* mem=static_cast<EmitDefNode*>(allocate_node__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FUi(reinterpret_cast<char*>(&self->emitDefs)+1,sizeof(EmitDefNode)));
 x_construct(mem,EmitDefNode(*pval)); insertNode__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FPQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__PQ213x_std_private51x_rb_node_Q25x_std30pair_C11CStringHash_8CEmitDef__(tree,mem,nearest.node); return make_pair_Q313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iterator_b___5x_stdFRCQ313x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__8iteratorRCb(EmitDefIter(mem,tree),1);
}

int AddEmitDef__10CEffectSysFRC8CEmitDef(CEffectSysData* self, const CEmitDef* emitDef) { return InsertEmitDefFromSelf(self,*emitDef).second; }

int AddEffect__10CEffectSysFRC7CEffect(CEffectSysData* self, const CEffect* effect) {
    EffectInsertRetRaw ret;
    EffectPair val(effect->key, *effect);

    UninitTag uninit;
    EffectIter nearest(uninit);
    int found;
    EffectTree* tree = &self->effects;
    nearest.node = 0;
    nearest.tree = 0;
    EffectIter tmp = xtree_CEffect_find_nearest(tree, &val.first, &found);
    nearest.node = tmp.node;
    nearest.tree = tmp.tree;
    if (found != 0) {
        ret.node = nearest.node;
        ret.tree = nearest.tree;
        ret.second = 0;
    } else {
        tree->count++;
        EffectNode* mem = static_cast<EffectNode*>(
            xalloc_CEffect_allocate_char(reinterpret_cast<char*>(&self->effects) + 1, sizeof(EffectNode)));
        ConstructEffectNodeDirect(mem, val);
        insertNode__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FPQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__PQ213x_std_private50x_rb_node_Q25x_std29pair_C11CStringHash_7CEffect__(tree, mem, nearest.node);
        tmp.node = mem;
        tmp.tree = tree;
        xstd_make_pair_CEffect(&ret, tmp, 1);
    }
    return ret.second;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80263030[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026305C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80263078[] = "Filename not saved in release builds.";
}

int AddSimpleEffect__10CEffectSysFRCQ25x_std6stringP8CPartDefP8CEmitDefP7matrix4P7vector3P7vector3P7vector3(
    CEffectSysData* self, const XString* name, CPartDef* partDef, CEmitDef* emitDef,
    matrix4* mat, vector3* v1, vector3* v2, vector3* v3) {
    if (FindEffect__10CEffectSysF11CStringHash(self, CStringHash(name->data)) != 0)
        return 0;

    CEffect eff;
    __ct__7CEffectFv(&eff);
    eff.key = *name;

    int hasMat = (mat != 0) ? 1 : 0;
    float one = 1.0f;
    float zero = 0.0f;

    matrix4 defMat;
    vector3 defV1; vector3 defV2; vector3 defV3;
    vector3* p1 = &defV1; p1->x = one; p1->y = one; p1->z = one;
    vector3* p2 = &defV2; p2->x = zero; p2->y = zero; p2->z = zero;
    vector3* p3 = &defV3; p3->x = zero; p3->y = zero; p3->z = zero;

    if (v3 == 0) {
        v3 = p3;
        if (v2 == 0) {
            v2 = p2;
            if (v1 == 0) {
                v1 = p1;
                if (mat == 0) {
                    defMat.Identity(zero, one);
                    mat = &defMat;
                }
            }
        }
    }

    CEffectItem item(partDef, emitDef, hasMat, *mat, *v1, *v2, *v3);
    AddEffectItem__7CEffectFRC11CEffectItem(&eff, &item);
    return AddEffect__10CEffectSysFRC7CEffect(self, &eff);
}

CEffectSysData* CEffectSys_ctor(CEffectSysData* self) {
    struct MapCmp { unsigned char v; };
    struct MapAlloc { unsigned char v; };
    MapCmp cmp0 = {0}; MapAlloc alloc0;
    __ct__Q25x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std21allocator_P8CPartDef_(&self->partDefs, &cmp0.v, &alloc0.v);
    MapCmp cmp1 = {0}; MapAlloc alloc1;
    __ct__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRCQ25x_std19less_11CStringHash_RCQ25x_std20allocator_8CEmitDef_(&self->emitDefs, &cmp1.v, &alloc1.v);
    MapCmp cmp2 = {0}; MapAlloc alloc2;
    __ct__Q25x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__FRCQ25x_std19less_11CStringHash_RCQ25x_std19allocator_7CEffect_(&self->effects, &cmp2.v, &alloc2.v);
    self->unk1A4 = 0;
    self->unk1A8 = 0;
    TrailingPair* tp = &self->unk1AC;
    tp->a = 0;
    tp->b = 0;
    return self;
}

void __dt__10CEffectSysFv(CEffectSysData* self, int flags) {
    EmptyAllLists__10CEffectSysFv(self);
    __dt__Q213x_std_private225x_tree_11CStringHash_Q25x_std29pair_C11CStringHash_7CEffect__Q35x_std87map_11CStringHash_7CEffect_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std19allocator_7CEffect__Fv(&self->effects, 2);
    __dt__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv(&self->emitDefs, 2);
    __dt__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(&self->partDefs, 2);
    if (flags & 1)
        __builtin_delete(self);
}

int Spawn__10CEffectSysFRCQ25x_std6stringP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
    CEffectSysData* self, const XString* name, void* psys, float f, int i,
    const matrix4* mat, void* part, unsigned int flags, const void* vars) {
    CEffect* eff = FindEffect__10CEffectSysF11CStringHash(self, CStringHash(name->data));
    if (eff == 0)
        return 0;
    return Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(
        eff, psys, f, i, mat, part, flags, vars);
}

CPartDef* FindPartDef__10CEffectSysF11CStringHash(CEffectSysData* self, CStringHash key) {
    PartDefIter it = xtree_CPartDef_find(&self->partDefs, &key);
    if (it != end__Q213x_std_private233x_tree_11CStringHash_Q25x_std31pair_C11CStringHash_P8CPartDef__Q35x_std91map_11CStringHash_P8CPartDef_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std21allocator_P8CPartDef__Fv(&self->partDefs))
        return it.node->value.second;
    return 0;
}

CEmitDef* FindEmitDef__10CEffectSysF11CStringHash(CEffectSysData* self, CStringHash key) {
    EmitDefIter it = find__Q213x_std_private229x_tree_11CStringHash_Q25x_std30pair_C11CStringHash_8CEmitDef__Q35x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__FRC11CStringHash(&self->emitDefs, &key);
    if (it != end__Q25x_std89map_11CStringHash_8CEmitDef_Q25x_std19less_11CStringHash__Q25x_std20allocator_8CEmitDef__Fv(&self->emitDefs))
        return &it.node->value.second;
    return 0;
}

CEffect* FindEffect__10CEffectSysF11CStringHash(CEffectSysData* self, CStringHash key) {
    EffectIter it = xtree_CEffect_find(&self->effects, &key);
    if (it != xtree_CEffect_end(&self->effects))
        return &it.node->value.second;
    return 0;
}

}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802630A8[] = "Blocking on an async load for CRC=%x.\n";
}
