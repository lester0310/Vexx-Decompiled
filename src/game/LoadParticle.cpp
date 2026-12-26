// Vexx (GJXP51) - load_particle
// INFERRED: the file name, from the class.
// Range: 0x8008E0C0 - 0x800946F4. CLoadParticle: reads particle, emitter and effect definitions from their
// text files, and loads the textures and meshes that they name.
#include "game/load_particle_types.hpp"
#include "game/emit_def.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802633B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802633E4[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_80263400 = 0.0f;
extern const char lbl_80263404[] = "Filename not saved in release builds.";
}

struct x_std_PlacementNewDummy;
void* operator new(unsigned int, x_std_PlacementNewDummy*);
inline void* operator new(unsigned int, x_std::string* place) { return place; }

// Two trees with the CRC of a name as key: one to numbers, one to meshes. Each has its own copies of the code.
template <class Value> struct HashEntry {
    CStringHash key;
    Value value;
    HashEntry(const CStringHash& key_, const Value& value_) : key(key_), value(value_) {}
};

struct NumberNode {
    typedef HashEntry<int> Entry;
    NumberNode* left;
    NumberNode* right;              // 4
    NumberNode* parent;             // 8
    Entry entry;                    // 12
    int color;                      // 20
    NumberNode(const Entry& source) __asm__("__ct__Q213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__FRCQ25x_std22pair_C11CStringHash_i_");
    ~NumberNode();                  // __dt__Q213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__Fv
};

struct MeshNode {
    typedef HashEntry<CGeometry*> Entry;
    MeshNode* left;
    MeshNode* right;                // 4
    MeshNode* parent;               // 8
    Entry entry;                    // 12
    int color;                      // 20
    MeshNode(const Entry& source) __asm__("__ct__Q213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__FRCQ25x_std32pair_C11CStringHash_P9CGeometry_");
    ~MeshNode();                    // __dt__Q213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__Fv
};

template <class Node> struct HashTree;

template <class Node> struct HashIterator {
    Node* position;
    HashTree<Node>* owner;
    HashIterator() : position(0), owner(0) {}
    HashIterator(Node* position_, HashTree<Node>* owner_) : position(position_), owner(owner_) {}
    HashIterator(const HashIterator& other) : position(other.position), owner(other.owner) {}
    bool operator!=(const HashIterator& other) const {
        bool different = true;
        if (position == other.position)
            different = false;
        return different;
    }
    HashIterator& operator++() {
        if (position->right != owner->nil) {
            position = position->right;
            while (position->left != owner->nil)
                position = position->left;
        } else {
            Node* above = position->parent;
            while (above != owner->nil && position == above->right) {
                position = above;
                above = above->parent;
            }
            position = above;
        }
        return *this;
    }
};

struct TreeAllocator {
    char unused;
    TreeAllocator() {}
};

struct TreeLess {
    char unused;
    TreeLess() : unused(0) {}
};

template <class Node> struct HashTree {
    TreeLess less;
    TreeAllocator allocator;        // 1
    Node* root;                     // 4
    Node* nil;                      // 8
    int words12[12];
    unsigned int count;             // 60
};

typedef HashIterator<NumberNode> NumberIterator;
typedef HashIterator<MeshNode> MeshIterator;

struct NumberResult {
    NumberIterator where;
    bool added;
    NumberResult(const NumberIterator& where_, const bool& added_) : where(where_), added(added_) {}
};
struct MeshResult {
    MeshIterator where;
    bool added;
    MeshResult(const MeshIterator& where_, const bool& added_) : where(where_), added(added_) {}
};

struct NumberMap : HashTree<NumberNode> {
    NumberMap(const TreeLess& = TreeLess(), const TreeAllocator& = TreeAllocator()) __asm__("__ct__Q25x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRCQ25x_std19less_11CStringHash_RCQ25x_std12allocator_i_");
    ~NumberMap();                   // __dt__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__Fv
    NumberIterator treeFind(const CStringHash& key) __asm__("find__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__CFRC11CStringHash");
    NumberIterator find(const CStringHash& key) { return treeFind(key); }
    NumberIterator treeEnd() __asm__("end__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__CFv");
    NumberIterator end() { return treeEnd(); }
    NumberIterator findNearest(const CStringHash& key, bool& exists) __asm__("find_nearest__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FRC11CStringHashRb");
    void link(NumberNode* entry, NumberNode* above) __asm__("insertNode__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FPQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__PQ213x_std_private43x_rb_node_Q25x_std22pair_C11CStringHash_i__");
    NumberResult insert(const NumberNode::Entry& entry);
};
struct MeshMap : HashTree<MeshNode> {
    MeshMap(const TreeLess& = TreeLess(), const TreeAllocator& = TreeAllocator()) __asm__("__ct__Q25x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRCQ25x_std19less_11CStringHash_RCQ25x_std22allocator_P9CGeometry_");
    ~MeshMap();                     // __dt__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv
    MeshIterator treeFind(const CStringHash& key) __asm__("find__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHash");
    MeshIterator find(const CStringHash& key) { return treeFind(key); }
    MeshIterator treeBegin() __asm__("GetPhyRandVelocity__8CPartDef");
    MeshIterator begin() { return treeBegin(); }
    MeshIterator treeEnd() __asm__("end__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv");
    MeshIterator end() { return treeEnd(); }
    MeshIterator findNearest(const CStringHash& key, bool& exists) __asm__("find_nearest__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHashRb");
    void link(MeshNode* entry, MeshNode* above) __asm__("insertNode__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FPQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__PQ213x_std_private53x_rb_node_Q25x_std32pair_C11CStringHash_P9CGeometry__");
    void clear() __asm__("erase__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FQ313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iterator");
    MeshResult insert(const MeshNode::Entry& entry);
};

// x_std::vector<int>
struct NumberVector {
    TreeAllocator allocator;
    int* first;                     // 4
    int* last;                      // 8
    int* limit;                     // 12
    NumberVector(const TreeAllocator& = TreeAllocator()) __asm__("__ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_");
    ~NumberVector();                // __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv
    void reserve(unsigned int count) __asm__("reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi");
    void push_back(const int& value) __asm__("push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi");
    int* begin() { return first; }
    int* end() { return last; }
    unsigned int size() const { return last - first; }
};

struct CGeometry {
    char bytes0[52];
    CGeometry(const char* fileName, int, int, int) __asm__("__ct__9CGeometryFPCciScPC20CStreamFileNamesList");
    virtual ~CGeometry();
    static void* operator new(unsigned int size) __asm__("__nw__19CGameClassAllocatorUi");
};

// A file of files: an entry says where one starts and how long it is.
struct CTreeFile {
    struct Entry {
        int offset, size, word8, word12;
        int Size() const { return size; }
    };
    int words0[2];
    Entry* entries;                 // 8
    int words12[2];
    char* base;                     // 20
    int FindFileByName(const char* name) const __asm__("FindFileByName__9CTreeFileCFPCc");
    const Entry& GetEntry(int index) const { return entries[index]; }
};

