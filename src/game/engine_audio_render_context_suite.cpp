// Vexx (GJXP51) - Span Area 3: engine_audio_render_context_suite
// Range: 0x80246370 - 0x80249334 (12228 bytes, 88 functions). The original code went on in simple_particle.cpp.

#include "game/engine_audio_context_types.hpp"

extern "C" {
// 0x80246370 (156 bytes): __dt__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__Fv
void __dt__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024640C (40 bytes): __ct__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCQ25x_std32allocator_P18CMachineConnection_
IntVector* __ct__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCQ25x_std32allocator_P18CMachineConnection_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246434 (156 bytes): __dt__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__Fv
void __dt__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__Fv(x_std::vector<Item8>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802464D0 (120 bytes): push_back__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FRC15CMaterialChange
void reserve__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FUi(x_std::vector<Item8>* self, unsigned int count);
void push_back__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FRC15CMaterialChange(x_std::vector<Item8>* self, const Item8& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80246548 (40 bytes): __ct__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FRCQ25x_std28allocator_15CMaterialChange_
IntVector* __ct__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FRCQ25x_std28allocator_15CMaterialChange_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246570 (156 bytes): __dt__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__Fv
void __dt__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024660C (292 bytes): reserve__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FUi
void reserve__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FUi(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80246730 (40 bytes): __ct__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCQ25x_std24allocator_P10CBehaviour_
IntVector* __ct__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCQ25x_std24allocator_P10CBehaviour_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246758 (112 bytes): push_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCP10CBehaviour
void reserve__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCP10CBehaviour(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x802467C8 (148 bytes): erase__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FPP10CBehaviour
Item4* erase__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FPP10CBehaviour(x_std::vector<Item4>* self, Item4* position) { return self->erase(position); }
}

extern "C" {
// 0x8024685C (16 bytes): pop_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__Fv
void pop_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024686C (912 bytes): insert__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiUiRCQ29CCounters8CCounter
void insert__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiUiRCQ29CCounters8CCounter(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x80246BFC (176 bytes): resize__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiQ29CCounters8CCounter
void insert__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiUiRCQ29CCounters8CCounter(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value);
void resize__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiQ29CCounters8CCounter(x_std::vector<Item8>* self, unsigned int count, Item8 value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        insert__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiUiRCQ29CCounters8CCounter(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x80246CAC (40 bytes): __ct__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FRCQ25x_std32allocator_Q29CCounters8CCounter_
IntVector* __ct__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FRCQ25x_std32allocator_Q29CCounters8CCounter_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80246CD4 (156 bytes): __dt__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__Fv
void __dt__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__Fv(x_std::vector<Item8>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80246D70 (912 bytes): insert__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUiUiRC14CInventoryItem
void insert__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUiUiRC14CInventoryItem(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x80247100 (176 bytes): resize__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUi14CInventoryItem
void insert__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUiUiRC14CInventoryItem(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value);
void resize__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUi14CInventoryItem(x_std::vector<Item8>* self, unsigned int count, Item8 value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        insert__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FUiUiRC14CInventoryItem(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x802471B0 (40 bytes): __ct__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FRCQ25x_std27allocator_14CInventoryItem_
IntVector* __ct__Q25x_std62vector_14CInventoryItem_Q25x_std27allocator_14CInventoryItem__FRCQ25x_std27allocator_14CInventoryItem_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x802471D8 (8 bytes): __ml__17safe_ptrCFv
int __ml__17safe_ptrCFv(Argument0___ml__17safe_ptrCFv* argument0) {
    return argument0->field8;
}
}

extern "C" {
// 0x802471E0 (52 bytes): __dt__20CPrecisePathFollowerFv
extern void* __vt__13CPathFollower[];
void __dt__20CPrecisePathFollowerFv(Object52* self, int flags) {
    self->table = __vt__13CPathFollower;
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80247214 (68 bytes): clear__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv
void clear__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(x_std::vector<Item36>* self) { self->clear(); }
}

extern "C" {
// 0x80247258 (400 bytes): reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi
void reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi(x_std::vector<Item36>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x802473E8 (40 bytes): __ct__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint_
IntVector* __ct__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247410 (108 bytes): __dt__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv
void clear__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(x_std::vector<Item36>* self);
void __dt__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(x_std::vector<Item36>* self, int flags) {
    clear__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024747C (212 bytes): push_back__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ214CBlendedCamera19CCameraBlendedPoint
void reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi(x_std::vector<Item36>* self, unsigned int count);
void push_back__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ214CBlendedCamera19CCameraBlendedPoint(x_std::vector<Item36>* self, const Item36& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80247550 (156 bytes): __dt__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__Fv
void __dt__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802475EC (112 bytes): push_back__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FRCP14CCollisionPart
void reserve__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FRCP14CCollisionPart(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024765C (40 bytes): __ct__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FRCQ25x_std28allocator_P14CCollisionPart_
IntVector* __ct__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FRCQ25x_std28allocator_P14CCollisionPart_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247684 (16 bytes): pop_back__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__Fv
void pop_back__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80247694 (148 bytes): erase__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FPP14CCollisionPart
Item4* erase__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FPP14CCollisionPart(x_std::vector<Item4>* self, Item4* position) { return self->erase(position); }
}

extern "C" {
// 0x80247728 (4 bytes): __ct__Q220CCollisionFileFormat11CFaceFormatFv
// Name INFERRED (not recovered): describes what the code does.
void __ct__Q220CCollisionFileFormat11CFaceFormatFv() {
}
}

extern "C" {
// 0x8024772C (40 bytes): HeaderSize__Q220CCollisionFileFormat17COctreeNodeFormatFv
struct LocalRecord { int words[8]; };
void __ct__Q220CCollisionFileFormat17COctreeNodeFormatFv(LocalRecord* record);
// Name INFERRED (not recovered): describes what the code does.
int HeaderSize__Q220CCollisionFileFormat17COctreeNodeFormatFv() {
    LocalRecord record;
    __ct__Q220CCollisionFileFormat17COctreeNodeFormatFv(&record);
    return 4;
}
}

extern "C" {
// 0x80247754 (4 bytes): __ct__Q220CCollisionFileFormat17COctreeNodeFormatFv
void __ct__Q220CCollisionFileFormat17COctreeNodeFormatFv(LocalRecord* record) {
}
}

extern "C" {
// 0x80247758 (112 bytes): push_back__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FRCP9CMaterial
void reserve__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FRCP9CMaterial(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x802477C8 (32 bytes): fill_PPQ215CollisionOctree5CFace_PQ215CollisionOctree5CFace___5x_stdFPPQ215CollisionOctree5CFacePPQ215CollisionOctree5CFaceRCPQ215CollisionOctree5CFace
// Name from the official library, identified by use; not in the PS2 symbols.
void fill_PPQ215CollisionOctree5CFace_PQ215CollisionOctree5CFace___5x_stdFPPQ215CollisionOctree5CFacePPQ215CollisionOctree5CFaceRCPQ215CollisionOctree5CFace(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x802477E8 (84 bytes): __ct__37COneWayOctree_20CCollisionOctreeNode_Fv
}
OctreeNode::OctreeNode() {
    childCount = 0;
    for (int i = 0; i < 8; ++i)
        children[i] = 0;
}
extern "C" {
}

extern "C" {
// 0x8024783C (124 bytes): __dt__37COneWayOctree_20CCollisionOctreeNode_Fv
}
OctreeNode::~OctreeNode() {
    for (int i = 0; i < 8; ++i)
        delete Detach(i);
}
extern "C" {
}

extern "C" {
// 0x802478B8 (112 bytes): ChangeChild__37COneWayOctree_20CCollisionOctreeNode_F7COctantP37COneWayOctree_20CCollisionOctreeNode_
void ChangeChild__37COneWayOctree_20CCollisionOctreeNode_F7COctantP37COneWayOctree_20CCollisionOctreeNode_(OctreeNode* self, int octant, OctreeNode* child) {
    delete self->Detach(octant);
    self->children[octant] = child;
    ++self->childCount;
}
}

extern "C" {
// 0x80247928 (112 bytes): DeleteChildren__37COneWayOctree_20CCollisionOctreeNode_Fv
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
// 0x80247998 (44 bytes): __ct__20CCollisionOctreeNodeFv
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
VectorPair* __ct__20CCollisionOctreeNodeFv(VectorPair* self) { return new (reinterpret_cast<InPlace*>(self)) VectorPair; }
}

extern "C" {
// 0x802479C4 (68 bytes): __dt__22CCylinderCollisionPartFv
void __dt__14CCollisionPartFv(void* self, int argument);
// Name INFERRED (not recovered): describes what the code does.
void __dt__22CCylinderCollisionPartFv(void* self, int flags) {
    __dt__14CCollisionPartFv(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80247A08 (68 bytes): __dt__20CSphereCollisionPartFv
// Name INFERRED (not recovered): describes what the code does.
void __dt__20CSphereCollisionPartFv(void* self, int flags) {
    __dt__14CCollisionPartFv(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80247A4C (52 bytes): find_PP7CWidget_P18CTimedDebugMessage___5x_stdFPP7CWidgetPP7CWidgetRCP18CTimedDebugMessage
int* find_PP7CWidget_P18CTimedDebugMessage___5x_stdFPP7CWidgetPP7CWidgetRCP18CTimedDebugMessage(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x80247A80 (156 bytes): __dt__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv
void __dt__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80247B1C (292 bytes): reserve__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FUi
void reserve__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FUi(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80247C40 (112 bytes): push_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCP5CFont
void reserve__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCP5CFont(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80247CB0 (40 bytes): __ct__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCQ25x_std18allocator_P5CFont_
IntVector* __ct__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCQ25x_std18allocator_P5CFont_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80247CD8 (16 bytes): pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv
void pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80247CE8 (68 bytes): clear__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__Fv
void clear__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__Fv(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x80247D2C (148 bytes): __dt__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__Fv
void __dt__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__Fv(x_std::vector<char>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80247DC0 (320 bytes): reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi
void reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi(x_std::vector<Item12>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80247F00 (288 bytes): reserve__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUi
void reserve__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUi(x_std::vector<char>* self, unsigned int count) {
    char* oldFirst = self->first;
    unsigned int space = self->capacity - oldFirst;
    if (space >= count)
        return;
    char* oldLast = self->last;
    unsigned int newSpace = count;
    if (newSpace < 128)
        newSpace = 128;
    newSpace = x_std::larger(newSpace, space + space);
    char* newFirst = x_std::vector<char>::allocateItems(newSpace);
    char* newLast = newFirst + (oldLast - oldFirst);
    self->capacity = newFirst + newSpace;
    self->first = newFirst;
    self->last = newLast;
    for (char *to = newFirst, *from = oldFirst; to < newLast; ++to, ++from)
        x_std::vector<char>::construct(to, *from);
    for (char* item = oldFirst; item < oldLast; ++item) {
    }
    x_std::deallocate(oldFirst);
}
}

extern "C" {
// 0x80248020 (772 bytes): insert__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUiRCUc
// Construct or move characters from the last to the first.
inline void CopyBackward(char* to, const char* from, unsigned int count) {
    for (; count != 0; --count) {
        x_std::vector<char>::construct(to, *from);
        --to;
        --from;
    }
}

inline void MoveBackward(char* to, unsigned int distance, unsigned int count) {
    const char* from = to - distance;
    for (; count != 0; --count) {
        *to = *from;
        --to;
        --from;
    }
}

inline void AppendRest(char* to, const char* from, unsigned int count) {
    for (; count != 0; --count) {
        x_std::vector<char>::construct(to, *from);
        ++to;
        ++from;
    }
}
void insert__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUiRCUc(x_std::vector<char>* self, unsigned int index, unsigned int count, const char& value) {
    if (count == 0)
        return;
    char* oldFirst = self->first;
    char* oldLast = self->last;
    unsigned int length = static_cast<unsigned int>(oldLast - oldFirst);
    unsigned int space = static_cast<unsigned int>(self->capacity - oldFirst);
    unsigned int newLength = length + count;
    unsigned int tail = length - index;
    if (space < newLength) {
        unsigned int newSpace = newLength;
        if (newSpace < 128)
            newSpace = 128;
        newSpace = x_std::larger(newSpace, space + space);
        char* newFirst = x_std::vector<char>::allocateItems(newSpace);
        self->capacity = newFirst + newSpace;
        self->first = newFirst;
        self->last = newFirst;
        x_std::vector<char>::constructCopies(oldFirst, index, self->first);
        x_std::vector<char>::constructFill(self->first + index, count, value);
        AppendRest(self->first + (index + count), oldFirst + index, tail);
        for (char* item = oldFirst; item < oldLast; ++item) {
        }
        x_std::deallocate(oldFirst);
    }
    else if (count >= tail) {
        unsigned int extra = count - tail;
        CopyBackward(oldFirst + (newLength - 1), oldLast - 1, tail);
        x_std::vector<char>::constructFill(self->first + (index + tail), extra, value);
        x_std::vector<char>::fillItems(self->first + index, tail, value);
    }
    else {
        unsigned int rest = length - index - count;
        CopyBackward(oldFirst + (newLength - 1), oldLast - 1, count);
        MoveBackward(self->last - 1, count, rest);
        x_std::vector<char>::fillItems(self->first + index, count, value);
    }
    self->last = self->first + newLength;
}
}

extern "C" {
// 0x80248324 (152 bytes): resize__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUc
void insert__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUiRCUc(x_std::vector<char>* self, unsigned int index, unsigned int count, const char& value);
void resize__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUc(x_std::vector<char>* self, unsigned int count, char value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clear();
    else if (count > length)
        insert__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FUiUiRCUc(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x802483BC (140 bytes): push_back__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FRCQ220CActorInstanceValues12CLevelLookup
void reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi(x_std::vector<Item12>* self, unsigned int count);
void push_back__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FRCQ220CActorInstanceValues12CLevelLookup(x_std::vector<Item12>* self, const Item12& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80248448 (40 bytes): __ct__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FRCQ25x_std49allocator_Q220CActorInstanceValues12CLevelLookup_
IntVector* __ct__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FRCQ25x_std49allocator_Q220CActorInstanceValues12CLevelLookup_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248470 (108 bytes): __dt__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__Fv
void clear__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__Fv(x_std::vector<Item12>* self);
void __dt__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__Fv(x_std::vector<Item12>* self, int flags) {
    clear__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802484DC (40 bytes): __ct__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FRCQ25x_std13allocator_Uc_
IntVector* __ct__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__FRCQ25x_std13allocator_Uc_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248504 (48 bytes): clear__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__Fv
void clear__Q25x_std34vector_Uc_Q25x_std13allocator_Uc__Fv(x_std::vector<char>* self) { self->clear(); }
}

extern "C" {
// 0x80248534 (52 bytes): find_PCQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPCQ220CActorInstanceValues12CLevelLookupPCQ220CActorInstanceValues12CLevelLookupRCUi
Item12* find_PCQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPCQ220CActorInstanceValues12CLevelLookupPCQ220CActorInstanceValues12CLevelLookupRCUi(Item12* first, Item12* last, const int& value) {
    for (; first != last; ++first) {
        if (first->a[0] == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x80248568 (52 bytes): find_PQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPQ220CActorInstanceValues12CLevelLookupPQ220CActorInstanceValues12CLevelLookupRCUi
Item12* find_PQ220CActorInstanceValues12CLevelLookup_Ui___5x_stdFPQ220CActorInstanceValues12CLevelLookupPQ220CActorInstanceValues12CLevelLookupRCUi(Item12* first, Item12* last, const int& value) {
    for (; first != last; ++first) {
        if (first->a[0] == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x8024859C (1056 bytes): insert__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUiUiRC10CFileEntry
void insert__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUiUiRC10CFileEntry(x_std::vector<Item16>* self, unsigned int index, unsigned int count, const Item16& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x802489BC (124 bytes): resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry
void clear__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(x_std::vector<Item16>* self);
void insert__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUiUiRC10CFileEntry(x_std::vector<Item16>* self, unsigned int index, unsigned int count, const Item16& value);
void resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(x_std::vector<Item16>* self, unsigned int count, const Item16& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(self);
    else if (count > length)
        insert__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUiUiRC10CFileEntry(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x80248A38 (40 bytes): __ct__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FRCQ25x_std23allocator_10CFileEntry_
IntVector* __ct__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FRCQ25x_std23allocator_10CFileEntry_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248A60 (72 bytes): lower_bound_PC10CFileEntry_10CFileEntry_17CFileEntryCompare___5x_stdFPC10CFileEntryPC10CFileEntryRC10CFileEntry17CFileEntryCompare
struct Range16 {
    int word0, word4;
    unsigned int key;  // 8
    int word12;
};
Range16* lower_bound_PC10CFileEntry_10CFileEntry_17CFileEntryCompare___5x_stdFPC10CFileEntryPC10CFileEntryRC10CFileEntry17CFileEntryCompare(Range16* first, Range16* last, const Range16& value) {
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
// 0x80248AA8 (32 bytes): Find__34CNamedTypedItemSearchTree_6CActor_FPCc
void* Find__20CNamedItemSearchTreeFPCc(void* self, const char* name);
void* Find__34CNamedTypedItemSearchTree_6CActor_FPCc(void* self, const char* name) { return Find__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248AC8 (32 bytes): Remove__34CNamedTypedItemSearchTree_6CActor_FPCc
void* Remove__20CNamedItemSearchTreeFPCc(void* self, const char* name);
void* Remove__34CNamedTypedItemSearchTree_6CActor_FPCc(void* self, const char* name) { return Remove__20CNamedItemSearchTreeFPCc(self, name); }
}

extern "C" {
// 0x80248AE8 (172 bytes): erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb
ActorChainIterator erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb(ActorChain* self, ActorChainIterator it, int destroy) {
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
// 0x80248B94 (68 bytes): __ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc
int __ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc(Argument0_fn_80248B94* argument0, int argument1) {
    __ct__20CNamedItemSearchTreeFPFPvPCv_PCcPCv(argument0, reinterpret_cast<int>(Name__34CNamedTypedItemSearchTree_6CActor_FPvPCv), &argument0->field12);
    argument0->field12 = argument1;
    return reinterpret_cast<int>(argument0);
}
}

extern "C" {
// 0x80248BD8 (32 bytes): __dt__34CNamedTypedItemSearchTree_6CActor_Fv
void* __dt__20CNamedItemSearchTreeFv(void* self, const char* name);
void* __dt__34CNamedTypedItemSearchTree_6CActor_Fv(void* self, const char* name) { return __dt__20CNamedItemSearchTreeFv(self, name); }
}

extern "C" {
// 0x80248BF8 (32 bytes): Add_pointer__20CNamedItemSearchTreeFPCcRb
int Add_pointer__20CNamedItemSearchTreeFPCcRb(int argument0, int argument1, int argument2) {
    return Add__20CNamedItemSearchTreeFPCcRb(argument0, argument1, argument2);
}
}

extern "C" {
// 0x80248C18 (76 bytes): pop_back__41CInlineList_6CActor_18CActorSiblingLinks_Fv
ChainedActor* pop_back__41CInlineList_6CActor_18CActorSiblingLinks_Fv(ActorChain* self) {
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
// 0x80248C64 (40 bytes): Name__34CNamedTypedItemSearchTree_6CActor_FPvPCv
void Name__34CNamedTypedItemSearchTree_6CActor_FPvPCv(void* argument, void (*const* function)(void*)) { (*function)(argument); }
}

extern "C" {
// 0x80248C8C (156 bytes): __dt__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv
void __dt__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80248D28 (292 bytes): reserve__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FUi
void reserve__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FUi(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80248E4C (40 bytes): __ct__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCQ25x_std22allocator_P9CHotPoint_
IntVector* __ct__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCQ25x_std22allocator_P9CHotPoint_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80248E74 (16 bytes): pop_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv
void pop_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x80248E84 (112 bytes): push_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCP9CHotPoint
void reserve__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCP9CHotPoint(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80248EF4 (56 bytes): clear__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv
void clear__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(x_std::vector<Item16>* self) { self->clear(); }
}

extern "C" {
// 0x80248F2C (316 bytes): reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi
void reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(x_std::vector<Item16>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x80249068 (136 bytes): push_back__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ213CMaterialList15CImplementation
void reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(x_std::vector<Item16>* self, unsigned int count);
void push_back__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ213CMaterialList15CImplementation(x_std::vector<Item16>* self, const Item16& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x802490F0 (40 bytes): __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_
IntVector* __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x80249118 (108 bytes): __dt__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv
void clear__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(x_std::vector<Item16>* self);
void __dt__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(x_std::vector<Item16>* self, int flags) {
    clear__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x80249184 (8 bytes): CPerformance::AbortsWith
extern "C" {
// Name INFERRED (not recovered): describes what the code does.
int AbortsWith__12CPerformanceCFv(const CPerformanceView* self) { return self->m_abortWith; }
}

extern "C" {
// 0x8024918C (12 bytes): end__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv
ListPosition end__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x80249198 (56 bytes): __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std24allocator_11CEffectItem_
ListHeader* __ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std24allocator_11CEffectItem_(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x802491D0 (148 bytes): clear__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv
void clear__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__Fv(ItemList* self) { self->clear(); }
}

extern "C" {
// 0x80249264 (208 bytes): push_back__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRC11CEffectItem
void push_back__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRC11CEffectItem(x_std::list<Item120>* self, const Item120& value) {
    self->push_back(value);
}
}
