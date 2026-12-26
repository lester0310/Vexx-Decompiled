#ifndef GAME_MATERIALS_TEXTURES_TYPES_HPP
#define GAME_MATERIALS_TEXTURES_TYPES_HPP
#pragma interface
// Types shared by material.cpp and material_manager.cpp. The class and method names come from the PS2 build.
// Offsets are in bytes. The labels bind declared functions to their retail symbols.

typedef unsigned int uint;
typedef unsigned long long uint64;

class CActor;
class CGame;
class CMeshResource;
class CMaterial;
class CMaterialManager;
class CDeferredClient;
class CTextFileParser;
struct CProperty;

extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
extern "C" int (*_STDIO_FileExists)(const char* path);

float x_fmod(float, float) __asm__("x_fmod__Fff");
float x_sin(float) __asm__("x_sin__Ff");
float x_ceil(float) __asm__("x_ceil__Ff");
const int& x_max(const int&, const int&) __asm__("max_i___5x_stdFRCiRCi");
const int& x_min(const int&, const int&) __asm__("min_i___5x_stdFRCiRCi");
uint x_strlen(const char* text) __asm__("x_strlen__FPCc");
char* x_strcpy(char* to, const char* from) __asm__("x_strcpy__FPcPCc");
char* x_strcat(char* to, const char* from) __asm__("x_strcat__FPcPCc");
char* x_strstr(const char* text, const char* part) __asm__("x_strstr__FPCcT0");
int x_strcmp(const char* a, const char* b) __asm__("x_strcmp__FPCcT0");
void* x_memset(void* to, int value, int size) __asm__("x_memset__FPvii");
void* x_memcpy(void* to, const void* from, int size) __asm__("x_memcpy_pointer");
int SMEM_StackPushMarker() __asm__("SMEM_StackPushMarker__Fv");
void* SMEM_StackAlloc(int size) __asm__("SMEM_StackAlloc__Fi");
void SMEM_StackPopToMarker() __asm__("SMEM_StackPopToMarker__Fv");
int GetFrameCounter() __asm__("ENG_GetPageFlipCount__Fv");
extern "C" void* memset(void* to, int value, int size, ...);     // memset
void* operator new[](uint size);

namespace x_std {
extern "C" char* m_EmptyData__Q25x_std6string;
class string {
public:
    string() : data(m_EmptyData__Q25x_std6string) {}
    string(const char* text) __asm__("__ct__Q25x_std6stringFPCc");
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    int compare(const char* text) const __asm__("compare__Q25x_std6stringCFPCc");
    void resize(uint count) __asm__("x_resize__Q25x_std6stringFUi");
    char* begin() __asm__("x_data__Q25x_std6stringFv");
    const char* c_str() const { return data; }
private:
    char* data;
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};

struct allocator {
    allocator() {}
};
// The larger members are calls to the copies in x_std; each instance binds them to its retail symbols.
template <class T> class vector_base {
public:
    allocator alloc;
    T* first;                               // 4
    T* last;                                // 8
    T* capacity;                            // 12

    int size() const { return last - first; }
    bool empty() const { return !(last > first); }
    T& back() { return *(last - 1); }
    T& operator[](int i) { return first[i]; }
    const T& operator[](int i) const { return first[i]; }
};
class strings : public vector_base<string*> {};
}

template <class T> inline void DeleteAll(T first, T last) {
    for (; first != last; ++first)
        delete *first;
}
class CGameClassAllocator {
public:
    void* operator new(uint size);
    void* operator new[](uint size);
    void operator delete(void* memory);
    void operator delete[](void* memory);
};

struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
    bool operator==(const vector2& other) const { return x == other.x && y == other.y; }
};
struct matrix4 {
    float m[4][4];
};

class CDamageInfo {
public:
    CDamageInfo(int amount) __asm__("__11CDamageInfofi");
private:
    char unknown0[28];
};