struct CTextFile {
    struct tokentype {
        int type;
        char bytes4[1044];
        int count;                  // 1048
        char bytes1052[2052];
        int operator==(const char* text) const __asm__("__eq__Q29CTextFile9tokentypeCFPCc");
    };
    int line;                       // 0
    char bytes4[2084];
    int length;                     // 2088
    int words2092[2];
    char* text;                     // 2100
    char bytes2104[88];
    CTextFile() __asm__("__ct__9CTextFileFv");
    ~CTextFile();
    int LoadTextFile(const char* name, int) __asm__("LoadTextFile__9CTextFileFPCc");
    int LoadTextFile(char* text, int size) __asm__("LoadTextFile__9CTextFileFPci");
    int GetToken(tokentype* token, int) __asm__("GetToken__9CTextFileFPQ29CTextFile9tokentypei");
    int Get(float* value) __asm__("Get__9CTextFileFPf");
    int Get(int* value) __asm__("Get__9CTextFileFPi");
    int Get(char* word) __asm__("Get__9CTextFileFPc");
    int Get(Vector4* value) __asm__("Get__9CTextFileFP7vector4");
    int Get(x_std::string* word) __asm__("Get__9CTextFileFPQ25x_std6string");
    int Get(unsigned int* value) __asm__("Get__9CTextFileFPUi");
    int Get(tokentype* token) __asm__("GetSectionToken__9CTextFileFPQ29CTextFile9tokentype");
    int GetPosition() const;
    void UnloadTextFile() __asm__("UnloadTextFile__9CTextFileFv");
};

struct CGame;
struct CDebug;
// The keyword functions of the definition.
extern "C" {
int GetAlignType__8CPartDefFPc(const char* name);
int GetPlayType__8CPartDefFPc(const char* name);
int GetTexAlignType__8CPartDefFPc(const char* name);
int GetTexBlendType__8CPartDefFPc(const char* name);
int GetColorPickType__8CPartDefFPc(const char* name);
int GetColorRampType__8CPartDefFPc(const char* name);
int GetPulsePlayType__8CPartDefFPc(const char* name);
int GetDrawOrderType__8CPartDefFPc(const char* name);
void SetFramesPerTexture__8CPartDefFi(CPartDef* definition, int frames);
}

struct CTextFilePosition {
    int offset;                     // 0
    int line;                       // 4
};

// Reads the links of a definition from the text of an open file.
struct CPlainTextFileParser {
    char bytes[5312];
    CPlainTextFileParser(const char* fileName) __asm__("__ct__20CPlainTextFileParserFPCc");
    ~CPlainTextFileParser();
    void Attach(CTextFile* file) __asm__("Load__20CPlainTextFileParserFP9CTextFile");
    void RestorePosition(const CTextFilePosition* position);
    void GetNext() __asm__("GetNext__20CPlainTextFileParserFv");
};

extern "C" const char lbl_8026F708[];       // "_simpleadd", defined in the file of CEmitDef (0x8012AFD0)

struct CEffectSys;

// Definition of an emitter, read from its text file.
struct CEffectSys {
    CPartDef* FindPartDef(CStringHash name) __asm__("FindPartDef__10CEffectSysF11CStringHash");
    CEmitDef* FindEmitDef(CStringHash name) __asm__("FindEmitDef__10CEffectSysF11CStringHash");
    CEffect* FindEffect(CStringHash name) __asm__("FindEffect__10CEffectSysF11CStringHash");
    int AddPartDef(CPartDef* definition) __asm__("__dt__17CActorModeDetails");
    int AddEmitDef(const CEmitDef& definition) __asm__("AddEmitDef__10CEffectSysFRC8CEmitDef");
    int AddEffect(const CEffect& effect) __asm__("AddEffect__10CEffectSysFRC7CEffect");
    int AddSimpleEffect(const x_std::string& name, CPartDef* partDef, CEmitDef* emitDef, Matrix4* matrix, Vector3* scale, Vector3* rotate,
        Vector3* translate) __asm__("AddSimpleEffect__10CEffectSysFRCQ25x_std6stringP8CPartDefP8CEmitDefP7matrix4P7vector3P7vector3P7vector3");
};

struct CSwooshDefinition {
    char bytes0[132];
    char textureName[380];          // 132
    int type;                       // 512: 2 has no texture
    char bytes516[16];
    int textureCount;               // 532
    char bytes536[464];
    struct Bits {
        unsigned int words[2];
        unsigned int Get(unsigned int index) const { return words[index >> 5] & (1 << (index & 31)); }
    } frames;                       // 1000: the frames to load; none for every file that exists
};

struct CMaterialManager {
    char bytes0[12620];
    struct {
        short adjust, index;
        int (*function)(void*, unsigned long long shader, int meshType);
    } *table;                       // 12620
    int LoadImageFile(const char* name, int format, int, int) __asm__("LoadImageFile__16CMaterialManager");
    void DeleteMaterial(int material) __asm__("DeleteMaterial__16CMaterialManager");
};

struct CLoadParticle {
    void* swooshes;                 // 0
    CTreeFile* files;               // 4
    x_std::string word8;            // 8
    NumberMap textureSets;          // 12: number of textures of a set
    NumberMap textureNumbers;       // 76: index in `textures` of a texture
    NumberVector textures;          // 140
    MeshMap meshes;                 // 156
    void* word220;
    void* word224;

    CLoadParticle();
    ~CLoadParticle();
    int LoadParticleFile(x_std::string& fileName, char*& text);
    int LoadEffectData(CEffectSys& system, char* text, int size, x_std::string& effectName);
    int LoadEmitDefData(CEffectSys& system, char* text, int size, x_std::string& name);
    int LoadPartDefData(CEffectSys& system, char* text, int size, x_std::string& name);
    int LoadParticleTextures(CPartDef* definition);
    int LoadPartDefTextures(const x_std::string& name, int& count, CPartDef* definition);
    int LoadSwooshTextures(const x_std::string& name, int& count, CSwooshDefinition* definition);
    int LoadMesh(const x_std::string& name, CGeometry*& geometry);
    int FindTexSet(const x_std::string& name);
    int FindTexSetNumList(const x_std::string& name);
    int LoadEmitDef(CEffectSys& system, x_std::string& fileName, x_std::string& name);
    int LoadEmitDef(CEffectSys& system, char* text, int size, x_std::string& name);
    int LoadEffect(CEffectSys& system, x_std::string& fileName, x_std::string& name);
    int LoadEffect(CEffectSys& system, char* text, int size, x_std::string& name);
    int LoadPartDef(CEffectSys& system, x_std::string& fileName, x_std::string& name);
    int LoadPartDef(CEffectSys& system, char* text, int size, x_std::string& name);
    int GetTexOffDisk(const x_std::string& fileName, int& texture);

    inline int readEmitDef(CEffectSys& system, x_std::string& fileName, x_std::string& name);
    inline int readEffect(CEffectSys& system, x_std::string& fileName, x_std::string& name);
    inline int readPartDef(CEffectSys& system, x_std::string& fileName, x_std::string& name);
};

