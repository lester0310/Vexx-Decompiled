// CParticleContainer: the particle, swoosh and shimmer systems of one level (0x80052FE8 - 0x80053C28).
// INFERRED: the file name, from the class.
// Class names come from the retail symbols; most member names are guesses from their use.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8025A6F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025A724[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025A740[] = "Filename not saved in release builds.";

extern "C" void __builtin_delete(void*);
class CActor;
class CLevel;
class CParticle;
class CPartDef;
class CEmitDef;
class x_bitmap;
struct vector3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];

    matrix4() {}
    matrix4(const vector3& position) {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
        m[3][0] = position.x;
        m[3][1] = position.y;
        m[3][2] = position.z;
    }
};

int x_strlen(const char*) __asm__("x_strlen__FPCc");
extern const char* m_EmptyData__Q25x_std6string;
extern unsigned int npos__Q25x_std6string;

namespace x_std {
class string {
public:
    char* data;

    string(const char* text);
    string(const string& other);
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    string& operator+=(const char* text) __asm__("__apl__Q25x_std6stringFPCc");
    const char& operator[](int index) const { return data[index]; }
    unsigned int length() const { return reinterpret_cast<const int*>(data)[-2]; }
    unsigned int find(const char* text, unsigned int start) const __asm__("find__Q25x_std6stringCFPCcUi");
    unsigned int rfind(char c, unsigned int start) const __asm__("rfind__Q25x_std6stringCFcUi");
    void ToLower() __asm__("x_to_lower__Q25x_std6stringFv");
    void RemoveLast(unsigned int count) __asm__("x_trim_right__Q25x_std6stringFUi");
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};

template <class T> class allocator {
public:
    allocator() {}
};
template <class T, class A = allocator<T> > class vector {
    A allocator_;
    T* first;
    T* last;
    T* limit;

public:
    vector(const A& a = A());
    ~vector();
    int size() const { return last - first; }
};
}

template <class T> class auto_ptr {
    T* object;

public:
    auto_ptr() : object(0) {}
    ~auto_ptr() { delete object; }
    void reset() {
        delete object;
        object = 0;
    }
    void reset(T* object_) {
        delete object;
        object = object_;
    }
    void Clear() { object = 0; }
    T* get() const { return object; }
    T* operator->() const { return object; }
    bool IsSet() const { return object != 0; }
};

template <class T> class safe_ptr {
    int words[3];

public:
    safe_ptr();
    ~safe_ptr();
};

class CGame {
public:
    void GetDataFileName(const char* name, char* path) const __asm__("GetDataFileName__5CGameCFPCcPc");
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");
};

#include "game/level.hpp"

class CSwooshManager {
    char field0[24];

public:
    CSwooshManager();
    ~CSwooshManager();
    void Load(const char* path) __asm__("LoadSwooshDefinitions__14CSwooshManagerFPCc");
};

struct CSwooshPoint;
struct CRenderSwooshTable {
    int field0;
    x_std::vector<CSwooshPoint*> points;

    void Reserve(int count) __asm__("Initialise__18CRenderSwooshTableFi");
};

class CLoadParticle;
class CSwooshSystem {
public:
    CLevel* level;
    int maxPoints;
    int count;                  // 8
    char field12[108];

    CSwooshSystem(unsigned int maxPoints, CSwooshManager* manager, CLoadParticle* loader, float rate);
    ~CSwooshSystem();
    void Initialise(CRenderSwooshTable* table);
    void Advance(float time);
    void Render(const matrix4* camera) __asm__("RenderSwooshes__13CSwooshSystemFR7matrix4");
};

struct CStringHash {
    unsigned int hash;

    CStringHash(const char* text) { *this = text; }
    CStringHash(const CStringHash& other) : hash(other.hash) {}
    CStringHash& operator=(const char* text) __asm__("__as__11CStringHashFPCc");
};

struct CPartFlags {
    int Test(int mask) const __asm__("IsSet__8CPartDefCFi");
};

struct CSpawnParticleVars {
    int positionOnly;
    int field4;
    safe_ptr<CActor> actor;     // 8
    int hotPoint;               // 20
    int field24;
    int field28;

    CSpawnParticleVars() { Clear(); }
    void Clear() __asm__("Clear__18CSpawnParticleVarsFv");
};

