// Vexx (GJXP51) - CSwooshDefinition and CSwooshManager: the kinds of swooshes and their file
// Range: 0x800A58DC - 0x800A6174. INFERRED: the file name, from the class.
// Owns .rodata 0x80265C18-0x80266020.
#include "game/swoosh_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80265C18[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80265C44[] = "OS HALTED in DebugHalt()\n";
// No function here reads these: they belong to functions that the original linker removed.
extern const float lbl_80265C60 = 20.0f;
extern const int lbl_80265C64 = 128;

class CTextFile {
public:
    // The last token. Its value is stored as a string, a float and an integer.
    struct tokentype {
        int type;
        char text[1028];            // 4
        float number;               // 1032
        int integer;                // 1036
        int words1040[2];
        int count;                  // 1048: values that follow a name
        char words1052[2052];
    };
    int words[548];
    CTextFile();
    ~CTextFile();
};

struct LevelLess {};
struct LevelAllocator {
    LevelAllocator() {}
};
struct InsertResult {
    TextureIndexIterator where;
    bool added;                     // 8
    InsertResult(const TextureIndexIterator& where_, const bool& added_) : where(where_), added(added_) {}
};

extern "C" {
void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
char* x_strcpy__FPcPCc(char*, const char*);
int x_strcmp__FPCcT0(const char*, const char*);


TextureIndexMap* __ct__Q25x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCQ25x_std14less_P6CLevel_RCQ25x_std12allocator_i_(TextureIndexMap*, const LevelLess&, const LevelAllocator&);
void __dt__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv(TextureIndexMap*, int flags);
TextureIndexIterator find__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevel(TextureIndexMap*, CLevel* const& level);
TextureIndexIterator end__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv(TextureIndexMap*);
TextureIndexIterator find_nearest__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevelRb(TextureIndexMap*, CLevel* const& level, bool& exists);
void* allocate_node__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FUi(char* allocator, unsigned int size);
void insertNode__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__PQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__(TextureIndexMap*, TextureIndexNode* entry, TextureIndexNode* above);
InsertResult make_pair_Q313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iteratorRCb(const TextureIndexIterator&, const bool& added);

void __ct__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCQ25x_std31allocator_P17CSwooshDefinition_(DefinitionList*, const char& allocator);
void __dt__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(DefinitionList*, int flags);
bool IsEmptyDefinitions(const DefinitionList*);
CSwooshDefinition** front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(DefinitionList*);
void pop_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(DefinitionList*);
void push_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCP17CSwooshDefinition(DefinitionList*, CSwooshDefinition* const&);
DefinitionList::iterator begin__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(DefinitionList*);
DefinitionList::iterator end__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(DefinitionList*);

int GetToken__9CTextFileFPQ29CTextFile9tokentypei(CTextFile*, CTextFile::tokentype*, int);
int __eq__Q29CTextFile9tokentypeCFPCc(const CTextFile::tokentype*, const char*);
int Get__9CTextFileFPf(CTextFile*, float*);
int Get__9CTextFileFPi(CTextFile*, int*);
int Get__9CTextFileFPUi(CTextFile*, unsigned int*);
int LoadTextFile__9CTextFileFPCc(CTextFile*, const char*, int);


// 0x800A58DC (256 bytes): __ct__17CSwooshDefinitionFv
CSwooshDefinition* __ct__17CSwooshDefinitionFv(CSwooshDefinition* self) {
    __ct__Q25x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCQ25x_std14less_P6CLevel_RCQ25x_std12allocator_i_(&self->textures, LevelLess(), LevelAllocator());
    self->name[0] = 0;
    self->verts = 3;
    x_strcpy__FPcPCc(self->textureName, "num.tga");
    self->sizeStart = 1.0f;
    self->sizeEnd = 1.0f;
    self->startAlphaAll = 255.0f;
    self->fadeAll = 0;
    self->timeFadeAll = 1.0f;
    self->timeEndAll = 1.0f;
    self->timeEndSeg = 1.0f;
    self->timeFadeSeg = 0.7f;
    self->texWidth = 1.0f;
    self->tiles = 1.0f;
    self->sideColorStart[0] = 255;
    self->sideColorEnd[0] = 255;
    self->useRotate = 0;
    self->useScale = 0;
    self->useColor = 0;
    self->useVertAlpha = 0;
    self->shape = 0;
    self->playType = 0;
    self->texFps = 60.0f;
    self->texType = 0;
    self->texBlendType = 1;
    self->type = 0;
    self->sampleFps = 20.0f;
    self->useSplines = 0;
    self->alignScreen = 1;
    self->swipeType = 0;
    self->hotpointName[0] = 0;
    return self;
}

static inline void constructNode(TextureIndexNode* entry, const TextureIndexNode& source) {
    new (reinterpret_cast<x_std_PlacementNewDummy*>(entry)) TextureIndexNode(source);
}
static inline CLevel* const& KeyOf(const TextureIndex& value) { return value.level; }
static inline InsertResult insertTexture(TextureIndexMap* map, const TextureIndex& value) {
    TextureIndexIterator where;
    bool exists;
    where = find_nearest__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevelRb(map, KeyOf(value), exists);
    if (exists)
        return InsertResult(where, false);
    ++map->count;
    TextureIndexNode* entry = static_cast<TextureIndexNode*>(allocate_node__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FUi(&map->compare, sizeof(TextureIndexNode)));
    constructNode(entry, TextureIndexNode(value));
    insertNode__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FPQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__PQ213x_std_private38x_rb_node_Q25x_std17pair_CP6CLevel_i__(map, entry, where.node);
    return make_pair_Q313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__8iteratorRCb(TextureIndexIterator(entry, map), true);
}

// 0x800A59DC (376 bytes): SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli
void SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(CSwooshDefinition* self, CLevel* level, int index) {
    TextureIndexIterator found = find__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__FRCP6CLevel(&self->textures, level);
    if (end__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv(&self->textures) != found) {
        found.node->value.index = index;
    } else {
        TextureIndex value;
        value.level = level;
        value.index = index;
        insertTexture(&self->textures, value);
    }
}
}