extern "C" {
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
extern CDebug lbl_80309C00;
extern const unsigned long long PARTICLE_SHADER_SUID[2];     // number of the default shader
extern int (*_STDIO_FileExists)(const char* name);
extern const char* TEX_DIR;    // folder of the textures
extern const char* MESH_DIR;    // folder of the meshes
extern const char* PARTDEF_DIR;    // folder and extension of the particles
extern const char* PARTDEF_EXT;
extern const char* EMITDEF_DIR;    // folder and extension of the emitters
extern const char* EMITDEF_EXT;
extern const char* EFFECT_DIR;    // folder and extension of the effects
extern const char* EFFECT_EXT;
void SMEM_StackPushMarker__Fv();
void SMEM_StackPopToMarker__Fv();
char* SMEM_StackAlloc__Fi(int size);
void* allocate_node__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FUi(TreeAllocator* self, unsigned int size);
void* allocate_node__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FUi(TreeAllocator* self, unsigned int size);
NumberResult make_pair_Q313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iteratorRCb(const NumberIterator& where, const bool& added);
MeshResult make_pair_Q313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iterator_b___5x_stdFRCQ313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iteratorRCb(const MeshIterator& where, const bool& added);
char* fs__FPCce(const char* format, ...);
void LogWarning__5CGameFPCce(CGame* self, const char* format, ...);
void GetDataFileName__5CGameCFPCcPc(const CGame* self, const char* name, char* fullName);
void Print__7CDebugIFiPCce(CDebug* self, int, const char* format, ...);
CSwooshDefinition* GetSwooshDefinition__14CSwooshManagerFPCc(void* swooshes, const char* name);
void SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(CSwooshDefinition* self, void*, int firstTexture);
}

template <class Value> inline const CStringHash& KeyOf(const HashEntry<Value>& entry) { return entry.key; }

template <class Node> inline void ConstructNode(Node* place, const typename Node::Entry& entry) {
    Node node(entry);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(place)) Node(node);
}

inline NumberResult NumberMap::insert(const NumberNode::Entry& entry) {
    NumberIterator nearest;
    bool exists;
    nearest = findNearest(KeyOf(entry), exists);
    if (exists)
        return NumberResult(nearest, false);
    ++count;
    NumberNode* node = static_cast<NumberNode*>(allocate_node__Q213x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__FUi(&allocator, sizeof(NumberNode)));
    ConstructNode(node, entry);
    link(node, nearest.position);
    return make_pair_Q313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iterator_b___5x_stdFRCQ313x_std_private197x_tree_11CStringHash_Q25x_std22pair_C11CStringHash_i__Q35x_std73map_11CStringHash_i_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std12allocator_i__8iteratorRCb(NumberIterator(node, this), true);
}

inline MeshResult MeshMap::insert(const MeshNode::Entry& entry) {
    MeshIterator nearest;
    bool exists;
    nearest = findNearest(KeyOf(entry), exists);
    if (exists)
        return MeshResult(nearest, false);
    ++count;
    MeshNode* node = static_cast<MeshNode*>(allocate_node__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FUi(&allocator, sizeof(MeshNode)));
    ConstructNode(node, entry);
    link(node, nearest.position);
    return make_pair_Q313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iterator_b___5x_stdFRCQ313x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__8iteratorRCb(MeshIterator(node, this), true);
}

CLoadParticle::~CLoadParticle() {
    MeshIterator it;
    it = meshes.begin();
    for (; meshes.end() != it; ++it)
        delete it.position->entry.value;
    meshes.clear();
    for (int* texture = textures.begin(); texture != textures.end(); ++texture)
        _g_pMaterialManager->DeleteMaterial(*texture);
}

int CLoadParticle::LoadParticleFile(x_std::string& fileName, char*& text) {
    if (files) {
        int index = files->FindFileByName(fileName.c_str());
        if (index >= 0) {
            char* base = files->base;
            if (base) {
                CTreeFile::Entry entry = files->GetEntry(index);
                text = reinterpret_cast<char*>(entry.offset + reinterpret_cast<int>(base));
                return entry.Size();
            }
        }
    }
    CTextFile file;
    if (!file.LoadTextFile(fileName.c_str(), 0)) {
        text = 0;
        return 0;
    }
    text = SMEM_StackAlloc__Fi(file.length + 1);
    if (!text) {
        text = 0;
        return 0;
    }
    x_strcpy__FPcPCc(text, file.text);
    return file.length;
}

// The three functions that load a definition from a file, as the loaders below use them. Retail has them there inline and also
// as functions of their own.
inline int CLoadParticle::readEmitDef(CEffectSys& system, x_std::string& fileName, x_std::string& name) {
    if (system.FindEmitDef(CStringHash(name.c_str()))) {
        return 1;
    } else {
        SMEM_StackPushMarker__Fv();
        char* text;
        int size = LoadParticleFile(fileName, text);
        int loaded = LoadEmitDef(system, text, size, name);
        SMEM_StackPopToMarker__Fv();
        return loaded;
    }
}

inline int CLoadParticle::readEffect(CEffectSys& system, x_std::string& fileName, x_std::string& name) {
    if (system.FindEffect(CStringHash(name.c_str()))) {
        return 1;
    } else {
        SMEM_StackPushMarker__Fv();
        char* text;
        int size = LoadParticleFile(fileName, text);
        int loaded = LoadEffect(system, text, size, name);
        SMEM_StackPopToMarker__Fv();
        return loaded;
    }
}

inline int CLoadParticle::readPartDef(CEffectSys& system, x_std::string& fileName, x_std::string& name) {
    if (system.FindPartDef(CStringHash(name.c_str())))
        return 1;
    if (fileName.rfind(".parx", npos__Q25x_std6string) == npos__Q25x_std6string)
        fileName += "x";
    SMEM_StackPushMarker__Fv();
    char* text;
    int size = LoadParticleFile(fileName, text);
    int loaded = LoadPartDef(system, text, size, name);
    SMEM_StackPopToMarker__Fv();
    return loaded;
}

// Reads the word TRUE or FALSE. False if it is another word.
#define READ_BOOL(file, word) \
    (file.Get(word) && (x_strcmp__FPCcT0(word, "TRUE") == 0 || x_strcmp__FPCcT0(word, "FALSE") == 0))

// Reads the four parts of a color.
#define READ_BYTE(file, number) (file.Get(&number) && number >= 0 && number <= 255)
#define READ_COLOR(file, r, g, b, a) \
    (READ_BYTE(file, r) && READ_BYTE(file, g) && READ_BYTE(file, b) && READ_BYTE(file, a))

// Reads three numbers through `number`. False if one is missing.
#define READ_VECTOR(file, number, vector)                                                       \
    (file.Get(&number) && (vector.x = number, true) && file.Get(&number) && (vector.y = number, true) && \
        file.Get(&number) && (vector.z = number, true))