// Reads a file of nested forms and chunks.
class Iff {
public:
    Iff(int mode) __asm__("__ct__3IffFi");
    ~Iff();
    int open(const char* path, int mode) __asm__("open__3IffFPCci");
    void close() __asm__("close__3IffFv");
    int seekForm(const char* id, int flags) __asm__("seekForm__3IffFPCci");
    int seekChunk(const char* id, int flags) __asm__("seekChunk__3IffFPCci");
    int seekFirstChunk(const char* id, int flags) __asm__("seekFirstChunk__3IffFPCci");
    int seekNextChunk(const char* id, int flags) __asm__("seekNextChunk__3IffFPCci");
    void exitForm() __asm__("exitForm__3IffPointer");
    void exitChunk() __asm__("exitChunk__3IffFv");
    int chunkLength() __asm__("chunkLength__3IffFv");
    void read(int* values, int count) __asm__("readS32__3IffFPii");
    void read(uint* values, int count) __asm__("readU32__3IffFPUii");
    void read(float* values, int count) __asm__("readF32__3IffFPfi");
    void read(uint64* values, int count) __asm__("readU64__3IffFPUxi");
    void read(char* text, int count) __asm__("readString__3IffFPci");

    int countChunks(const char* id) {
        int count = 0;
        int found = seekFirstChunk(id, 0);
        while (found) {
            ++count;
            exitChunk();
            found = seekNextChunk(id, 0);
        }
        return count;
    }
    // Goes to the chunk `index` with this id.
    int seekChunkIndex(const char* id, int index) {
        int found = seekFirstChunk(id, 0);
        for (int i = 0; i < index && found; ++i) {
            exitChunk();
            found = seekNextChunk(id, 0);
        }
        return found;
    }
private:
    char unknown0[1064];
};

class x_bitmap {
public:
    struct Header {
        int unknown0;
        short width, height;                // 4
    };
    enum format { format0 };
    int unknown0;
    Header* header;                         // 4
    int unknown8[2];
    short width, height;                    // 16
    int unknown20;
    short textureId;                        // 24
    char unknown26[5];
    unsigned char hasHeader;                // 31

    ~x_bitmap();
    void KillBitmap() __asm__("KillBitmap__8x_bitmapFv");
    void SetupRenderTargetBitmap(format, int width, int height) __asm__("SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii");
    int Width() const { return hasHeader ? header->width : width; }
    int Height() const { return hasHeader ? header->height : height; }
};
extern "C" {
extern int lbl_802A4AD4;                    // set while bitmaps must not be sent to video memory
void VRAM_Register__FR8x_bitmap(x_bitmap*);                // registers the bitmap in video memory
void VRAM_UnRegister__FR8x_bitmap(x_bitmap*);                // removes it
void VRAM_ActivateStage__FRC8x_bitmapi(x_bitmap*, int stage);     // activates it
void VRAM_DeactivateStage__Fi(int stage);                // clears a stage
}
x_bitmap::format VRAM_GetRenderTargetBitmapFormat() __asm__("VRAM_GetRenderTargetBitmapFormat__Fv");
void VRAM_RegisterRenderTarget(x_bitmap&, int) __asm__("VRAM_RegisterRenderTarget__FR8x_bitmapi");
void VRAM_UnRegisterRenderTarget(x_bitmap&);

template <class T> class TResourceHandle;
class CTextureResourceManager {
public:
    char unknown0[72];
    // 72: table of virtual functions
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual x_bitmap* GetResource(uint id);         // 4

    TResourceHandle<x_bitmap> LoadResource(const char* path) __asm__("LoadResource__27TResourceManager_8x_bitmap_FPCc");
    int FindResource(const char* path) const __asm__("FindResource__27TResourceManager_8x_bitmap_CFPCc");
    int IsLoaded(uint id) const __asm__("IsLoaded__27TResourceManager_8x_bitmap_CFUi");
    void AddReference(uint id) __asm__("AddReference__27TResourceManager_8x_bitmap_FUi");
    void RemoveReference(uint id) __asm__("DelReference__27TResourceManager_8x_bitmap_FUi");
    void SetResourceCallback(TResourceHandle<x_bitmap> handle, void (*callback)(void*), void* data) __asm__("SetResourceCallback__27TResourceManager_8x_bitmap_F26TResourceHandle_8x_bitmap_PFPv_vPv");
};
extern "C" CTextureResourceManager* _gTextureResourceManager;