inline CSwooshDefinition* CSwooshManager::AddSwooshDefinition() {
    CSwooshDefinition* definition = 0;
    definition = __ct__17CSwooshDefinitionFv(static_cast<CSwooshDefinition*>(__nw__FUi(sizeof(CSwooshDefinition))));
    push_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCP17CSwooshDefinition(&definitions, definition);
    ++count;
    return definition;
}

// The values of a definition in a file.
enum FieldType { kInteger, kString, kFloat, kFloats, kColors, kBits };
struct SwooshField {
    const char* name;
    int type;
    int offset;
    int count;
};
#define FIELD(name, type, field, count) {name, type, reinterpret_cast<int>(&static_cast<CSwooshDefinition*>(0)->field), count}
static const SwooshField sFields[] = {
    FIELD("SWOOSH", kString, name, 0),
    FIELD("VERTS", kInteger, verts, 0),
    FIELD("TEXTURE_NAME", kString, textureName, 0),
    FIELD("SIZE_START", kFloat, sizeStart, 0),
    FIELD("SIZE_END", kFloat, sizeEnd, 0),
    FIELD("START_ALPHA_ALL", kFloat, startAlphaAll, 0),
    FIELD("FADE_ALL", kInteger, fadeAll, 0),
    FIELD("TIME_FADE_ALL", kFloat, timeFadeAll, 0),
    FIELD("TIME_END_ALL", kFloat, timeEndAll, 0),
    FIELD("TIME_END_SEG", kFloat, timeEndSeg, 0),
    FIELD("TIME_FADE_SEG", kFloat, timeFadeSeg, 0),
    FIELD("TEX_WIDTH", kFloat, texWidth, 0),
    FIELD("TILES", kFloat, tiles, 0),
    FIELD("SIDE_COLOR_START", kColors, sideColorStart, 8),
    FIELD("SIDE_COLOR_END", kColors, sideColorEnd, 8),
    FIELD("USE_ROTATE", kInteger, useRotate, 0),
    FIELD("USE_SCALE", kInteger, useScale, 0),
    FIELD("USE_COLOR", kInteger, useColor, 0),
    FIELD("USE_VERT_ALPHA", kInteger, useVertAlpha, 0),
    FIELD("SHAPE", kInteger, shape, 0),
    FIELD("PLAY_TYPE", kInteger, playType, 0),
    FIELD("TYPE", kInteger, type, 0),
    FIELD("TEXTYPE", kInteger, texType, 0),
    FIELD("TEXBLENDTYPE", kInteger, texBlendType, 0),
    FIELD("TEX_FPS", kFloat, texFps, 0),
    FIELD("SAMPLE_FPS", kFloat, sampleFps, 0),
    FIELD("USE_SPLINES", kInteger, useSplines, 0),
    FIELD("ALIGN_SCREEN", kInteger, alignScreen, 0),
    FIELD("SWIPE_TYPE", kInteger, swipeType, 0),
    FIELD("HOTPOINT_NAME", kString, hotpointName, 0),
    FIELD("TEXTURE_BITSET", kBits, textureBitset, 2),
    {0, 0, 0, 0}
};

// Written out at each use: as an argument of an inline function the offset would be read again in every loop.
#define FIELD_AT(T, index) \
    reinterpret_cast<T*>(reinterpret_cast<char*>(definition) + (sFields[i].offset + (index) * sizeof(T)))