int CLoadParticle::LoadEffectData(CEffectSys& system, char* text, int size, x_std::string& effectName) {
    CTextFile file;
    CTextFile::tokentype token;
    Vector3 vector, scale, rotate, translate;
    CEffect effect;
    Matrix4 matrix;
    x_std::string word;
    x_std::string fileName;
    char path[256];
    char fullPath[256];
    int number;
    float value;
    file.LoadTextFile(text, size);
    if (!file.GetToken(&token, 0) || !(token == "EFFECT")) {
        LogWarning__5CGameFPCce(_g_Game, "load effect token invalid");
        return 0;
    }
    word.reserve(256);
    fileName.reserve(256);
    effect.name = effectName;
    int count;
    if (!file.Get(&number) || (count = number) <= 0) {
        LogWarning__5CGameFPCce(_g_Game, "load effect count effect items invalid");
        return 0;
    }
    for (unsigned int i = 0; i < count; ++i) {
        if (!file.Get(&word) || word.empty()) {
            LogWarning__5CGameFPCce(_g_Game, "load effect partdef invalid");
            return 0;
        }
        CPartDef* partDef = system.FindPartDef(CStringHash(word.c_str()));
        if (!partDef) {
            x_sprintf__FPcPCce(path, "%s%s%s", PARTDEF_DIR, word.c_str(), PARTDEF_EXT);
            GetDataFileName__5CGameCFPCcPc(_g_Game, path, fullPath);
            fileName = fullPath;
            if (!readPartDef(system, fileName, word))
                return 0;
            partDef = system.FindPartDef(CStringHash(word.c_str()));
        }
        if (!file.Get(&word)) {
            LogWarning__5CGameFPCce(_g_Game, "load effect emitdef invalid");
            return 0;
        }
        CEmitDef* emitDef;
        if (!word.empty()) {
            emitDef = system.FindEmitDef(CStringHash(word.c_str()));
            if (!emitDef) {
                x_sprintf__FPcPCce(path, "%s%s%s", EMITDEF_DIR, word.c_str(), EMITDEF_EXT);
                GetDataFileName__5CGameCFPCcPc(_g_Game, path, fullPath);
                fileName = fullPath;
                if (!readEmitDef(system, fileName, word))
                    return 0;
                emitDef = system.FindEmitDef(CStringHash(word.c_str()));
            }
        } else {
            emitDef = 0;
        }
        if (!file.Get(&word) || (word != "TRUE" && word != "FALSE")) {
            LogWarning__5CGameFPCce(_g_Game, "load effect use offset matrix invalid");
            return 0;
        }
        int hasMatrix = word == "TRUE";
        if (!READ_VECTOR(file, value, vector)) {
            LogWarning__5CGameFPCce(_g_Game, "load effect Offset scale is invalid");
            return 0;
        }
        scale = vector;
        if (!READ_VECTOR(file, value, vector)) {
            LogWarning__5CGameFPCce(_g_Game, "load effect offset rotate is invalid");
            return 0;
        }
        rotate = vector;
        if (!READ_VECTOR(file, value, vector)) {
            LogWarning__5CGameFPCce(_g_Game, "load effect offset trans is invalid");
            return 0;
        }
        translate = vector;
        matrix.SetRotation(Vector3(rotate.x, rotate.y, rotate.z));
        matrix.Scale(scale);
        matrix.SetTranslation(translate);
        effect.AddEffectItem(CEffectItem(partDef, emitDef, hasMatrix, matrix, scale, rotate, translate));
    }
    if (!file.Get(&value))
        effect.cullRadius = 0.0f;
    else
        effect.cullRadius = value;
    system.AddEffect(effect);
    return 1;
}

int CLoadParticle::LoadEmitDefData(CEffectSys& system, char* text, int size, x_std::string& name) {
    int isOld = 0;                  // a file from before the last fields
    CTextFile file;
    CTextFile::tokentype token;
    char word[152];
    Vector4 shapeSize;
    Vector3 vector;
    Matrix4 matrix;
    CEmitDef definition;
    int number;
    float value;
    file.LoadTextFile(text, size);
    if (!file.GetToken(&token, 0) || !(token == "EMITDEF")) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef token invalid");
        return 0;
    }
    definition.name = name;
    if (!file.Get(&number) || number < 0) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef max particles is invalid");
        return 0;
    }
    definition.maxParticles = number;
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef shape name invalid");
        return 0;
    }
    if (x_strcmp__FPCcT0(word, "UNDEFINED") == 0)
        x_strcpy__FPcPCc(word, "POINT");
    definition.shape = CEmitDef::GetShapeType(word);
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef shape align invalid");
        return 0;
    }
    definition.SetFlag(4, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef random spread invalid");
        return 0;
    }
    definition.SetFlag(8, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef time delay each invalid");
        return 0;
    }
    definition.delay = value;
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef time delay first invalid");
        return 0;
    }
    definition.firstDelay = value;
    if (!file.Get(&value) || value > definition.GetDelay()) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef random time delay invalid");
        return 0;
    }
    definition.randomDelay = value;
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef IsRandom time each invalid");
        return 0;
    }
    definition.SetFlag(1, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&shapeSize) || shapeSize.x < 0.0f || shapeSize.y < 0.0f || shapeSize.z < 0.0f || shapeSize.w < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef shapesize is invalid");
        return 0;
    }
    definition.SetShapeSize(shapeSize);
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef random angle invalid");
        return 0;
    }
    definition.randomAngle = value;
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef use emit offset invalid");
        return 0;
    }
    definition.SetFlag(16, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_VECTOR(file, value, vector)) {
        LogWarning__5CGameFPCce(_g_Game, "load emit offset scale is invalid");
        return 0;
    }
    definition.SetScale(vector);
    if (!READ_VECTOR(file, value, vector)) {
        LogWarning__5CGameFPCce(_g_Game, "load emit offset rotate is invalid");
        return 0;
    }
    definition.SetRotate(vector);
    if (!READ_VECTOR(file, value, vector)) {
        LogWarning__5CGameFPCce(_g_Game, "load emit offset translate is invalid");
        return 0;
    }
    definition.SetTranslate(vector);
    const Vector3& rotate = definition.GetRotate();
    const Vector3& scale = definition.GetScale();
    const Vector3& translate = definition.GetTranslate();
    matrix.SetRotation(Vector3(rotate.x, rotate.y, rotate.z));
    matrix.Scale(scale);
    matrix.SetTranslation(translate);
    definition.matrix = matrix;
    if (!file.Get(&value) || value < 0.0f || value > 1.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef chance change to particle invalid");
        return 0;
    }
    definition.chanceToChange = value;
    if (!file.Get(&value) || value < 0.0f || value > 1.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef chance emit particle invalid");
        return 0;
    }
    definition.chanceToEmit = value;
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef effect name is particle invalid");
        return 0;
    }
    definition.SetFlag(2, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load emitdef effect name invalid");
        return 0;
    }
    {
        x_std::string effectName(word);
        if (definition.GetFlag(2)) {
            if (!system.FindEffect(CStringHash(effectName.c_str()))) {
                CPartDef* partDef = system.FindPartDef(CStringHash(effectName.c_str()));
                if (!partDef) {
                    char path[256];
                    char fullPath[256];
                    x_sprintf__FPcPCce(path, "%s%s%s", PARTDEF_DIR, effectName.c_str(), PARTDEF_EXT);
                    GetDataFileName__5CGameCFPCcPc(_g_Game, path, fullPath);
                    x_std::string fileName(fullPath);
                    if (!readPartDef(system, fileName, effectName)) {
                        LogWarning__5CGameFPCce(_g_Game, "could not load emitdef [%s] particle [%s]", name.c_str(), word);
                        return 0;
                    }
                    partDef = system.FindPartDef(CStringHash(effectName.c_str()));
                }
                x_std::string simpleName(effectName);
                simpleName += lbl_8026F708;
                system.AddSimpleEffect(simpleName, partDef, 0, 0, 0, 0, 0);
            }
        } else {
            if (!system.FindEffect(CStringHash(effectName.c_str()))) {
                char path[256];
                char fullPath[256];
                x_sprintf__FPcPCce(path, "%s%s%s", EFFECT_DIR, effectName.c_str(), EFFECT_EXT);
                GetDataFileName__5CGameCFPCcPc(_g_Game, path, fullPath);
                x_std::string fileName(fullPath);
                if (!readEffect(system, fileName, effectName)) {
                    LogWarning__5CGameFPCce(_g_Game, "could not load emitdef [%s] effect [%s]", name.c_str(), word);
                    return 0;
                }
            }
        }
        definition.effect = system.FindEffect(CStringHash(effectName.c_str()));
        definition.SetNames(effectName);
    }
    if (!file.Get(&value) || value < 0.0f || isOld) {
        isOld = 1;
        value = 0.0f;
    }
    definition.minDistance = value;
    if (!file.Get(&value) || value < -1.0f || isOld) {
        isOld = 1;
        value = 0.0f;
    }
    definition.maxDistance = value;
    if (!file.Get(&number) || number < 0 || isOld) {
        isOld = 1;
        number = 0;
    }
    definition.totalParticles = number;
    if (!file.Get(&number) || number < 0 || isOld) {
        isOld = 1;
        number = 1;
    }
    definition.points = number;
    if (isOld || !READ_BOOL(file, word))
        x_strcpy__FPcPCc(word, "FALSE");
    definition.SetFlag(32, x_strcmp__FPCcT0(word, "FALSE"));
    system.AddEmitDef(definition);
    return 1;
}