template <class T> class TResourceHandle {
public:
    uint id;
    CTextureResourceManager* manager;       // 4

    TResourceHandle(const TResourceHandle& other) : id(other.id), manager(other.manager) { manager->AddReference(id); }
    ~TResourceHandle() { manager->RemoveReference(id); }
    TResourceHandle& operator=(const TResourceHandle& other) {
        if (&other != this) {
            manager->RemoveReference(id);
            manager = other.manager;
            id = other.id;
            manager->AddReference(id);
        }
        return *this;
    }
    T* Get() const { return manager->GetResource(id); }
    int IsLoaded() const { return manager->IsLoaded(id); }
};
typedef TResourceHandle<x_bitmap> BitmapHandle;
class BitmapHandles : public x_std::vector_base<BitmapHandle> {
public:
    BitmapHandles(const x_std::allocator& a = x_std::allocator()) __asm__("__ct__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRCQ25x_std39allocator_26TResourceHandle_8x_bitmap__");
    ~BitmapHandles();
    void reserve(uint count) __asm__("reserve__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FUi");
    void push_back(const BitmapHandle&) __asm__("push_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRC26TResourceHandle_8x_bitmap_");
};

class CAnimTimerBase : public CGameClassAllocator {
public:
    // 4: table of virtual functions
    virtual ~CAnimTimerBase();
};
class CAnimTimer : public CAnimTimerBase {
public:
    int unknown8;
    int flags;                              // 12
    float rate;                             // 16
    float duration;                         // 20
    int frameCount;                         // 24
    char unknown28[36];

    CAnimTimer() __asm__("__ct__10CAnimTimerFv");
    CAnimTimer(const CAnimTimer& other) __asm__("__ct__10CAnimTimerFRC10CAnimTimer");
    float GetFrame(float time) const __asm__("GetFrame__10CAnimTimerCFf");
    float GetNextFrame(float time) const __asm__("GetPrevFrame__10CAnimTimerCFf");
    void UpdateDuration() __asm__("UpdateDuration__10CAnimTimerFv");
    void SetFrameCount(int count) {
        frameCount = count;
        UpdateDuration();
    }
    void SetRate(float value) {
        rate = value;
        UpdateDuration();
    }
};

enum mesh_type { mesh_type0 };
enum MaterialFromBitmapType { MaterialFromBitmapType0 };
struct vector4;

class CBaseTexture : public CGameClassAllocator {
public:
    x_std::string name;                     // 4
    CAnimTimer* timer;                      // 8
    int bitmapCount : 10;                   // 12
    uint format : 3;
    uint unowned : 1;                       // the bitmap belongs to somebody else
    int references : 18;
    BitmapHandles handles;                  // 16
    x_bitmap* bitmaps;                      // 32
    CMeshResource* meshResource;            // 36
    // 40: table of virtual functions

    CBaseTexture(CMeshResource* resource = 0);
    CBaseTexture(x_bitmap* bitmap);
    virtual ~CBaseTexture();                                                // 1
    virtual int Load(const char* path, int mode);                           // 2
    virtual void Activate(int stage, float time, const CAnimTimer*, int);   // 3

    int Load(const char** paths, int count);
    x_bitmap* Bitmap(int index);
    int GetFrameInfo(float time, const CAnimTimer*, int& blend, int& next, float& fraction) const;
    void CreateTimer(float rate, int flags);
    static void LoadedCallback(void* data);