class CParticleSystem;
class CEffectSys {
    char field0[0x1B4];

public:
    CEffectSys();
    ~CEffectSys();
    CPartFlags* FindPartDef(CStringHash name) __asm__("FindPartDef__10CEffectSysF11CStringHash");
    void AddSimpleEffect(const x_std::string& name, CPartFlags* part, CEmitDef* emitter, matrix4* matrix, vector3* a, vector3* b,
                         vector3* c)
        __asm__("AddSimpleEffect__10CEffectSysFRCQ25x_std6stringP8CPartDefP8CEmitDefP7matrix4P7vector3P7vector3P7vector3");
    CParticle* Spawn(const x_std::string& name, CParticleSystem* system, float time, int flags, const matrix4& matrix,
                     CParticle* parent, unsigned int count, const CSpawnParticleVars* vars)
        __asm__("Spawn__10CEffectSysFRCQ25x_std6stringP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars");
};

class CLoadParticle {
public:
    CSwooshManager* swooshes;
    int field4;
    x_std::string folder;       // 8
    char field12[212];
    CLevel* level;              // 224

    CLoadParticle();
    ~CLoadParticle();
    int LoadPartDef(CEffectSys& effects, x_std::string& file, x_std::string& name)
        __asm__("LoadPartDef__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string");
    int LoadEffect(CEffectSys& effects, x_std::string& file, x_std::string& name) __asm__("LoadEffect__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string");
};

class CRenderParticleTable {
    char field0[88];

public:
    CRenderParticleTable();
    ~CRenderParticleTable();
    void Initialise(CParticleSystem* system, int count) __asm__("Initialise__20CRenderParticleTableFP15CParticleSystemi");
};

class CParticleSystem {
public:
    CEffectSys* effects;        // 0
    float scaledTime;
    float deltaTime;
    float previousDeltaTime;
    float timeScale;            // 16
    char field20[12];
    int particleCount;          // 32
    char field36[68];
    CSwooshSystem* swooshes;    // 104
    CLoadParticle* loader;      // 108
    long long field112[2172];   // some member of 8 bytes gives the size of 17496

    void SetDeltaTime(float time) {
        float previous = deltaTime;
        deltaTime = time;
        previousDeltaTime = previous;
        scaledTime = time * timeScale;
    }

    CParticleSystem();
    void Initialise(CEffectSys* effects, CSwooshSystem* swooshes, CLoadParticle* loader, CRenderParticleTable* table,
                    CLevel* level, float rate, unsigned int count, unsigned int limit)
        __asm__("Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi");
    void KillAll() __asm__("KillAll__15CParticleSystemFv");
    void Render(const matrix4* camera, int stage) __asm__("CParticleSystem_Render");

    virtual ~CParticleSystem();
    virtual void Advance();
};

class CPostProcessing {
public:
    class CEffect {
    public:
        char field0[32];

        virtual ~CEffect();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void SetActive(int active);
    };

    void AddEffect(CEffect* effect) __asm__("AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect");
    void RemoveEffect(CEffect* effect) __asm__("RemoveEffect__15CPostProcessingFPQ215CPostProcessing7CEffect");
};

class CShimmerEffect : public CPostProcessing::CEffect {
public:
    char field36[16];
    CParticleSystem* particles; // 52

    static CShimmerEffect* Alloc(CLevel* level, x_bitmap* bitmap) __asm__("Alloc__14CShimmerEffectFP6CLevelP8x_bitmap");
};

class CDebug {
public:
    void PrintToScreen(const char* format, float x, float y, ...) __asm__("CDebugI_PrintToScreen_802269B0");
};

extern "C" {
extern CGame* _g_Game;
extern CPostProcessing* _s_pPostProcessing__15CPostProcessing;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CSwooshManager* m_SwooshManager__18CParticleContainer __attribute__((aligned(8))) = 0;
int m_SwooshManagerReferenceCount__18CParticleContainer = 0;
int Limiter_1124 = 5;
int Limiter_1132 = 5;
int numberOfNULLParticlesToDisplay_1144 = 10;
extern CDebug Steve;
extern int Rendering__13DebugSettings[6];










}