int CLoadParticle::LoadPartDefData(CEffectSys& system, char* text, int size, x_std::string& name) {
    CTextFile file;
    CTextFile::tokentype token;
    char word[152];
    Vector3 vector;
    Matrix4 matrix;
    int number;
    int red, green, blue, alpha;
    Color color;
    float value, y, z;
    word220 = 0;
    file.LoadTextFile(text, size);
    if (!file.GetToken(&token, 0) || !(token == "PARTDEF")) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef token invalid");
        return 0;
    }
    CPartDef* created = new CPartDef;
    created->name = name;
    system.AddPartDef(created);
    CPartDef* definition = system.FindPartDef(CStringHash(name.c_str()));
    if (!definition) {
        LogWarning__5CGameFPCce(_g_Game, "cant load add partdef [%s]", name.c_str());
        return 0;
    }
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef 3D invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x20000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&number) || number < 0 || number > 5) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef priority invalid [%s]", name.c_str());
        return 0;
    }
    definition->priority = number;
    if (!READ_COLOR(file, red, green, blue, alpha)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef color is invalid [%s]", name.c_str());
        return 0;
    }
    color.Set(red, green, blue, alpha);
    definition->color = color;
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef speed is invalid [%s]", name.c_str());
        return 0;
    }
    definition->speed = value;
    if (!file.Get(&value) || value < 0.0f || value > definition->speed) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef randomspeed is invalid [%s]", name.c_str());
        return 0;
    }
    definition->randomSpeed = value;
    if (!file.Get(&number) || number < 0) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef pos prev count invalid [%s]", name.c_str());
        return 0;
    }
    definition->previousCount = number;
    if (!file.Get(&number) || number < 0) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef pos prev count skip invalid [%s]", name.c_str());
        return 0;
    }
    definition->previousSkip = number;
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef time kill after invalid [%s]", name.c_str());
        return 0;
    }
    definition->killTime = Abs(value);
    if (!file.Get(&value) || value < 0.0f || value > definition->killTime) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef random time kill after invalid [%s]", name.c_str());
        return 0;
    }
    definition->randomKillTime = Abs(value);
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef pos relative is invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(1, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef timekillusespeed invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(2, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef time kill invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(4, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef kill on no child invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(8, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef kill wait for child invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(32, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef killallchildren invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(16, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef use level gravity invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(64, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef env linear invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(128, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef env nonlinear invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(256, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef show prev invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(512, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef invisible invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(2048, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef render pos only invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x8000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef mass invalid [%s]", name.c_str());
        return 0;
    }
    definition->mass = value;
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef random mass invalid [%s]", name.c_str());
        return 0;
    }
    definition->randomMass = value;
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef bounce energy NOT USED *****invalid [%s]", name.c_str());
        return 0;
    }
    if (!file.Get(&number) || number < 0) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef ghost count invalid [%s]", name.c_str());
        return 0;
    }
    definition->ghostCount = number;
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef align name invalid [%s]", name.c_str());
        return 0;
    }
    definition->align = GetAlignType__8CPartDefFPc(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef texture set invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetTextureName(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef playback type invalid [%s]", name.c_str());
        return 0;
    }
    definition->playType = GetPlayType__8CPartDefFPc(word);
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef texture playback count invalid [%s]", name.c_str());
        return 0;
    }
    definition->framesPerSecond = definition->float340 = value;
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef texture synch invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x2000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef speed FPS invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x4000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load texture scale is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetTextureScale(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load texture scale random is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetRandomTextureScale(vector);
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef texture strip scale invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x10000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef texture mirror height invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x80000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef texture mirror width invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x100000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef Tex align name invalid [%s]", name.c_str());
        return 0;
    }
    definition->textureAlign = GetTexAlignType__8CPartDefFPc(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef Tex blend name invalid [%s]", name.c_str());
        return 0;
    }
    definition->textureBlend = GetTexBlendType__8CPartDefFPc(word);
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef physics particle invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x1000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics velocity is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetVelocity(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics random velocity is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetRandomVelocity(vector);
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef physics max velocity invalid [%s]", name.c_str());
        return 0;
    }
    definition->maxVelocity = value;
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics acceleration is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetAcceleration(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics rotate initial is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetFirstRotation(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics rand rotate initial is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetRandomFirstRotation(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics rotate is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetRotationSpeed(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics rand rotate is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetRandomRotationSpeed(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load physics accel rotate is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetRotation(vector);
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef physics max inc rotation invalid [%s]", name.c_str());
        return 0;
    }
    definition->maxRotationSpeed = value;
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef physics add source velocity invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x40000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula time invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaTime(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula X invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaX(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula Y invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaY(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula Z invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaZ(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula rotX invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaRotationX(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula rotY invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaRotationY(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula rotZ invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaRotationZ(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula scaleX invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaScaleX(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula scaleY invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaScaleY(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula scaleZ invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaScaleZ(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula alpha invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaAlpha(word);
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef use dropin formula invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x200000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula drop in name invalid [%s]", name.c_str());
        return 0;
    }
    definition->dropInFormula = x_std::string(word);
    for (unsigned int i = 0; i < 7; ++i) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef dropin vars invalid [%s]", name.c_str());
            return 0;
        }
    }
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef use initial pos invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(1024, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load part initial pos scale is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetFirstScale(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load part initial pos rotate is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetFirstRotate(vector);
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load part initial pos trans is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->SetFirstTranslate(vector);
    const Vector3& rotate = definition->firstRotate;
    const Vector3& scale = definition->firstScale;
    const Vector3& translate = definition->firstTranslate;
    matrix.SetRotation(Vector3(rotate.x, rotate.y, rotate.z));
    matrix.Scale(scale);
    matrix.SetTranslation(translate);
    definition->firstMatrix = matrix;
    if (!file.Get(&value) || !file.Get(&y) || !file.Get(&z)) {
        LogWarning__5CGameFPCce(_g_Game, "load bound center is invalid [%s]", name.c_str());
        return 0;
    }
    vector.Set(value, y, z);
    definition->boundCenter = vector;
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef bound radius invalid [%s]", name.c_str());
        return 0;
    }
    definition->boundRadius = value;
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef swoosh name invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetSwooshName(word);
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef fade time invalid [%s]", name.c_str());
        return 0;
    }
    definition->fadeTime = value;
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef fade in time invalid [%s]", name.c_str());
        return 0;
    }
    definition->fadeInTime = value;
    if (!READ_BOOL(file, word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef fade out with parent invalid [%s]", name.c_str());
        return 0;
    }
    definition->flags.Set(0x400000, x_strcmp__FPCcT0(word, "FALSE"));
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef gravity ratio invalid [%s]", name.c_str());
        return 0;
    }
    definition->gravityRatio = value;
    if (!file.Get(&value)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef random gravity ratio invalid [%s]", name.c_str());
        return 0;
    }
    definition->randomGravityRatio = value;
    CTextFile::tokentype causes;
    if (!file.Get(&causes) || (!(causes == "CAUSES") && !(causes == "LINKS"))) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef token causes invalid [%s]", name.c_str());
        return 0;
    }
    CPlainTextFileParser parser(0);
    parser.Attach(&file);
    CTextFilePosition position;
    position.offset = file.GetPosition();
    position.line = file.line;
    parser.RestorePosition(&position);
    parser.GetNext();
    for (int link = 0; link < causes.count; ++link)
        definition->links.ParseAndAddLinks(parser, 2);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula color R invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaRed(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula color G invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaGreen(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef formula color B invalid [%s]", name.c_str());
        return 0;
    }
    definition->SetFormulaBlue(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef color pick invalid [%s]", name.c_str());
        return 0;
    }
    definition->colorPick = GetColorPickType__8CPartDefFPc(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef color ramp invalid [%s]", name.c_str());
        return 0;
    }
    definition->colorRamp = GetColorRampType__8CPartDefFPc(word);
    if (!file.Get(word)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef pulse play invalid [%s]", name.c_str());
        return 0;
    }
    definition->pulsePlay = GetPulsePlayType__8CPartDefFPc(word);
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef pulse per sec invalid [%s]", name.c_str());
        return 0;
    }
    definition->pulsesPerSecond = value;
    if (!file.Get(&value) || value < 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef color2 percent invalid [%s]", name.c_str());
        return 0;
    }
    definition->color2Percent = value;
    if (!READ_COLOR(file, red, green, blue, alpha)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef color2 is invalid [%s]", name.c_str());
        return 0;
    }
    color.Set(red, green, blue, alpha);
    definition->color2 = color;
    if (!READ_COLOR(file, red, green, blue, alpha)) {
        LogWarning__5CGameFPCce(_g_Game, "load partdef color3 is invalid [%s]", name.c_str());
        return 0;
    }
    color.Set(red, green, blue, alpha);
    definition->color3 = color;
    // The fields from here on are missing in old files. After the first one that is missing, all get a default.
    int isOld = 0;
    if (isOld || !READ_COLOR(file, red, green, blue, alpha)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load partdef color4 is invalid [%s]", name.c_str());
        isOld = 1;
        color.Fill(-1);
    }
    color.Set(red, green, blue, alpha);     // the default is lost here
    definition->color4 = color;
    if (!isOld) {
        if (!file.Get(word)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef draw order pick invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        isOld = 1;
        x_strcpy__FPcPCc(word, "DRAWORDER_MIDDLE");
    }
    definition->drawOrder = GetDrawOrderType__8CPartDefFPc(word);
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef scale near invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = 1.0f;
    }
    definition->scaleNear = value;
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef scale far invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = 1.0f;
    }
    definition->scaleFar = value;
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef visible near invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = -1.0f;
    }
    if (value == -1.0f)
        value = 0.0f;
    definition->visibleNear = value;
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef Visible far invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = -1.0f;
    }
    if (value == -1.0f)
        value = 99999.0f;
    definition->visibleFar = value;
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef Drag invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = 0.0f;
    }
    definition->drag = value;
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef scale near dist invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = -1.0f;
    }
    definition->scaleNearDistance = value;
    if (!isOld) {
        if (!file.Get(&value)) {
            LogWarning__5CGameFPCce(_g_Game, "load partdef scale far dist invalid [%s]", name.c_str());
            return 0;
        }
    } else {
        value = -1.0f;
    }
    definition->scaleFarDistance = value;
    unsigned int texturesUsed, moreTexturesUsed;
    texturesUsed = moreTexturesUsed = 0;
    if (isOld || !file.Get(&texturesUsed) || !file.Get(&moreTexturesUsed)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load texture used bitlist invalid [%s]", name.c_str());
        isOld = 1;
        moreTexturesUsed = texturesUsed = 0;
    }
    definition->texturesUsed[0] = texturesUsed;
    definition->texturesUsed[1] = moreTexturesUsed;
    if (isOld || !READ_VECTOR(file, value, vector)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load scale to invalid [%s]", name.c_str());
        isOld = 1;
        vector.Set(-1.0f, -1.0f, -1.0f);
    }
    definition->SetVector316(vector);
    if (isOld || !file.Get(&value)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "Load PartDef CollisionRadius invalid. [%s]", name.c_str());
        isOld = 1;
        value = 0.0f;
    }
    definition->collisionRadius = value;
    if (isOld || !READ_BOOL(file, word)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load simple particle invalid [%s]", name.c_str());
        isOld = 1;
        x_strcpy__FPcPCc(word, "FALSE");
    }
    definition->flags.Set(0x1000000, x_strcmp__FPCcT0(word, "FALSE"));
    if (isOld || !READ_BOOL(file, word)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load PostEffect invalid [%s]", name.c_str());
        isOld = 1;
        definition->flags.Set(0x2000000, 0);
    } else {
        definition->flags.Set(0x2000000, x_strcmp__FPCcT0(word, "FALSE"));
    }
    if (isOld || !READ_BOOL(file, word)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load ExcludeFromMYView invalid [%s]", name.c_str());
        isOld = 1;
        definition->flags.Set(0x4000000, 0);
    } else {
        definition->flags.Set(0x4000000, x_strcmp__FPCcT0(word, "FALSE"));
    }
    if (isOld || !READ_BOOL(file, word)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load ExcludeFromOTHERSView invalid [%s]", name.c_str());
        isOld = 1;
        definition->flags.Set(0x8000000, 0);
    } else {
        definition->flags.Set(0x8000000, x_strcmp__FPCcT0(word, "FALSE"));
    }
    number = 0;
    if (isOld || !file.Get(&number) || number < 0) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load Frame Count invalid [%s]", name.c_str());
        isOld = 1;
        number = 0;
    }
    if (number == 0)
        number = 1;
    definition->frameCount = number;
    if (isOld || !file.Get(&number) || (number != 1 && number != 4 && number != 16 && number != 64 && number != 256)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load Frames Per Texture invalid [%s]", name.c_str());
        isOld = 1;
        SetFramesPerTexture__8CPartDefFi(definition, 1);
    } else {
        SetFramesPerTexture__8CPartDefFi(definition, number);
    }
    if (isOld || !file.Get(&value)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load Random FPS [%s]", name.c_str());
        isOld = 1;
        definition->float348 = 0.0f;
    } else {
        definition->float348 = value;
    }
    if (isOld || !READ_BOOL(file, word)) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load AlwaysUpdate invalid [%s]", name.c_str());
        isOld = 1;
        x_strcpy__FPcPCc(word, "FALSE");
        definition->flags.Set(0x10000000, 1);
    } else {
        definition->flags.Set(0x10000000, x_strcmp__FPCcT0(word, "FALSE"));
    }
    if (isOld || !file.Get(&number) || number < 0) {
        if (!isOld)
            LogWarning__5CGameFPCce(_g_Game, "load First Frame Index invalid [%s]", name.c_str());
        isOld = 1;
        definition->firstFrame = 0;
    } else {
        definition->firstFrame = number;
    }
    file.UnloadTextFile();
    return 1;
}

int CLoadParticle::LoadParticleTextures(CPartDef* definition) {
    int count = 0;
    if (!definition->flags.Get(0x800)) {
        if (definition->flags.Get(0x20000)) {
            CGeometry* geometry;
            if (!LoadMesh(definition->textureName, geometry)) {
                x_std::string message;
                message.format("cant load mesh [%s] for partdef [%d]", definition->textureName.c_str(), definition->name.value);
                return 0;
            }
            definition->geometry = geometry;
        } else {
            if (!LoadPartDefTextures(definition->textureName, count, definition)) {
                const char* message = fs__FPCce("cant load texset [%s] for partdef [%d]", definition->textureName.c_str(), definition->name.value);
                LogWarning__5CGameFPCce(_g_Game, "%s", message);
                return 0;
            }
            if (definition->frameCount == 0)
                definition->frameCount = definition->framesPerSide * definition->framesPerSide * count - definition->firstFrame;
            if (definition->CountTextures() > count)
                x_printf__FPCce("PARTICLE/TEXTURE ERROR : Particle %d did not get the required number of textures. %d were loaded and it needs %d to be loaded.\n",
                    definition->name.value, count, definition->CountTextures());
        }
    }
    if (!definition->swooshName.empty()) {
        CSwooshDefinition* swoosh = GetSwooshDefinition__14CSwooshManagerFPCc(swooshes, definition->swooshName.c_str());
        if (!swoosh) {
            x_std::string message;
            message.format("cant load swooshdef [%s] for partdef [%d], did u compile swooshes?", definition->swooshName.c_str(), definition->name.value);
            return 0;
        }
        if (swoosh->type != 2) {
            x_std::string textureName(swoosh->textureName);
            if (!LoadSwooshTextures(textureName, count, swoosh)) {
                x_std::string message;
                message.format("cant load texset [%s] for swoosh [%s] for particle [%d]", swoosh->textureName, definition->swooshName.c_str(),
                    definition->name.value);
                swoosh->textureCount = 0;
                SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(swoosh, word224, 0);
                return 0;
            }
            swoosh->textureCount = count;
        } else {
            swoosh->textureCount = 0;
            SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(swoosh, word224, 0);
        }
    }
    return 1;
}

int CLoadParticle::LoadPartDefTextures(const x_std::string& name, int& count, CPartDef* definition) {
    char fullPath[264];
    unsigned int dot = name.rfind('.', npos__Q25x_std6string);
    const char* extension = name.c_str() + dot;
    int known = FindTexSet(name);
    if (known > 0) {
        count = known;
        x_std::string first;
        first.reserve(name.length() + 3);
        first.append(name, 0, dot);
        first += "001";
        first += extension;
        int number = FindTexSetNumList(first);
        if (number == -1) {
            x_printf__FPCce("ERROR - Missing texture set for particle [%8x].", definition->name);
            count = 0;
            definition->firstTexture = 0;
            return 0;
        }
        definition->firstTexture = number;
        return 1;
    }
    x_std::string path(TEX_DIR);
    int loaded = 0;
    int isFirst = 1;
    path.append(name, 0, dot);
    GetDataFileName__5CGameCFPCcPc(_g_Game, path.c_str(), fullPath);
    x_std::string fileName;
    x_std::string numbered;
    numbered.reserve(name.length() + 3);
    for (int index = 1;; ++index) {
        fileName.format("%s%03u%s", fullPath, index, extension);
        char compiledName[264];
        x_sprintf__FPcPCce(compiledName, "%s%03u%sx", fullPath, index, extension);
        if (!_STDIO_FileExists(compiledName))
            break;
        int texture;
        GetTexOffDisk(fileName, texture);
        ++loaded;
        numbered.clear();
        numbered.append(name, 0, dot);
        numbered += fs__FPCce("%03u", loaded);
        numbered += extension;
        textures.push_back(texture);
        textureNumbers.insert(NumberNode::Entry(CStringHash(numbered.c_str()), textures.size() - 1));
        if (isFirst) {
            isFirst = 0;
            definition->firstTexture = textures.size() - 1;
        }
    }
    if (loaded == 0) {
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "particle[%8x] texture set is missing -->", definition->name);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "%s\n", fullPath);
        count = loaded;
        definition->firstTexture = loaded;
        return 0;
    }
    textureSets.insert(NumberNode::Entry(CStringHash(name.c_str()), loaded));
    count = loaded;
    return 1;
}

int CLoadParticle::LoadSwooshTextures(const x_std::string& name, int& count, CSwooshDefinition* definition) {
    char fullPath[264];
    unsigned int dot = name.rfind('.', npos__Q25x_std6string);
    const char* extension = name.c_str() + dot;
    int known = FindTexSet(name);
    if (known > 0) {
        count = known;
        x_std::string first;
        first.reserve(name.length() + 3);
        first.append(name, 0, dot);
        first += "001";
        first += extension;
        int number = FindTexSetNumList(first);
        if (number == -1) {
            count = 0;
            SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(definition, word224, 0);
            return 0;
        }
        SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(definition, word224, number);
        return 1;
    }
    x_std::string path(TEX_DIR);
    int loaded = 0;
    int isFirst = 1;
    path.append(name, 0, dot);
    GetDataFileName__5CGameCFPCcPc(_g_Game, path.c_str(), fullPath);
    x_std::string fileName;
    x_std::string numbered;
    numbered.reserve(name.length() + 3);
    for (int index = 1; index <= 64; ++index) {
        int takeAll = 1;
        if (definition->frames.words[0] != 0 || definition->frames.words[1] != 0) {
            if (!definition->frames.Get(index - 1))
                continue;
            takeAll = 0;
        }
        if (!takeAll) {
            fileName.format("%s%03u%s", fullPath, index, extension);
        } else {
            fileName.format("%s%03u%s", fullPath, index, extension);
            char compiledName[264];
            x_sprintf__FPcPCce(compiledName, "%s%03u%sx", fullPath, index, extension);
            if (!_STDIO_FileExists(compiledName))
                continue;
        }
        int texture;
        int missing = 0;
        int found = GetTexOffDisk(fileName, texture);
        ++loaded;
        if (found == missing) {
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, "a particle texture is missing -->");
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, fileName.c_str());
        }
        numbered.clear();
        numbered.append(name, 0, dot);
        numbered += fs__FPCce("%03u", loaded);
        numbered += extension;
        textures.push_back(texture);
        textureNumbers.insert(NumberNode::Entry(CStringHash(numbered.c_str()), textures.size() - 1));
        if (isFirst) {
            isFirst = 0;
            SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(definition, word224, textures.size() - 1);
        }
    }
    if (loaded == 0) {
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "particle texture set is completely missing -->");
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, fullPath);
        count = loaded;
        SetTextureFirstHandleIndexMap__17CSwooshDefinitionFP6CLeveli(definition, word224, 0);
        return 0;
    }
    textureSets.insert(NumberNode::Entry(CStringHash(name.c_str()), loaded));
    count = loaded;
    return 1;
}