    // The bitmap, after it is registered in video memory. Keep this as one function: split into helpers, the compiler tests the pointer again.
    x_bitmap* ReadyBitmap(int index) {
        x_bitmap* bitmap = 0;
        if (index >= 0 && index < bitmapCount) {
            if (bitmaps)
                bitmap = &bitmaps[index];
            else
                bitmap = handles[index].Get();
        }
        if (bitmap && bitmap->textureId == -1 && !lbl_802A4AD4)
            VRAM_Register__FR8x_bitmap(bitmap);
        return bitmap;
    }
    bool IsLoaded() const {
        if (bitmaps)
            return true;
        for (int i = 0; i < bitmapCount; ++i) {
            if (i >= handles.size())
                return false;
            if (handles[i].IsLoaded() != 1)
                return false;
        }
        return true;
    }
    void AddReference() { ++references; }
};
class CRenderTargetTexture : public CBaseTexture {
public:
    CRenderTargetTexture();
    virtual ~CRenderTargetTexture();
};
// What LoadedCallback needs to know.
struct BitmapRequest {
    CBaseTexture* texture;
    int index;                              // 4
    ~BitmapRequest() {}
    BitmapRequest(CBaseTexture* texture_, int index_) : texture(texture_), index(index_) {}
};

// Moves or scales the texture coordinates over time.
class CUVModifier {
public:
    unsigned short type;
    unsigned short function;                // 2
    vector2 speed;                          // 4
    vector2 frequency;                      // 12
    float amplitude;                        // 20
    float offset;                           // 24
    vector2 value;                          // 28

    CUVModifier() : type(0), function(0), speed(0.0f, 0.0f), frequency(0.0f, 0.0f), amplitude(1.0f), offset(0.0f) {
        value.y = value.x = 0.0f;
    }
    void Update();
    void Load(Iff& iff) {
        int number;
        float unused;
        iff.read(&number, 1);
        type = number;
        iff.read(&number, 1);
        function = number;
        iff.read(&speed.x, 2);
        iff.read(&frequency.x, 2);
        iff.read(&unused, 1);
        iff.read(&amplitude, 1);
        iff.read(&offset, 1);
        value.y = 0.0f;
        value.x = 0.0f;
    }
    bool operator==(const CUVModifier& other) const {
        return *reinterpret_cast<const int*>(this) == *reinterpret_cast<const int*>(&other) && speed == other.speed &&
               frequency == other.frequency && amplitude == other.amplitude && offset == other.offset &&
               value.x == other.value.x && value.y == other.value.y;
    }
};

class CBaseTextureStage : public CGameClassAllocator {
public:
    int texture;                            // 4: index in CMaterialManager, or -1
    float bias;                             // 8
    vector2 scale;                          // 12
    CUVModifier uv;                         // 20
    union {
        struct {
            uint unknownA : 6;
            uint unknownB : 2;
            uint unknownC : 4;
            uint unknownD : 4;
            uint wrapU : 4;
            uint wrapV : 4;
            uint index : 4;
            uint type : 4;
        };
        int flags;                          // 56
    };

    CBaseTextureStage();
    bool operator==(const CBaseTextureStage& other) const;
    void Load(Iff& iff, int index, int textureCount, const int* textures);
    void InitializeFlags() {
        unknownA = 0;
        unknownB = 0;
        unknownC = 0;
        unknownD = 0;
        wrapU = 2;
        wrapV = 2;
        index = 0;
        type = 0;
    }
    void Initialize() {
        texture = -1;
        bias = 1.0f;
        scale.y = 1.0f;
        scale.x = 1.0f;
        InitializeFlags();
    }
};

extern "C" CBaseTextureStage* fn_8022F07C(CBaseTextureStage* first, CBaseTextureStage* last, CBaseTextureStage* to);   // x_std::copy
class CBaseRenderStage : public CGameClassAllocator {
public:
    short shader;                           // 2
    short casterShader;                     // 4
    short shadowedShader;                   // 6
    short stageCount;                       // 8
    CBaseTextureStage* stages;              // 12
    // 16: table of virtual functions

