// Vexx (GJXP51) - Span Area 3: containers after the simple particles
// Range: 0x8024ACFC - 0x8024F6EC (18928 bytes, 202 functions). Was a part of engine_audio_render_context_suite.cpp.

#include "game/engine_audio_context_types.hpp"

extern "C" {
void __dt__14CCollisionPartFv(void* self, int argument);
void __dt__13CGameSettingsFv(void* self, int flags);  // destructor of a class with its table at 108
void __dt__8CNavDataFv(void* self, int flags);  // CNavData::~CNavData, name from the PS2 version
}

extern "C" {
// 0x8024ACFC (4 bytes): UNREF_10CAllocNode___FRC10CAllocNode
void UNREF_10CAllocNode___FRC10CAllocNode() {
}
}

extern "C" {
// 0x8024AD00 (168 bytes): __dt__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv
void __dt__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(ItemList* self, int flags) {
    self->clear();
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024ADA8 (16 bytes): begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv
ListPosition begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024ADB8 (12 bytes): end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv
ListPosition end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__Fv(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024ADC4 (156 bytes): insert__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorRCP10CAllocNode
ListPosition insert__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorRCP10CAllocNode(ItemList* self, ListPosition position, const int& value) { return self->insert(position.position, value); }
}

extern "C" {
// 0x8024AE60 (140 bytes): CombineNodes__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator
ListPosition CombineNodes__24CDefraggingMemoryManagerFQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iteratorQ35x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__8iterator(ItemList* self, ListPosition position) { return eraseLink(self, position.position); }
}

extern "C" {
// 0x8024AEEC (16 bytes): begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv
ListPosition begin__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024AEFC (12 bytes): end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv
ListPosition end__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__CFv(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024AF08 (56 bytes): __ct__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCQ25x_std24allocator_P10CAllocNode_
ListHeader* __ct__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCQ25x_std24allocator_P10CAllocNode_(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x8024AF40 (144 bytes): push_back__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCP10CAllocNode
void push_back__Q25x_std54list_P10CAllocNode_Q25x_std24allocator_P10CAllocNode__FRCP10CAllocNode(ItemList* self, const int& value) { self->pushBack(value); }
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
// 0x8024B034 (68 bytes): clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv
void clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024B078 (984 bytes): insert__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiUiRCQ213CScreenSprite7Texture
void insert__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiUiRCQ213CScreenSprite7Texture(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024B450 (136 bytes): resize__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiQ213CScreenSprite7Texture
void clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(x_std::vector<Item12>* self);
void insert__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiUiRCQ213CScreenSprite7Texture(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value);
void resize__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiQ213CScreenSprite7Texture(x_std::vector<Item12>* self, unsigned int count, const Item12& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(self);
    else if (count > length)
        insert__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiUiRCQ213CScreenSprite7Texture(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x8024B4D8 (40 bytes): __ct__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FRCQ25x_std36allocator_Q213CScreenSprite7Texture_
IntVector* __ct__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FRCQ25x_std36allocator_Q213CScreenSprite7Texture_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024B500 (108 bytes): __dt__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv
void __dt__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(x_std::vector<Item12>* self, int flags) {
    clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024B56C (156 bytes): __dt__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv
void __dt__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024B608 (292 bytes): reserve__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FUi
void reserve__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FUi(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024B72C (40 bytes): __ct__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCQ25x_std28allocator_P14CAnimLinkToken_
IntVector* __ct__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCQ25x_std28allocator_P14CAnimLinkToken_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024B754 (16 bytes): pop_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv
void pop_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024B764 (112 bytes): push_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCP14CAnimLinkToken
void reserve__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FRCP14CAnimLinkToken(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024B7D4 (68 bytes): __dt__17CBoxCollisionPartFv
// Name INFERRED (not recovered): describes what the code does.
void __dt__17CBoxCollisionPartFv(void* self, int flags) {
    __dt__14CCollisionPartFv(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024B818 (160 bytes): SetupBitmap__8x_bitmapFiiiiPvPvii
}
struct BitmapFormat {
    int word0, word4;
    int bitsPerPixel;    // 8
    int bitsPerColor;    // 12: of the palette. INFERRED
    int words[9];
};
extern "C" const BitmapFormat s_Format__8x_bitmap[];
class x_bitmap {
public:
    void SetupBitmap(int format, int width, int height, int physicalWidth, int physicalHeight, int owned, int size, void* data, int paletteOwned,
                     int paletteSize, void* palette, int colors, int levels);
};
extern "C" {
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetupBitmap__8x_bitmapFiiiiPvPvii(x_bitmap* self, int format, int width, int height, int owned, void* data, void* palette, int colors, int levels) {
    self->SetupBitmap(format, width, height, width, height, owned, s_Format__8x_bitmap[format].bitsPerPixel * width * height / 8, data, owned,
                      s_Format__8x_bitmap[format].bitsPerColor * colors / 8, palette, colors, levels);
}
}

extern "C" {
// 0x8024B8B8 (316 bytes): reserve__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FUi
void reserve__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FUi(x_std::vector<Item16>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024B9F4 (56 bytes): clear__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv
void clear__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv(x_std::vector<Item16>* self) { self->clear(); }
}

extern "C" {
// 0x8024BA2C (136 bytes): push_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRC10_AsyncRead
void reserve__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FUi(x_std::vector<Item16>* self, unsigned int count);
void push_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRC10_AsyncRead(x_std::vector<Item16>* self, const Item16& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024BAB4 (108 bytes): __dt__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv
void clear__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv(x_std::vector<Item16>* self);
void __dt__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv(x_std::vector<Item16>* self, int flags) {
    clear__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024BB20 (40 bytes): __ct__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRCQ25x_std23allocator_10_AsyncRead_
IntVector* __ct__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRCQ25x_std23allocator_10_AsyncRead_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024BB48 (16 bytes): pop_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv
void pop_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv(x_std::vector<Item16>* self) { self->pop_back(); }
}

extern "C" {
// 0x8024BB58 (4 bytes): UNREF_PPCc___FRCPPCc
void UNREF_PPCc___FRCPPCc() {
}
}

extern "C" {
// 0x8024BB5C (840 bytes): insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUiUiRCPQ25x_std6string
void insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUiUiRCPQ25x_std6string(x_std::vector<Item4>* self, unsigned int index, unsigned int count, const Item4& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024BEA4 (16 bytes): pop_back__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__Fv
void pop_back__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024BEB4 (80 bytes): insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FPPQ25x_std6stringRCPQ25x_std6string
void insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUiUiRCPQ25x_std6string(x_std::vector<Item4>* self, unsigned int index, unsigned int count, const Item4& value);
Item4* insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FPPQ25x_std6stringRCPQ25x_std6string(x_std::vector<Item4>* self, Item4* position, const Item4& value) {
    unsigned int index = static_cast<unsigned int>(position - self->first);
    insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUiUiRCPQ25x_std6string(self, index, 1, value);
    return self->begin() + index;
}
}

extern "C" {
// 0x8024BF04 (148 bytes): erase__Q25x_std7stringsFi
Item4* erase__Q25x_std7stringsFi(x_std::vector<Item4>* self, Item4* position) { return self->erase(position); }
}

extern "C" {
// 0x8024BF98 (112 bytes): push_back__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCPQ25x_std6string
void reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCPQ25x_std6string(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024C008 (68 bytes): clear__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__Fv
void clear__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__Fv(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024C04C (320 bytes): reserve__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUi
void reserve__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUi(x_std::vector<Item12>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024C18C (68 bytes): clear__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__Fv
void clear__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__Fv(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024C1D0 (320 bytes): reserve__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUi
void reserve__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUi(x_std::vector<Item12>* self, unsigned int count) {
    reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->reserve(count);
}
}

extern "C" {
// 0x8024C310 (300 bytes): reserve__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUi
void reserve__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUi(x_std::vector<Item8>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024C43C (120 bytes): push_back__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FRC11DiskRequest
void reserve__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUi(x_std::vector<Item8>* self, unsigned int count);
void push_back__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FRC11DiskRequest(x_std::vector<Item8>* self, const Item8& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024C4B4 (16 bytes): empty__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__CFv
int empty__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__CFv(const ItemList* self) { return self->count == 0; }
}

extern "C" {
// 0x8024C4C4 (148 bytes): clear__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv
void clear__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv(ItemList* self) { self->clear(); }
}

extern "C" {
// 0x8024C558 (168 bytes): __dt__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv
void __dt__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv(ItemList* self, int flags) {
    self->clear();
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024C600 (16 bytes): begin__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv
ListPosition begin__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv(ItemList* self) { return ListPosition(self->root.next); }
}

extern "C" {
// 0x8024C610 (12 bytes): end__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv
ListPosition end__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__Fv(ItemList* self) { return ListPosition(&self->root); }
}

extern "C" {
// 0x8024C61C (56 bytes): __ct__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FRCQ25x_std27allocator_P13AudioInstance_
ListHeader* __ct__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FRCQ25x_std27allocator_P13AudioInstance_(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x8024C654 (144 bytes): push_back__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FRCP13AudioInstance
void push_back__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FRCP13AudioInstance(ItemList* self, const int& value) { self->pushBack(value); }
}

extern "C" {
// 0x8024C6E4 (140 bytes): erase__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FQ35x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__8iterator
ListPosition erase__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__FQ35x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__8iterator(ItemList* self, ListPosition position) { return eraseLink(self, position.position); }
}

extern "C" {
// 0x8024C770 (8 bytes): size__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__CFv
unsigned int size__Q25x_std60list_P13AudioInstance_Q25x_std27allocator_P13AudioInstance__CFv(const ItemList* self) { return self->count; }
}

extern "C" {
// 0x8024C778 (984 bytes): insert__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUiUiRC16ItemInstancePair
void insert__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUiUiRC16ItemInstancePair(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value) {
    reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->insert(index, count, reinterpret_cast<const CopiedItem12&>(value));
}
}

extern "C" {
// 0x8024CB50 (180 bytes): erase__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FP16ItemInstancePair
Item12* erase__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FP16ItemInstancePair(x_std::vector<Item12>* self, Item12* position) { return reinterpret_cast<Item12*>(reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->erase(reinterpret_cast<CopiedItem12*>(position))); }
}

extern "C" {
// 0x8024CC04 (108 bytes): __dt__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__Fv
void clear__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__Fv(x_std::vector<Item12>* self);
void __dt__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__Fv(x_std::vector<Item12>* self, int flags) {
    clear__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024CC70 (140 bytes): push_back__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FRC16ItemInstancePair
void reserve__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUi(x_std::vector<Item12>* self, unsigned int count);
void push_back__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FRC16ItemInstancePair(x_std::vector<Item12>* self, const Item12& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024CCFC (92 bytes): insert__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FP16ItemInstancePairRC16ItemInstancePair
void insert__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUiUiRC16ItemInstancePair(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value);
Item12* insert__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FP16ItemInstancePairRC16ItemInstancePair(x_std::vector<Item12>* self, Item12* position, const Item12& value) {
    unsigned int index = static_cast<unsigned int>(position - self->first);
    insert__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FUiUiRC16ItemInstancePair(self, index, 1, value);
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
// 0x8024CE78 (52 bytes): __dt__10SL_3DParmsFv
extern void* __vt__10SL_3DParms[];
void __dt__10SL_3DParmsFv(Object52* self, int flags) {
    self->table = __vt__10SL_3DParms;
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024CEAC (8 bytes): ParmSize__10SL_3DParmsFv
int ParmSize__10SL_3DParmsFv() { return 52; }
}

extern "C" {
// 0x8024CEB4 (120 bytes): __dt__8SL_ParmsFv
extern void* __vt__8SL_Parms[];
void __dt__8SL_ParmsFv(Owner60* self, int flags) {
    self->table = __vt__8SL_Parms;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024CF2C (8 bytes): ParmSize__8SL_ParmsFv
int ParmSize__8SL_ParmsFv() { return 52; }
}

extern "C" {
// 0x8024CF34 (8 bytes): LoopCount__8SL_ParmsFv
int LoopCount__8SL_ParmsFv(const Object1* self) { return self->field52; }
}

extern "C" {
// 0x8024CF3C (8 bytes): LoopCount__8SL_ParmsFi
void LoopCount__8SL_ParmsFi(Object1* self, int value) { self->field52 = value; }
}

extern "C" {
// 0x8024CF44 (8 bytes): LoopStart__8SL_ParmsFv
int LoopStart__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024CF4C (4 bytes): LoopStart__8SL_ParmsFUi
void LoopStart__8SL_ParmsFUi() {
}
}

extern "C" {
// 0x8024CF50 (8 bytes): LoopEnd__8SL_ParmsFv
int LoopEnd__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024CF58 (4 bytes): LoopEnd__8SL_ParmsFUi
void LoopEnd__8SL_ParmsFUi() {
}
}

extern "C" {
// The constants belong to the file that these copies come from: all 0, only lbl_802727EC is 1.
extern const float lbl_802727D4;
extern const float lbl_802727D8;
extern const float lbl_802727DC;
extern const float lbl_802727E0;
extern const float lbl_802727E4;
extern const float lbl_802727E8;
extern const float lbl_802727EC;
extern const float lbl_802727F0;
extern const float lbl_802727F4;

// 0x8024CF5C (8 bytes): Frequency__8SL_ParmsFv
int Frequency__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024CF64 (4 bytes): Frequency__8SL_ParmsFUi
void Frequency__8SL_ParmsFUi() {
}
}

extern "C" {
// 0x8024CF68 (12 bytes): MinDistance__8SL_ParmsFv
float MinDistance__8SL_ParmsFv() { return lbl_802727D4; }
}

extern "C" {
// 0x8024CF74 (4 bytes): MinDistance__8SL_ParmsFf
void MinDistance__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CF78 (12 bytes): MaxDistance__8SL_ParmsFv
float MaxDistance__8SL_ParmsFv() { return lbl_802727D8; }
}

extern "C" {
// 0x8024CF84 (4 bytes): MaxDistance__8SL_ParmsFf
void MaxDistance__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CF88 (12 bytes): InnerAngle__8SL_ParmsFv
float InnerAngle__8SL_ParmsFv() { return lbl_802727DC; }
}

extern "C" {
// 0x8024CF94 (4 bytes): InnerAngle__8SL_ParmsFf
void InnerAngle__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CF98 (12 bytes): OuterAngle__8SL_ParmsFv
float OuterAngle__8SL_ParmsFv() { return lbl_802727E0; }
}

extern "C" {
// 0x8024CFA4 (4 bytes): OuterAngle__8SL_ParmsFf
void OuterAngle__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CFA8 (8 bytes): OuterVolume__8SL_ParmsFv
int OuterVolume__8SL_ParmsFv() { return 1; }
}

extern "C" {
// 0x8024CFB0 (4 bytes): OuterVolume__8SL_ParmsFi
void OuterVolume__8SL_ParmsFi() {
}
}

extern "C" {
// 0x8024CFB4 (12 bytes): Occlusion__8SL_ParmsFv
float Occlusion__8SL_ParmsFv() { return lbl_802727E4; }
}

extern "C" {
// 0x8024CFC0 (4 bytes): Occlusion__8SL_ParmsFf
void Occlusion__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CFC4 (12 bytes): Obstruction__8SL_ParmsFv
float Obstruction__8SL_ParmsFv() { return lbl_802727E8; }
}

extern "C" {
// 0x8024CFD0 (4 bytes): Obstruction__8SL_ParmsFf
void Obstruction__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CFD4 (12 bytes): PlayChance__8SL_ParmsFv
float PlayChance__8SL_ParmsFv() { return lbl_802727EC; }
}

extern "C" {
// 0x8024CFE0 (4 bytes): PlayChance__8SL_ParmsFf
void PlayChance__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CFE4 (12 bytes): TimeValue__8SL_ParmsFv
float TimeValue__8SL_ParmsFv() { return lbl_802727F0; }
}

extern "C" {
// 0x8024CFF0 (4 bytes): TimeValue__8SL_ParmsFf
void TimeValue__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024CFF4 (12 bytes): TimeVariance__8SL_ParmsFv
float TimeVariance__8SL_ParmsFv() { return lbl_802727F4; }
}

extern "C" {
// 0x8024D000 (4 bytes): TimeVariance__8SL_ParmsFf
void TimeVariance__8SL_ParmsFf() {
}
}

extern "C" {
// 0x8024D004 (8 bytes): Polyphony__8SL_ParmsFv
int Polyphony__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D00C (4 bytes): Polyphony__8SL_ParmsFUi
void Polyphony__8SL_ParmsFUi() {
}
}

extern "C" {
// 0x8024D010 (8 bytes): PolyValue__8SL_ParmsFv
int PolyValue__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D018 (8 bytes): MaxPlayCount__8SL_ParmsFv
int MaxPlayCount__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D020 (4 bytes): MaxPlayCount__8SL_ParmsFUi
void MaxPlayCount__8SL_ParmsFUi() {
}
}

extern "C" {
// 0x8024D024 (8 bytes): NumItems__8SL_ParmsFv
int NumItems__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D02C (4 bytes): NumItems__8SL_ParmsFUi
void NumItems__8SL_ParmsFUi() {
}
}

extern "C" {
// 0x8024D030 (8 bytes): NumVars__8SL_ParmsFv
int NumVars__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D038 (4 bytes): NumVars__8SL_ParmsFUi
void NumVars__8SL_ParmsFUi() {
}
}

extern "C" {
// 0x8024D03C (8 bytes): BlockAlign__8SL_ParmsFv
int BlockAlign__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D044 (4 bytes): BlockAlign__8SL_ParmsFUs
void BlockAlign__8SL_ParmsFUs() {
}
}

extern "C" {
// 0x8024D048 (8 bytes): SampleFmt__8SL_ParmsFv
int SampleFmt__8SL_ParmsFv() { return 0; }
}

extern "C" {
// 0x8024D050 (120 bytes): __dt__15SL_DigitalParmsFv
void __dt__15SL_DigitalParmsFv(Owner60* self, int flags) {
    self->table = __vt__8SL_Parms;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D0C8 (76 bytes): ParmSize__15SL_DigitalParmsFv
int ParmSize__15SL_DigitalParmsFv(const Owner60* self) {
    int size;
    if (!self->child)
        size = 76;
    else
        size = self->child->Size() + 76;
    return size;
}
}

extern "C" {
// 0x8024D114 (8 bytes): LoopStart__15SL_DigitalParmsFv
int LoopStart__15SL_DigitalParmsFv(const Object1* self) { return self->field64; }
}

extern "C" {
// 0x8024D11C (8 bytes): LoopStart__15SL_DigitalParmsFUi
void LoopStart__15SL_DigitalParmsFUi(Object1* self, int value) { self->field64 = value; }
}

extern "C" {
// 0x8024D124 (8 bytes): LoopEnd__15SL_DigitalParmsFv
int LoopEnd__15SL_DigitalParmsFv(const Object1* self) { return self->field68; }
}

extern "C" {
// 0x8024D12C (8 bytes): LoopEnd__15SL_DigitalParmsFUi
void LoopEnd__15SL_DigitalParmsFUi(Object1* self, int value) { self->field68 = value; }
}

extern "C" {
// 0x8024D134 (8 bytes): PlayChance__15SL_DigitalParmsFv
float PlayChance__15SL_DigitalParmsFv(const Object1* self) { return self->field72; }
}

extern "C" {
// 0x8024D13C (8 bytes): PlayChance__15SL_DigitalParmsFf
void PlayChance__15SL_DigitalParmsFf(Object1* self, float value) { self->field72 = value; }
}

extern "C" {
// 0x8024D144 (8 bytes): TimeValue__15SL_DigitalParmsFv
float TimeValue__15SL_DigitalParmsFv(const Object1* self) { return self->field76; }
}

extern "C" {
// 0x8024D14C (8 bytes): TimeVariance__15SL_DigitalParmsFv
float TimeVariance__15SL_DigitalParmsFv(const Object1* self) { return self->field80; }
}

extern "C" {
// 0x8024D154 (8 bytes): Polyphony__15SL_DigitalParmsFv
unsigned int Polyphony__15SL_DigitalParmsFv(const Object1* self) { return self->field84 & 0xFF; }
}

extern "C" {
// 0x8024D15C (8 bytes): PolyValue__15SL_DigitalParmsFv
unsigned int PolyValue__15SL_DigitalParmsFv(const Object1* self) { return self->field84; }
}

extern "C" {
// 0x8024D164 (24 bytes): Polyphony__15SL_DigitalParmsFUi
void Polyphony__15SL_DigitalParmsFUi(Object1* self, unsigned int value) { self->field84 = (self->field84 & ~0xFF) | (value & 0xFF); }
}

extern "C" {
// 0x8024D17C (8 bytes): MaxPlayCount__15SL_DigitalParmsFv
unsigned int MaxPlayCount__15SL_DigitalParmsFv(const Object1* self) { return (self->field84 >> 8) & 0xFF; }
}

extern "C" {
// 0x8024D184 (24 bytes): MaxPlayCount__15SL_DigitalParmsFUi
void MaxPlayCount__15SL_DigitalParmsFUi(Object1* self, unsigned int value) { self->field84 = (self->field84 & ~0xFF00) | ((value & 0xFF) << 8); }
}

extern "C" {
// 0x8024D19C (8 bytes): Frequency__15SL_DigitalParmsFv
int Frequency__15SL_DigitalParmsFv(const Object1* self) { return self->field88; }
}

extern "C" {
// 0x8024D1A4 (8 bytes): Frequency__15SL_DigitalParmsFUi
void Frequency__15SL_DigitalParmsFUi(Object1* self, int value) { self->field88 = value; }
}

extern "C" {
// 0x8024D1AC (8 bytes): BlockAlign__15SL_DigitalParmsFv
unsigned short BlockAlign__15SL_DigitalParmsFv(const Object1* self) { return self->field92; }
}

extern "C" {
// 0x8024D1B4 (8 bytes): BlockAlign__15SL_DigitalParmsFUs
void BlockAlign__15SL_DigitalParmsFUs(Object1* self, unsigned short value) { self->field92 = value; }
}

extern "C" {
// 0x8024D1BC (120 bytes): __dt__14SL_StreamParmsFv
void __dt__14SL_StreamParmsFv(Owner60* self, int flags) {
    self->table = __vt__8SL_Parms;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D234 (76 bytes): ParmSize__14SL_StreamParmsFv
int ParmSize__14SL_StreamParmsFv(const Owner60* self) {
    int size;
    if (!self->child)
        size = 60;
    else
        size = self->child->Size() + 60;
    return size;
}
}

extern "C" {
// 0x8024D280 (8 bytes): TimeValue__14SL_StreamParmsFv
float TimeValue__14SL_StreamParmsFv(const Object2* self) { return self->field64; }
}

extern "C" {
// 0x8024D288 (8 bytes): TimeVariance__14SL_StreamParmsFv
float TimeVariance__14SL_StreamParmsFv(const Object2* self) { return self->field68; }
}

extern "C" {
// 0x8024D290 (8 bytes): Frequency__14SL_StreamParmsFv
int Frequency__14SL_StreamParmsFv(const Object2* self) { return self->field72; }
}

extern "C" {
// 0x8024D298 (8 bytes): Frequency__14SL_StreamParmsFUi
void Frequency__14SL_StreamParmsFUi(Object2* self, int value) { self->field72 = value; }
}

extern "C" {
// 0x8024D2A0 (8 bytes): BlockAlign__14SL_StreamParmsFv
unsigned short BlockAlign__14SL_StreamParmsFv(const Object2* self) { return self->field76; }
}

extern "C" {
// 0x8024D2A8 (8 bytes): BlockAlign__14SL_StreamParmsFUs
void BlockAlign__14SL_StreamParmsFUs(Object2* self, unsigned short value) { self->field76 = value; }
}

extern "C" {
// 0x8024D2B0 (120 bytes): __dt__16SL_SequenceParmsFv
void __dt__16SL_SequenceParmsFv(Owner60* self, int flags) {
    self->table = __vt__8SL_Parms;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D328 (8 bytes): ParmSize__16SL_SequenceParmsFv
int ParmSize__16SL_SequenceParmsFv() { return 64; }
}

extern "C" {
// 0x8024D330 (120 bytes): __dt__12SL_ListParmsFv
void __dt__12SL_ListParmsFv(Owner60* self, int flags) {
    self->table = __vt__8SL_Parms;
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024D3A8 (8 bytes): ParmSize__12SL_ListParmsFv
int ParmSize__12SL_ListParmsFv() { return 72; }
}

extern "C" {
// 0x8024D3B0 (8 bytes): NumItems__12SL_ListParmsFv
int NumItems__12SL_ListParmsFv(const Object3* self) { return self->field64; }
}

extern "C" {
// 0x8024D3B8 (8 bytes): NumVars__12SL_ListParmsFv
int NumVars__12SL_ListParmsFv(const Object3* self) { return self->field68; }
}

extern "C" {
// 0x8024D3C0 (8 bytes): TimeValue__12SL_ListParmsFv
float TimeValue__12SL_ListParmsFv(const Object3* self) { return self->field72; }
}

extern "C" {
// 0x8024D3C8 (8 bytes): TimeVariance__12SL_ListParmsFv
float TimeVariance__12SL_ListParmsFv(const Object3* self) { return self->field76; }
}

extern "C" {
// 0x8024D3D0 (8 bytes): NumItems__12SL_ListParmsFUi
void NumItems__12SL_ListParmsFUi(Object3* self, int value) { self->field64 = value; }
}

extern "C" {
// 0x8024D3D8 (8 bytes): NumVars__12SL_ListParmsFUi
void NumVars__12SL_ListParmsFUi(Object3* self, int value) { self->field68 = value; }
}

extern "C" {
// 0x8024D3E0 (8 bytes): TimeValue__12SL_ListParmsFf
void TimeValue__12SL_ListParmsFf(Object3* self, float value) { self->field72 = value; }
}

extern "C" {
// 0x8024D3E8 (8 bytes): TimeVariance__12SL_ListParmsFf
void TimeVariance__12SL_ListParmsFf(Object3* self, float value) { self->field76 = value; }
}

extern "C" {
// 0x8024D3F0 (8 bytes): Polyphony__12SL_ListParmsFv
unsigned int Polyphony__12SL_ListParmsFv(const Object3* self) { return self->field80 & 0xFF; }
}

extern "C" {
// 0x8024D3F8 (8 bytes): PolyValue__12SL_ListParmsFv
unsigned int PolyValue__12SL_ListParmsFv(const Object3* self) { return self->field80; }
}

extern "C" {
// 0x8024D400 (24 bytes): Polyphony__12SL_ListParmsFUi
void Polyphony__12SL_ListParmsFUi(Object3* self, unsigned int value) { self->field80 = (self->field80 & ~0xFF) | (value & 0xFF); }
}

extern "C" {
// 0x8024D418 (8 bytes): MaxPlayCount__12SL_ListParmsFv
unsigned int MaxPlayCount__12SL_ListParmsFv(const Object3* self) { return (self->field80 >> 8) & 0xFF; }
}

extern "C" {
// 0x8024D420 (24 bytes): MaxPlayCount__12SL_ListParmsFUi
void MaxPlayCount__12SL_ListParmsFUi(Object3* self, unsigned int value) { self->field80 = (self->field80 & ~0xFF00) | ((value & 0xFF) << 8); }
}

extern "C" {
// 0x8024D438 (52 bytes): __dt__11SL_ParmsMicFv
extern void* __vt__11SL_ParmsMic[];
void __dt__11SL_ParmsMicFv(Object60* self, int flags) {
    self->table = __vt__11SL_ParmsMic;
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024D46C (8 bytes): ParmSize__11SL_ParmsMicFv
int ParmSize__11SL_ParmsMicFv() { return 60; }
}

extern "C" {
// 0x8024D474 (56 bytes): clear__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__Fv
void clear__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__Fv(x_std::vector<Item8>* self) { self->clear(); }
}

extern "C" {
// 0x8024D4AC (68 bytes): clear__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv
void clear__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv(x_std::vector<Item24>* self) { self->clear(); }
}

extern "C" {
// 0x8024D4F0 (156 bytes): __dt__Q25x_std54vector_10PausedInfo_Q25x_std23allocator_10PausedInfo__Fv
void __dt__Q25x_std54vector_10PausedInfo_Q25x_std23allocator_10PausedInfo__Fv(x_std::vector<Item8>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024D58C (1212 bytes): insert__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FUiUiRC16CategorySettings
void insert__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FUiUiRC16CategorySettings(x_std::vector<Item24>* self, unsigned int index, unsigned int count, const Item24& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024DA48 (136 bytes): resize__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FUi16CategorySettings
void clear__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv(x_std::vector<Item24>* self);
void insert__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FUiUiRC16CategorySettings(x_std::vector<Item24>* self, unsigned int index, unsigned int count, const Item24& value);
void resize__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FUi16CategorySettings(x_std::vector<Item24>* self, unsigned int count, const Item24& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv(self);
    else if (count > length)
        insert__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FUiUiRC16CategorySettings(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x8024DAD0 (840 bytes): insert__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUiUiRCPv
void insert__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUiUiRCPv(x_std::vector<Item4>* self, unsigned int index, unsigned int count, const Item4& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024DE18 (164 bytes): resize__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUiPv
void resize__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUiPv(x_std::vector<Item4>* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        insert__Q25x_std34vector_Pv_Q25x_std13allocator_Pv__FUiUiRCPv(self, length, count - length, reinterpret_cast<const Item4&>(value));
    else if (count < length)
        self->erase(count, length - count);
}
}

extern "C" {
// 0x8024DEBC (912 bytes): insert__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUiUiRC11DiskRequest
void insert__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUiUiRC11DiskRequest(x_std::vector<Item8>* self, unsigned int index, unsigned int count, const Item8& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024E24C (40 bytes): __ct__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FRCQ25x_std23allocator_10SampleInfo_
IntVector* __ct__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FRCQ25x_std23allocator_10SampleInfo_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E274 (108 bytes): __dt__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__Fv
void clear__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__Fv(x_std::vector<Item12>* self);
void __dt__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__Fv(x_std::vector<Item12>* self, int flags) {
    clear__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024E2E0 (40 bytes): __ct__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FRCQ25x_std29allocator_16ItemInstancePair_
IntVector* __ct__Q25x_std66vector_16ItemInstancePair_Q25x_std29allocator_16ItemInstancePair__FRCQ25x_std29allocator_16ItemInstancePair_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E308 (40 bytes): __ct__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FRCQ25x_std24allocator_11DiskRequest_
IntVector* __ct__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FRCQ25x_std24allocator_11DiskRequest_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E330 (108 bytes): __dt__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__Fv
void clear__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__Fv(x_std::vector<Item8>* self);
void __dt__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__Fv(x_std::vector<Item8>* self, int flags) {
    clear__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024E39C (40 bytes): __ct__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FRCQ25x_std29allocator_16CategorySettings_
IntVector* __ct__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__FRCQ25x_std29allocator_16CategorySettings_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E3C4 (108 bytes): __dt__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv
void __dt__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv(x_std::vector<Item24>* self, int flags) {
    clear__Q25x_std66vector_16CategorySettings_Q25x_std29allocator_16CategorySettings__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024E430 (40 bytes): __ct__Q25x_std54vector_10PausedInfo_Q25x_std23allocator_10PausedInfo__FRCQ25x_std23allocator_10PausedInfo_
IntVector* __ct__Q25x_std54vector_10PausedInfo_Q25x_std23allocator_10PausedInfo__FRCQ25x_std23allocator_10PausedInfo_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024E458 (156 bytes): erase__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FP11DiskRequest
Item8* erase__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FP11DiskRequest(x_std::vector<Item8>* self, Item8* position) {
    return self->erase(position);
}
}

extern "C" {
// 0x8024E4F4 (80 bytes): insert__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FP11DiskRequestRC11DiskRequest
int insert__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FP11DiskRequestRC11DiskRequest(Argument0_fn_8024E4F4* argument0, int argument1, int argument2) {
    int value18 = argument0->field4;
    insert__Q25x_std56vector_11DiskRequest_Q25x_std24allocator_11DiskRequest__FUiUiRC11DiskRequest(reinterpret_cast<x_std::vector<Item8>*>(argument0), argument1 - value18 >> 3, 1, *reinterpret_cast<const Item8*>(argument2));
    return argument0->field4 + (argument1 - value18 >> 3 << 3);
}
}

extern "C" {
// 0x8024E544 (8 bytes): SetSeconds__9AudioTimeFi
// Name INFERRED (not recovered): describes what the code does.
void SetSeconds__9AudioTimeFi(Object3* self, int value) { self->field0 = value; }
}

extern "C" {
// 0x8024E54C (8 bytes): SetMilliseconds__9AudioTimeFi
// Name INFERRED (not recovered): describes what the code does.
void SetMilliseconds__9AudioTimeFi(Object3* self, unsigned short value) { self->field4 = value; }
}

extern "C" {
// 0x8024E554 (984 bytes): insert__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUiUiRC10SampleInfo
void insert__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUiUiRC10SampleInfo(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value) {
    self->insert(index, count, value);
}
}

extern "C" {
// 0x8024E92C (180 bytes): erase__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FP10SampleInfo
Item12* erase__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FP10SampleInfo(x_std::vector<Item12>* self, Item12* position) { return reinterpret_cast<Item12*>(reinterpret_cast<x_std::vector<CopiedItem12>*>(self)->erase(reinterpret_cast<CopiedItem12*>(position))); }
}

extern "C" {
// 0x8024E9E0 (140 bytes): push_back__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FRC10SampleInfo
void reserve__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUi(x_std::vector<Item12>* self, unsigned int count);
void push_back__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FRC10SampleInfo(x_std::vector<Item12>* self, const Item12& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024EA6C (92 bytes): insert__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FP10SampleInfoRC10SampleInfo
void insert__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUiUiRC10SampleInfo(x_std::vector<Item12>* self, unsigned int index, unsigned int count, const Item12& value);
Item12* insert__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FP10SampleInfoRC10SampleInfo(x_std::vector<Item12>* self, Item12* position, const Item12& value) {
    unsigned int index = static_cast<unsigned int>(position - self->first);
    insert__Q25x_std54vector_10SampleInfo_Q25x_std23allocator_10SampleInfo__FUiUiRC10SampleInfo(self, index, 1, value);
    return self->begin() + index;
}
}

extern "C" {
// 0x8024EAC8 (316 bytes): reserve__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FUi
void reserve__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FUi(x_std::vector<Item16>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024EC04 (56 bytes): clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv
void clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(x_std::vector<Item16>* self) { self->clear(); }
}

extern "C" {
// 0x8024EC3C (156 bytes): __dt__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__Fv
void __dt__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024ECD8 (292 bytes): reserve__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FUi
void reserve__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FUi(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024EDFC (32 bytes): __dt__17CVexxGameSettingsFv, destructor of a class that adds nothing to its base
void __dt__17CVexxGameSettingsFv(void* self, int flags) { __dt__13CGameSettingsFv(self, flags); }
}

extern "C" {
// 0x8024EE1C (184 bytes): Value__17CVexxGameSettingsCFiPCc
extern void* m_EmptyData__Q25x_std6string;
extern const void* _g_JinxedGame;
extern const char lbl_80272E70[], lbl_80272E78[];
const char* DataFileName__5CGameCFPCc(const void* game, const char* name);
char* x_strstr__FPCcT0(const char* text, const char* part);
int Value__13CGameSettingsCFiPCc(void* self, void* argument, const char* fileName);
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
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int Value__17CVexxGameSettingsCFiPCc(void* self, void* argument, const char* name) {
    int result = 0;
    String fileName(DataFileName__5CGameCFPCc(_g_JinxedGame, name));
    fileName.ToUpper();
    if (!x_strstr__FPCcT0(fileName.data, lbl_80272E70) && !x_strstr__FPCcT0(fileName.data, lbl_80272E78))
        result = Value__13CGameSettingsCFiPCc(self, argument, fileName.data);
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
// 0x8024EEDC (40 bytes): __ct__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FRCQ25x_std16allocator_PFv_v_
IntVector* __ct__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FRCQ25x_std16allocator_PFv_v_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024EF04 (32 bytes): fill_PP9CGeometry_P9CGeometry___5x_stdFPP9CGeometryPP9CGeometryRCP9CGeometry
void fill_PP9CGeometry_P9CGeometry___5x_stdFPP9CGeometryPP9CGeometryRCP9CGeometry(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x8024EF24 (32 bytes): fill_PP8CHistory_P8CHistory___5x_stdFPP8CHistoryPP8CHistoryRCP8CHistory
void fill_PP8CHistory_P8CHistory___5x_stdFPP8CHistoryPP8CHistoryRCP8CHistory(int* first, int* last, const int& value) {
    for (; first != last; ++first)
        *first = value;
}
}

extern "C" {
// 0x8024EF44 (112 bytes): push_back__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FRCPFv_v
void reserve__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FRCPFv_v(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024EFB4 (72 bytes): Make__13CAsteroidBeltFPCcPCcPCc
void Make__13CAsteroidBeltFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__13CAsteroidBeltFPCcPCcPCc(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024EFFC (72 bytes): Make__14CCentralIslandFPCcPCcPCc
void Make__14CCentralIslandFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__14CCentralIslandFPCcPCcPCc(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F044 (72 bytes): Make__7CCloudsFPCcPCcPCc
void Make__7CCloudsFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__7CCloudsFPCcPCcPCc(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F08C (72 bytes): Make__7CMeteorFPCcPCcPCc
void Make__7CMeteorFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__7CMeteorFPCcPCcPCc(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F0D4 (72 bytes): Make__12COuterIslandFPCcPCcPCc
void Make__12COuterIslandFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__12COuterIslandFPCcPCcPCc(operator new(632), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F11C (72 bytes): Make__7CPlanetFPCcPCcPCc
void Make__7CPlanetFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__9CBackdropFPCcPCcPCc(operator new(616), argument0, argument1, argument2);
}
}

extern "C" {
// 0x8024F164 (68 bytes): __dt__13CGamePathNodeFv
void __dt__9CPathNodeFv(void* self, int argument);
void __dt__13CGamePathNodeFv(void* self, int flags) {
    __dt__9CPathNodeFv(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024F1A8 (68 bytes): __dt__9CGamePathFv
void __dt__5CPathFv(void* self, int argument);
void __dt__9CGamePathFv(void* self, int flags) {
    __dt__5CPathFv(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024F1EC (68 bytes): __dt__12CGameNavNodeFv
void __dt__8CNavNodeFv(void* self, int argument);
void __dt__12CGameNavNodeFv(void* self, int flags) {
    __dt__8CNavNodeFv(self, 0);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x8024F230 (32 bytes): __dt__12CGameNavDataFv, destructor of a class that adds nothing to CNavData
void __dt__12CGameNavDataFv(void* self, int flags) { __dt__8CNavDataFv(self, flags); }
}

extern "C" {
// 0x8024F250 (52 bytes): swap__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FRQ25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__
struct Range12 {
    int word0, first, last, capacity;
};
inline void Exchange(int& a, int& b) {
    int old = a;
    a = b;
    b = old;
}
void swap__Q25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__FRQ25x_std40vector_PFv_v_Q25x_std16allocator_PFv_v__(Range12* self, Range12* other) {
    Exchange(self->first, other->first);
    Exchange(self->last, other->last);
    Exchange(self->capacity, other->capacity);
}
}

extern "C" {
// 0x8024F284 (68 bytes): clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv
void clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(x_std::vector<Item12>* self) { self->clear(); }
}

extern "C" {
// 0x8024F2C8 (40 bytes): __ct__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRCQ25x_std19allocator_7vector3_
IntVector* __ct__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRCQ25x_std19allocator_7vector3_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024F2F0 (108 bytes): __dt__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv
void clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(x_std::vector<Item12>* self);
void __dt__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(x_std::vector<Item12>* self, int flags) {
    clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024F35C (156 bytes): __dt__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__Fv
void __dt__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__Fv(x_std::vector<Item4>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8024F3F8 (292 bytes): reserve__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FUi
void reserve__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FUi(x_std::vector<Item4>* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x8024F51C (40 bytes): __ct__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FRCQ25x_std29allocator_P15CLevelEntryTask_
IntVector* __ct__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FRCQ25x_std29allocator_P15CLevelEntryTask_(IntVector* self) { return self->init(); }
}

extern "C" {
// 0x8024F544 (112 bytes): push_back__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FRCP15CLevelEntryTask
void reserve__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FUi(x_std::vector<Item4>* self, unsigned int count);
void push_back__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FRCP15CLevelEntryTask(x_std::vector<Item4>* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x8024F5B4 (16 bytes): pop_back__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__Fv
void pop_back__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__Fv(IntVector* self) { self->pop_back(); }
}

extern "C" {
// 0x8024F5C4 (52 bytes): swap__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FRQ25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__
void swap__Q25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__FRQ25x_std66vector_P15CLevelEntryTask_Q25x_std29allocator_P15CLevelEntryTask__(Argument0_fn_8024F5C4* argument0, Argument1_fn_8024F5C4* argument1) {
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
// 0x8024F5F8 (244 bytes): __ct__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUiUiUi23CVexxPoolAllocatorIndexUiUi
extern const char lbl_80274F18[];
void* x_fn_malloc__FiPCci(unsigned int size, const char* name, int flags);
struct CSmallBlockAllocator {
    int words[7];
    CSmallBlockAllocator(void* memory, unsigned int size, unsigned int blockSize) __asm__("__20CSmallBlockAllocatorPvUiUi");
};
// Allocator for items of one size.
struct SizeAllocator {
    int words[10];
    SizeAllocator(unsigned int itemSize, int argument1, int argument2, int argument3, CSmallBlockAllocator* blocks) __asm__("__ct__13CMemoryBucketFUiUiiUiP20CSmallBlockAllocator");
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
    void Init(SizeLock source) {  // default construction in place, as the containers do it
        lock = source;
        blocks = 0;
    }
};
SizeAllocators* __ct__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUiUiUi23CVexxPoolAllocatorIndexUiUi(SizeAllocators* self, int argument0, unsigned int count, int argument1, const SizeLock&, int argument2, int argument3,
                            unsigned int blockCount) {
    self->Init(self->lock);
    if (blockCount) {
        unsigned int size = blockCount * 4096;
        void* memory = x_fn_malloc__FiPCci(size, lbl_80274F18, 0);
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