int CLoadParticle::LoadMesh(const x_std::string& name, CGeometry*& geometry) {
    CStringHash hash(name.c_str());
    MeshIterator it = meshes.find(hash);
    if (meshes.end() != it) {
        geometry = it.position->entry.value;
        return 1;
    }
    x_std::string path;
    path += MESH_DIR;
    path += name;
    geometry = new CGeometry(path.c_str(), 0, 0, 0);
    if (!geometry) {
        char fullPath[264];
        GetDataFileName__5CGameCFPCcPc(_g_Game, path.c_str(), fullPath);
        x_std::string message("cannot load particle mesh - ");
        message += fullPath;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, message.c_str());
        return 0;
    }
    meshes.insert(MeshNode::Entry(hash, geometry));
    return 1;
}

int CLoadParticle::FindTexSet(const x_std::string& name) {
    NumberIterator it;
    it = textureSets.find(CStringHash(name.c_str()));
    if (textureSets.end() != it)
        return it.position->entry.value;
    return 0;
}

int CLoadParticle::FindTexSetNumList(const x_std::string& name) {
    NumberIterator it;
    it = textureNumbers.find(CStringHash(name.c_str()));
    if (textureNumbers.end() != it)
        return it.position->entry.value;
    return -1;
}

CLoadParticle::CLoadParticle() {
    textures.reserve(400);
    files = 0;
}