    CBaseRenderStage();
    virtual ~CBaseRenderStage();                                            // 1
    virtual bool operator==(const CBaseRenderStage& other) const;           // 2
    virtual void Load(Iff& iff, int index, int textureCount, const int* textures, mesh_type type);  // 3
    virtual void unused4() = 0;                                             // 4

    int GetTextureIndex(int i) const {
        if (i >= 0 && i < stageCount && stages)
            return stages[i].texture;
        return -1;
    }
    CBaseTextureStage* TextureStage(int i) const { if (i >= 0 && i < stageCount && stages) return &stages[i]; return 0; }
    inline void SetTextureIndex(int i, int texture);
    void SetStageCount(int count) {
        if (count > stageCount) {
            CBaseTextureStage* larger = new CBaseTextureStage[count];
            if (stages)
                fn_8022F07C(stages, stages + stageCount, larger);
            delete[] stages;
            stages = larger;
        }
        stageCount = count;
    }
};

class CBaseMaterial : public CGameClassAllocator {
public:
    int sortKey;                            // 4
    int killTime;                           // 8: -1 while the material is used
    short id;                               // 12
    short references;                       // 14
    short type;                             // 16
    short blendMode;                        // 18
    uint flags;                             // 20
    float alpha;                            // 24
    int stageCount;                         // 28
    CBaseRenderStage* stages[4];            // 32
    CBaseMaterial* nextOpaque;              // 48
    CDeferredClient* opaqueClients;         // 52
    CBaseMaterial* nextTransparent;         // 56
    CDeferredClient* transparentClients;    // 60
    // 64: table of virtual functions

    CBaseMaterial(int id);
    virtual ~CBaseMaterial();                                               // 1
    virtual void Activate(int stage, float time, const CAnimTimer*) = 0;    // 2
    virtual void ComputeSortKey();                                          // 3
    virtual void Load(Iff& iff, int index, int textureCount, const int* textures, mesh_type type);  // 4
    virtual bool operator==(const CBaseMaterial& other) const;              // 5
    virtual CBaseRenderStage* CreateRenderStage() = 0;                      // 6

    void Initialize();
    void SetDefault();
    void AddReference() {
        killTime = -1;
        ++references;
    }
    void SetTextureIndex(int stage, int i, int texture);
    CBaseRenderStage* Stage(int i) const {
        return i < stageCount ? stages[i] : 0;
    }
    bool HasBlendMode(int mode) const { return blendMode == mode; }
    bool HasFlag(uint mask) const { return (flags & mask) != 0; }
};

class CBaseShader : public CGameClassAllocator {
public:
    int references;                         // 4
    char unknown8[16];
    // 24: table of virtual functions
    virtual ~CBaseShader();
};
class CShaders : public x_std::vector_base<CBaseShader*> {
public:
    CShaders(const x_std::allocator& a = x_std::allocator()) __asm__("fn_8022F100");
    ~CShaders();
    void pop_back() __asm__("fn_8022F178");
};
class CMatrices : public x_std::vector_base<matrix4> {
public:
    CMatrices(const x_std::allocator& a = x_std::allocator()) __asm__("fn_8022F128");
    ~CMatrices();
    void resize(uint count, const matrix4& value) __asm__("resize__Q25x_std46vector_7matrix4_Q25x_std19allocator_7matrix4__FUi7matrix4");
};

class CDeferredRenderBase;
// One renderer that waits for the sorted render pass.
class CDeferredClient {
public:
    CDeferredClient* next;
    int flags;                              // 4
    int unknown8;
    int unknown12;
    int unknown16;
    short unknown20;
    short order;                            // 22
    const CDeferredRenderBase* renderer;    // 24
    float unknown28;
    int unknown32;
    float alpha;                            // 36
    int unknown40[7];
    int unknown68;
    short unknown72;
    signed char unknown74;
    signed char unknown75;
    int unknown76[3];