class CParticleContainer {
    CLevel* level;
    auto_ptr<CParticleSystem> system;           // 4
    auto_ptr<CEffectSys> effects;               // 8
    auto_ptr<CLoadParticle> loader;             // 12
    auto_ptr<CRenderParticleTable> table;       // 16
    auto_ptr<CRenderSwooshTable> swooshTable;   // 20
    auto_ptr<CSwooshSystem> swooshes;           // 24
    CShimmerEffect* shimmer;                    // 28

public:
    CParticleContainer(CLevel* level);
    ~CParticleContainer();
    void EnableParticleSystem();
    void CreateResources();
    void Render(int stage);
    CParticle* SpawnParticle(const char* name, int flags, const matrix4& matrix, const CSpawnParticleVars* vars);
    void Update();
    CParticle* SpawnParticle(int argument, const char* name, const vector3& position);
    CShimmerEffect* Shimmer();
};

// 0x80052FE8 (396 bytes): __dt__18CParticleContainerFv
CParticleContainer::~CParticleContainer() {
    if (system.IsSet())
        system->KillAll();
    if (shimmer) {
        _s_pPostProcessing__15CPostProcessing->RemoveEffect(shimmer);
        delete shimmer;
        shimmer = 0;
    }
    if (swooshes.IsSet()) {
        if (--m_SwooshManagerReferenceCount__18CParticleContainer == 0) {
            delete m_SwooshManager__18CParticleContainer;
            m_SwooshManager__18CParticleContainer = 0;
        }
    }
}

// 0x80053174 (660 bytes): CParticleContainer::EnableParticleSystem
void CParticleContainer::EnableParticleSystem() {
    int limit;
    if (level->m_properties.m_particleLimit == -1)
        limit = 10;
    else if (level->m_properties.m_particleLimit < 10)
        limit = 10;
    else
        limit = level->m_properties.m_particleLimit;
    const float countScale = 0.8f;
    const float tableScale = 1.1f;
    float particles = limit;
    int count = int(particles * countScale);
    int tableSize = int(particles * tableScale);
    int swooshLimit;
    if (level->m_properties.m_swooshLimit == -1)
        swooshLimit = 10;
    else if (level->m_properties.m_swooshLimit < 10)
        swooshLimit = 10;
    else
        swooshLimit = level->m_properties.m_swooshLimit;

    table.reset();
    table.reset(new CRenderParticleTable);
    table->Initialise(system.get(), tableSize);
    swooshes.reset();
    swooshes.reset(new CSwooshSystem(swooshLimit, m_SwooshManager__18CParticleContainer, loader.get(), 60.0f));
    swooshes->level = level;
    swooshTable.reset();
    swooshTable.reset(new CRenderSwooshTable);
    swooshTable->Reserve(swooshes->maxPoints);
    swooshes->Initialise(swooshTable.get());
    system.reset();
    system.reset(new CParticleSystem);
    system->Initialise(effects.get(), swooshes.get(), loader.get(), table.get(), level, 60.0f, count, limit);
    Shimmer();
}

// 0x80053408 (296 bytes): InitializeParticleSystem__18CParticleContainerFv
void CParticleContainer::CreateResources() {
    effects.reset();
    effects.reset(new CEffectSys);
    if (!m_SwooshManager__18CParticleContainer) {
        m_SwooshManager__18CParticleContainer = new CSwooshManager;
        char path[264];
        _g_Game->GetDataFileName("Data\\Swooshes\\Swooshes.swh", path);
        m_SwooshManager__18CParticleContainer->Load(path);
    }
    ++m_SwooshManagerReferenceCount__18CParticleContainer;
    loader.reset();
    loader.reset(new CLoadParticle);
    loader->folder = ".";
    loader->swooshes = m_SwooshManager__18CParticleContainer;
    loader->level = level;
}

// 0x80053530 (264 bytes): CParticleContainer::Render
void CParticleContainer::Render(int stage) {
    if (!system.IsSet() || Rendering__13DebugSettings[0] == 0 || Rendering__13DebugSettings[3] == 0)
        return;

    matrix4 camera;
    if (!level->GetCurrentCameraMatrix(&camera))
        return;

    if (stage == 1)
        system->swooshes->Render(&camera);
    if (system->particleCount != 0) {
        system->Render(&camera, stage);
        Steve.PrintToScreen("particle count:%d", 50.0f, 370.0f, system->particleCount);
        Steve.PrintToScreen("Swoosh points:%d", 50.0f, 380.0f, swooshes->count);
    }
}