int CLoadParticle::LoadEmitDef(CEffectSys& system, x_std::string& fileName, x_std::string& name) {
    if (system.FindEmitDef(CStringHash(name.c_str()))) {
        return 1;
    } else {
        SMEM_StackPushMarker__Fv();
        char* text;
        int size = LoadParticleFile(fileName, text);
        int loaded = LoadEmitDef(system, text, size, name);
        SMEM_StackPopToMarker__Fv();
        return loaded;
    }
}

int CLoadParticle::LoadEmitDef(CEffectSys& system, char* text, int size, x_std::string& name) {
    CStringHash hash(name.c_str());
    if (system.FindEmitDef(hash))
        return 1;
    if (!LoadEmitDefData(system, text, size, name))
        return 0;
    system.FindEmitDef(hash)->StreamlineData();
    return 1;
}

int CLoadParticle::LoadEffect(CEffectSys& system, x_std::string& fileName, x_std::string& name) {
    if (system.FindEffect(CStringHash(name.c_str()))) {
        return 1;
    } else {
        SMEM_StackPushMarker__Fv();
        char* text;
        int size = LoadParticleFile(fileName, text);
        int loaded = LoadEffect(system, text, size, name);
        SMEM_StackPopToMarker__Fv();
        return loaded;
    }
}