    void Begin(const CDeferredRenderBase* renderer_) {
        next = 0;
        renderer = renderer_;
        flags = 0;
        unknown8 = 0;
        unknown20 = 0;
        order = 0;
        unknown28 = 0.0f;
        unknown32 = 0;
        alpha = 1.0f;
        unknown74 = 0;
        unknown40[0] = 0;
        unknown40[1] = 0;
        unknown40[2] = 0;
        unknown40[3] = 0;
        unknown40[4] = 0;
        unknown40[5] = 0;
        unknown40[6] = 0;
        unknown68 = 0;
        unknown72 = -1;
        unknown75 = -1;
    }
    CDeferredClient() { memset(this, 0, sizeof(CDeferredClient)); }
};
class CDeferredClients : public x_std::vector_base<CDeferredClient> {
public:
    CDeferredClients(const x_std::allocator& a = x_std::allocator()) __asm__("fn_8022F150");
    ~CDeferredClients();
    void resize(uint count, const CDeferredClient& value) __asm__("resize__Q25x_std64vector_15CDeferredClient_Q25x_std28allocator_15CDeferredClient__FUi15CDeferredClient");
};

class CAnimTimers : public x_std::vector_base<CAnimTimer*> {
public:
    void reserve(uint count) __asm__("reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi");
    void push_back(CAnimTimer* const&) __asm__("push_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCP10CAnimTimer");
};

// Names and material numbers of a mesh.
class CMaterialList {
public:
    struct Implementation {
        float unknown0;
        int material;                       // 4
        int flags;                          // 8
        int next;                           // 12
    };
    x_std::strings names;
    x_std::vector_base<Implementation> entries;     // 16

    int GetMaterial(int i) const { return i >= 0 ? entries[i].material : -1; }
    void SetMaterial(int i, int material) {
        if (i >= 0)
            entries[i].material = material;
    }
    void SetFlag(int i, int flag) {
        if (i >= 0)
            entries[i].flags |= flag;
    }
    void Reserve(int count) __asm__("fn_80127768");
    int AddMaterial(const char* name, int material) __asm__("AddMaterial__13CMaterialListFPCci");
};

struct RenderSettings {
    int unknown0, unknown4, unknown8;
    RenderSettings() : unknown0(4), unknown4(4), unknown8(4) {}
};

// The first data of the manager; nothing that is known reads it.
struct MaterialManagerBase {
    int unknown0, unknown4, unknown8, unknown12;
    MaterialManagerBase() : unknown0(0), unknown4(0), unknown8(0), unknown12(0) {}
};
class CMaterialManager : public MaterialManagerBase {
public:
    CBaseTexture* textures[1280];           // 16
    CBaseMaterial* materials[1824];         // 5136
    CShaders shaders;                       // 12432
    CShaders shadowedShaders;               // 12448
    CShaders casterShaders;                 // 12464
    int textureCount;                       // 12480
    int materialCount;                      // 12484
    int firstKilled;                        // 12488
    int activeStageCount;                   // 12492
    int defaultMaterial;                    // 12496
    int defaultTexture;                     // 12500
    float unknown12504;
    CBaseMaterial* opaqueMaterials;         // 12508
    CBaseMaterial* transparentMaterials;    // 12512
    int minimumOrder;                       // 12516
    CMatrices matrices;                     // 12520
    int matrixCount;                        // 12536
    CDeferredClients clients;               // 12540
    int clientCount;                        // 12556
    CDeferredClient* client;                // 12560
    int clientMaterial;                     // 12564
    int unknown12568[2];
    uint64 staticDistortion;                // 12576
    int unknown12584;                       // four shaders or materials, -1: none
    int unknown12588;
    int unknown12592;
    int unknown12596;
    int unknown12600;
    int unknown12604;
    RenderSettings settings;                // 12608
    // 12620: table of virtual functions