extern "C" {
extern const char lbl_8025A7D0[] = "data\\particle\\";   // a second copy, which retail has too
}

// 0x80053638 (980 bytes): SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars
CParticle* CParticleContainer::SpawnParticle(const char* name, int flags, const matrix4& matrix, const CSpawnParticleVars* vars) {
    CParticle* particle = 0;
    if (name && *name) {
        CParticleSystem* particles = system.get();
        CEffectSys* effectSystem = particles->effects;
        char path[264];
        _g_Game->GetDataFileName(name, path);
        x_std::string file(path);
        file.ToLower();
        // The name of the effect is what follows the particle folder, without the extension.
        int start = file.find("data\\particle\\", 0);
        start += x_strlen(lbl_8025A7D0);
        x_std::string effect = start - 1 < 0 ? file : x_std::string(file.data + start);
        bool isPart = false;
        int dot = effect.rfind('.', npos__Q25x_std6string);
        if (dot > 0) {
            isPart = effect[dot + 1] == 'p';
            effect.RemoveLast(effect.length() - dot);
        }
        x_std::string spawned(effect);
        if (isPart) {
            if (!particles->loader->LoadPartDef(*effectSystem, file, effect)) {
                if (Limiter_1124 > 0) {
                    --Limiter_1124;
                    _g_Game->LogWarning("cant load particle [%s] for [%s]", file.data, effect.data);
                }
                return 0;
            }
            spawned += "_1Part_";
            effectSystem->AddSimpleEffect(spawned, effectSystem->FindPartDef(effect.data), 0, 0, 0, 0, 0);
        } else {
            if (!particles->loader->LoadEffect(*effectSystem, file, effect)) {
                if (Limiter_1132 > 0) {
                    --Limiter_1132;
                    _g_Game->LogWarning("cant load particle EFFECT definition [%s] for [%s]", file.data, effect.data);
                }
                return 0;
            }
        }
        CPartFlags* part = effectSystem->FindPartDef(effect.data);
        if (part && part->Test(0x2000000)) {
            if (!shimmer) {
                shimmer = CShimmerEffect::Alloc(level, 0);
                _s_pPostProcessing__15CPostProcessing->AddEffect(shimmer);
                shimmer->SetActive(1);
            }
            particles = shimmer->particles;
        }
        // INFERRED: the two references. Only the register numbers of retail show that the addresses of both parameters were
        // taken somewhere; how the original wrote it is not known. They change nothing.
        const int& spawnFlags = flags;
        const CSpawnParticleVars* const& spawnVars = vars;
        particle = effectSystem->Spawn(spawned, particles, level->m_time, spawnFlags, matrix, 0, 0, spawnVars);
    }
    if (!particle) {
        if (numberOfNULLParticlesToDisplay_1144 > 0) {
            _g_Game->LogWarning("Particle spawn for '%s' returned Null", name);
            --numberOfNULLParticlesToDisplay_1144;
        }
    }
    return particle;
}

extern "C" {
// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_8025A878[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80053A0C (44 bytes): __ct__18CParticleContainerFP6CLevel
CParticleContainer::CParticleContainer(CLevel* level_) : level(level_), shimmer(0) {
    system.Clear();
    swooshes.Clear();
}

// 0x80053A38 (148 bytes): CParticleContainer::Update
void CParticleContainer::Update() {
    if (system.IsSet()) {
        system->SetDeltaTime(level->m_time);
        system->Advance();
        system->swooshes->Advance(level->m_time);
    }
}

// 0x80053ACC (224 bytes): SpawnParticle__18CParticleContainerFPCvPCcRC7vector3
CParticle* CParticleContainer::SpawnParticle(int argument, const char* name, const vector3& position) {
    CSpawnParticleVars vars;
    vars.hotPoint = -1;
    vars.field24 = argument;
    return SpawnParticle(name, 1, matrix4(position), &vars);
}

// 0x80053BAC (124 bytes): Shimmer__18CParticleContainerFv
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CShimmerEffect* CParticleContainer::Shimmer() {
    if (!shimmer) {
        shimmer = CShimmerEffect::Alloc(level, 0);
        _s_pPostProcessing__15CPostProcessing->AddEffect(shimmer);
        shimmer->SetActive(1);
    }
    return shimmer;
}