// 0x800A5B54 (1024 bytes): LoadSwooshDefinitions__14CSwooshManagerFR9CTextFile
int CSwooshManager::LoadSwooshDefinitions(CTextFile& file) {
    CTextFile::tokentype token;
    CSwooshDefinition* definition = 0;
    while (GetToken__9CTextFileFPQ29CTextFile9tokentypei(&file, &token, 0)) {
        if (__eq__Q29CTextFile9tokentypeCFPCc(&token, "SWOOSH"))
            definition = AddSwooshDefinition();
        for (int i = 0; sFields[i].name; ++i) {
            if (__eq__Q29CTextFile9tokentypeCFPCc(&token, sFields[i].name)) {
                switch (sFields[i].type) {
                case kString:
                    x_strcpy__FPcPCc(FIELD_AT(char, 0), token.text);
                    break;
                case kInteger:
                    *FIELD_AT(int, 0) = token.integer;
                    break;
                case kFloat:
                    *FIELD_AT(float, 0) = token.number;
                    break;
                case kFloats:
                    for (int j = 0; j < token.count; ++j)
                        Get__9CTextFileFPf(&file, FIELD_AT(float, j));
                    break;
                case kColors:
                    for (int j = 0; j < token.count; ++j)
                        Get__9CTextFileFPi(&file, FIELD_AT(int, j));
                    break;
                case kBits:
                    for (int j = 0; j < token.count; ++j)
                        Get__9CTextFileFPUi(&file, FIELD_AT(unsigned int, j));
                    break;
                }
            }
        }
    }
    DefinitionList::iterator it;
    for (it = begin__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&definitions); it != end__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&definitions); ++it) {
        CSwooshDefinition*& swoosh = *it;
        for (int i = 0; i < 8; ++i) {
            swoosh->endRed[i] = swoosh->sideColorEnd[i] >> 16 & 255;
            swoosh->startRed[i] = swoosh->sideColorStart[i] >> 16 & 255;
            swoosh->endGreen[i] = swoosh->sideColorEnd[i] >> 8 & 255;
            swoosh->startGreen[i] = swoosh->sideColorStart[i] >> 8 & 255;
            swoosh->endBlue[i] = swoosh->sideColorEnd[i] & 255;
            swoosh->startBlue[i] = swoosh->sideColorStart[i] & 255;
            swoosh->endAlpha[i] = swoosh->sideColorEnd[i] >> 24;
            swoosh->startAlpha[i] = swoosh->sideColorStart[i] >> 24;
        }
    }
    return 1;
}

extern "C" {
void DeleteAll__14CSwooshManagerFv(CSwooshManager* self);

// 0x800A5F54 (64 bytes): __ct__14CSwooshManagerFv
CSwooshManager* __ct__14CSwooshManagerFv(CSwooshManager* self) {
    char allocator;
    __ct__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__FRCQ25x_std31allocator_P17CSwooshDefinition_(&self->definitions, allocator);
    self->count = 0;
    return self;
}

// 0x800A5F94 (76 bytes): __dt__14CSwooshManagerFv
void __dt__14CSwooshManagerFv(CSwooshManager* self, int flags) {
    DeleteAll__14CSwooshManagerFv(self);
    __dt__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&self->definitions, 2);
    if (flags & 1)
        __builtin_delete(self);
}

static inline void destroyDefinition(CSwooshDefinition* self) {
    if (self) {
        __dt__Q213x_std_private172x_tree_P6CLevel_Q25x_std17pair_CP6CLevel_i__Q35x_std63map_P6CLevel_i_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__5x_Kfn_Q25x_std14less_P6CLevel__Q25x_std12allocator_i__Fv(&self->textures, 2);
        __builtin_delete(self);
    }
}

// 0x800A5FE0 (108 bytes): DeleteAll__14CSwooshManagerFv
void DeleteAll__14CSwooshManagerFv(CSwooshManager* self) {
    while (!IsEmptyDefinitions(&self->definitions)) {
        destroyDefinition(*front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&self->definitions));
        pop_front__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&self->definitions);
    }
}

// 0x800A604C (168 bytes): GetSwooshDefinition__14CSwooshManagerFPCc
CSwooshDefinition* GetSwooshDefinition__14CSwooshManagerFPCc(CSwooshManager* self, const char* name) {
    DefinitionList::iterator it;
    for (it = begin__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&self->definitions); it != end__Q25x_std68list_P17CSwooshDefinition_Q25x_std31allocator_P17CSwooshDefinition__Fv(&self->definitions); ++it) {
        CSwooshDefinition*& swoosh = *it;
        if (x_strcmp__FPCcT0(swoosh->name, name) == 0)
            return swoosh;
    }
    return 0;
}

// 0x800A60F4 (128 bytes): LoadSwooshDefinitions__14CSwooshManagerFPCc
int LoadSwooshDefinitions__14CSwooshManagerFPCc(CSwooshManager* self, const char* path) {
    CTextFile file;
    if (!LoadTextFile__9CTextFileFPCc(&file, path, 0))
        return 0;
    return self->LoadSwooshDefinitions(file);
}
}