    CMaterialManager();
    virtual ~CMaterialManager();                                            // 1
    virtual void Load(Iff& iff, int** materials, int* count, const x_std::strings* names, CMeshResource*, mesh_type);   // 2
    virtual void Load(Iff& iff, CMaterialList* list, const x_std::strings* names, CMeshResource*, mesh_type, CAnimTimers* timers);  // 3
    virtual int NewMaterialFromBitmap(x_bitmap* bitmap, x_bitmap* second, MaterialFromBitmapType type) = 0;  // 4
    virtual int LoadShader(uint64 id, mesh_type);                           // 5
    virtual int LoadCasterShader(uint64 id, mesh_type);                     // 6
    virtual int LoadShadowedShader(uint64 id, mesh_type);                   // 7
    virtual void OverrideShaderOnSkybox(int);                               // 8
    virtual void PreActivate();                                             // 9
    virtual void ActivateMaterial(int material, int stage, float time, const CAnimTimer*);  // 10
    virtual void UpdateMaterial(int material, int stage, float time, const CAnimTimer*);    // 11
    virtual void PostActivate();                                            // 12
    virtual void DeferredRender(int opaque, int transparent);               // 13
    virtual int Light(const matrix4* world, mesh_type type, vector4* positions, vector4* colors);  // 14
    virtual int AllocRenderTargetTexture();                                 // 15
    virtual void HandleEndOfFrame();                                        // 16
    virtual int CreateNewMaterial() = 0;                                    // 17
    virtual CBaseTexture* CreateNewTexture(CMeshResource*);                 // 18
    virtual uint64 GetStaticDistortionWaterSUID();                          // 19

    void FinishInitialization();
    void SetupDefaultMaterial();
    void Update();
    void FlushMaterialsMarkedAsKilled(int age);
    int LoadImageFile(const char* path, int* width, int* height);
    int LoadImageFile(const char* path, int blendMode, int* width, int* height);
    void DeferredPreRender();
    void DeferredBegin(const CDeferredRenderBase* renderer, int material);
    int DeferredAllocMatrices(int count);
    void DeferredEnd();
    x_bitmap* GetTextureFromMaterial(int material, int stage, int i) const;
    CBaseTexture* GetBaseTextureFromMaterial(int material, int stage, int i) const;
    CBaseTextureStage* GetBaseTextureStageFromMaterial(int material, int stage, int i) const;
    CBaseRenderStage* GetBaseRenderStageFromMaterial(int material, int stage) const;
    int LoadTexture(const char* path, CMeshResource* resource, int mode);
    int FindTextureSlot(const char* path);
    int FindTextureSlot();
    void ActivateTexture(int texture, int stage, float time, const CAnimTimer*, int);
    void DeleteMaterial(int material);
    void DeleteTexture(int texture);
    void ReferenceTexture(int texture);
    void DeleteShader(int shader);
    void DeleteShadowedShader(int shader);
    void DeleteCasterShader(int shader);
    int AllTexturesLoaded(CMaterialList* list);

    void KillMaterial(int material) {
        delete materials[material];
        materials[material] = 0;
        while (materialCount > 0 && !materials[materialCount - 1])
            --materialCount;
    }
    void KillTexture(int texture) {
        delete textures[texture];
        textures[texture] = 0;
        while (textureCount > 0 && !textures[textureCount - 1])
            --textureCount;
    }
    static void KillShader(int shader, CShaders& list) {
        if (list[shader]) {
            if (--list[shader]->references <= 0) {
                if (list[shader]) {
                    delete list[shader];
                    list[shader] = 0;
                }
                while (!list.empty() && !list.back())
                    list.pop_back();
            }
        }
    }
};

inline void CBaseRenderStage::SetTextureIndex(int i, int texture) {
    if (!stages) {
        stageCount = 1;
        stages = new CBaseTextureStage[1];
    } else if (i >= stageCount)
        return;
    if (i >= 0 && i < stageCount && stages) {
        if (stages[i].texture != -1)
            _g_pMaterialManager->DeleteTexture(stages[i].texture);
        stages[i].texture = texture;
    }
}
#endif