int CLoadParticle::LoadEffect(CEffectSys& system, char* text, int size, x_std::string& name) {
    CStringHash hash(name.c_str());
    if (system.FindEffect(hash))
        return 1;
    if (!LoadEffectData(system, text, size, name))
        return 0;
    return 1;
}

int CLoadParticle::LoadPartDef(CEffectSys& system, x_std::string& fileName, x_std::string& name) {
    if (system.FindPartDef(CStringHash(name.c_str())))
        return 1;
    unsigned int none = npos__Q25x_std6string;
    if (fileName.rfind(".parx", none) == none)
        fileName += "x";
    SMEM_StackPushMarker__Fv();
    char* text;
    int size = LoadParticleFile(fileName, text);
    int loaded = LoadPartDef(system, text, size, name);
    SMEM_StackPopToMarker__Fv();
    return loaded;
}

int CLoadParticle::LoadPartDef(CEffectSys& system, char* text, int size, x_std::string& name) {
    CStringHash hash(name.c_str());
    if (system.FindPartDef(hash))
        return 1;
    if (!LoadPartDefData(system, text, size, name))
        return 0;
    CPartDef* definition = system.FindPartDef(hash);
    if (!LoadParticleTextures(definition))
        return 0;
    definition->StreamlineData();
    return 1;
}

int CLoadParticle::GetTexOffDisk(const x_std::string& fileName, int& texture) {
    CMaterialManager* materials = _g_pMaterialManager;
    int format = materials->table[5].function(reinterpret_cast<char*>(materials) + materials->table[5].adjust, PARTICLE_SHADER_SUID[0], 1);
    texture = _g_pMaterialManager->LoadImageFile(fileName.c_str(), format, 0, 0);
    return texture == -1 ? 0 : 1;
}

// No code of the game reads these
extern "C" {
extern const char lbl_80264CF4[] = " - Some (probably new fields) are missing, using defaults\n";
extern const char lbl_80264D30[] = "Blocking on an async load for CRC=%x.\n";
}
