// Vexx (GJXP51) - CLevel: a level with its actors, cameras, regions, collisions, clock and performances
// Range: 0x80046F80 - 0x80052670 (46832 bytes, 172 functions).
// Built with -mps-float. Owns .rodata 0x80259E00-0x8025A498 and .bss 0x80303A04-0x803078D0, so the constants must stay literals.
// The compiler makes the method table here. The build compares it with retail and links it from a unit of its own (link order).
// Names without a symbol come from the PS2 match list or are inferred.
#pragma implementation "level.hpp"    // this file writes the method table of CLevel
#include "game/level_tail_types.hpp"

extern "C" {
// Strings of the inline functions in the shared headers. The code that used most of them is gone, but retail keeps one copy for each source file.
extern const char lbl_80259E00[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259E2C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80259E48[] = "Filename not saved in release builds.";
extern const char lbl_80259E70[] = "";    // use it as &lbl_80259E70[0]: with the plain name the compiler makes a second copy
extern const char lbl_80259E74[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

// An element of the list of actors by number: a one-word structure, passed by value.
struct ActorSlot {
    CActor* actor;
    ActorSlot() : actor(0) {}
};
struct Allocator { Allocator() {} };
struct Parser {
    virtual void V1(); virtual void V2(); virtual void V3();
    virtual int IsAtEnd();                                      // 4
    virtual void Next();                                        // 5
    virtual int Depth();                                        // 6
    virtual void V7();
    virtual const char* Token();                                // 8
    virtual void V9();
    virtual const char* String();                               // 10
    virtual int Is(const char* token);                          // 11
    VIRTUALS8(A) VIRTUALS8(B) VIRTUALS8(C) VIRTUALS8(D) VIRTUALS8(E)
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void Expect(const char* token);                     // 57
    virtual void ReportUnknown(const char* what);               // 58
};
struct PlainParser : Parser {
    char pad4[2192];
    void* data;                     // 2196
    char pad2200[3112];
    PlainParser(const char* name) __asm__("__ct__20CPlainTextFileParserFPCc");
    virtual ~PlainParser();
    int Load(const char* name, int) __asm__("Load__20CPlainTextFileParserFPCc");
    const char* RawData() const __asm__("RawData__20CPlainTextFileParserCFv");
    int RawDataLength() const __asm__("RawDataLength__20CPlainTextFileParserCFv_800B8668");
};
struct CompiledParser : Parser {
    char pad4[64];
    CompiledParser() __asm__("__ct__23CCompiledTextFileParserFv");
    virtual ~CompiledParser();
    int OpenStream(const void* data, int length) __asm__("OpenStream__23CCompiledTextFileParserFPCvi");
};
struct Path;
struct CVisibility {
    char pad0[36];
    CVisibility(const char* name) __asm__("__ct__11CVisibilityFPCc");
    ~CVisibility();
    int isValid() __asm__("isValid__11CVisibilityFv");
};
// The vector that the list of strings is made of. (INFERRED name)
struct StringPointers {
    char pad0[16];
    StringPointers(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_");
};
struct Strings : StringPointers {
    Strings() {}
    ~Strings();
    void push_back(String*) __asm__("push_back__Q25x_std7stringsFPQ25x_std6string");
    void Add(const char* text) { push_back(new String(text)); }
};
struct CPreCacheManager {
    char pad0[196];
    CPreCacheManager(CLevel* level) __asm__("__ct__16CPreCacheManagerFP6CLevel");
    ~CPreCacheManager();
    void Load(const Strings& files) __asm__("LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings");
};
struct CParticleContainer {
    int word0;
    void* systems;                  // 4
    char pad8[16];
    void* swooshes;                 // 24
    char pad28[4];
    CParticleContainer(CLevel* level);
    ~CParticleContainer();
};
struct PostProcessing {
    char pad0[64];
    CCamera* camera;                 // 64
    CLevel* level;                   // 68
    char pad72[72];
    int word144;
};
struct LoadScreenBase { char pad0[20]; };
struct LoadScreen : LoadScreenBase {
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7();
};

inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct CDeity : CActor {
    int word612;
    LevelSettings settings;         // 616
};

struct Matrix4 {
    float M[4][4];
    vector3 Translation() const { return vector3(M[3][0], M[3][1], M[3][2]); }
    // Inverse of a matrix with rotation, scale and translation.
    bool InvertSRT() {
        Matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;
        if (Absolute(Determinant) < 0.0001f)
            return false;
        Determinant = 1.0f / Determinant;
        M[0][0] = Determinant * c1;
        M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
        M[0][2] = Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
        M[0][3] = 0.0f;
        M[1][0] = -Determinant * c0;
        M[1][1] = Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
        M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
        M[1][3] = 0.0f;
        M[2][0] = Determinant * c2;
        M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
        M[2][2] = Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
        M[2][3] = 0.0f;
        M[3][0] = -(Src.M[3][0] * M[0][0] + Src.M[3][1] * M[1][0] + Src.M[3][2] * M[2][0]);
        M[3][1] = -(Src.M[3][0] * M[0][1] + Src.M[3][1] * M[1][1] + Src.M[3][2] * M[2][1]);
        M[3][2] = -(Src.M[3][0] * M[0][2] + Src.M[3][1] * M[1][2] + Src.M[3][2] * M[2][2]);
        M[3][3] = 1.0f;
        return true;
    }
};
struct Region : CActor {
    char pad612[8];
    Region* group;                  // 620: the region that this one is a part of
};
struct Collision {
    int words0[2];
    vector3 motion;                 // 8: of the actor that moved
    int words20[21];
    float Distance() const __asm__("Distance__10CCollisionCFv");
};
inline bool operator<(const Collision& a, const Collision& b) { return a.Distance() < b.Distance(); }
// What the actors that take part in a collision answer.
struct CollisionResponse {
    int stops;                      // 0
    int word4;
    int word8;
    char pad12[12];
    int word24;
    void KeepStopping(int stop) { stops = stops && stop; }
    CollisionResponse() : stops(1), word4(0), word8(4), word24(0) {}
};
// What a sphere touched in the last frames.
struct Contacts {
    char pad0[24];
    QuickVector<Region*> regions;   // 24
};
struct ActorContacts {
    char pad0[24];
    QuickVector<CActor*> actors;    // 24
};
template <class T, int N> struct FixedVector : QuickVector<T> {
    T buffer[N];
    FixedVector() {
        first = buffer;
        last = first;
        limit = first + N;
    }
};
struct Counter { char pad0[24]; int count; };
struct RegionList;
struct CMicrophone : CActor { int word612; int word616; };

struct ParticleBase { char pad0[16]; vector3 position; char pad28[424]; };
struct Particle : ParticleBase {
    VIRTUALS8(A) VIRTUALS8(B)
    virtual CActor* Owner();                                                                                  // 17
    vector3 Position() const { return position; }
};
struct DamageInfo {
    float amount;
    int kind;
    CActor* attacker;
    void* particle;
    int word16, word20;
    DamageInfo(float amount, int kind, const CActor* attacker, void* particle) __asm__("__11CDamageInfofiP6CActorP9CParticle");
};

struct AlphaManager {
    int triangles, next;
    void Clear() {
        next = 0;
        triangles = 0;
    }
};
// The switches of the debug menus that the level reads.
struct DebugWatch {
    int enabled;
    char pad4[16];
    int sortTriangles;              // 20
    int blinkTriangles;             // 24
    char pad28[12];
    int renderProps;                // 40
    int changeLimits;               // 44
    float nearLimit, farLimit;      // 48
    int changeFieldOfView;          // 56
    float fieldOfView;              // 60: degrees
};
// The actors to render: with order 0, and the others in their order.
struct RenderLists {
    QuickVector<CActor*>* normal;
    QuickVector<CActor*>* special;
    RenderLists(CLevel* level, CCamera* camera, int inPortal);
    RenderLists() {}
    RenderLists(QuickVector<CActor*>* newNormal, QuickVector<CActor*>* newSpecial) : normal(newNormal), special(newSpecial) {}
};

// The parts of the histories that the level needs (history_types.hpp has them all).
struct HistoryValue { int value, limit; };
struct History {
    CLevelList<HistoryValue> values;
    int table;
    short id;                       // 20
    String file;                    // 24
};
class CHistories {
public:
    CLevelList<History*> histories;
};
struct HistoryEvent {
    unsigned int id;
    int value;
    int initial;
    HistoryEvent(unsigned int newId, int newValue, int isInitial) {
        id = newId;
        value = newValue;
        initial = isInitial;
    }
};

struct ActorInfo {
    char pad0[16];
    const char* name;               // 16
    const char* values;             // 20
    const char* typeName;           // 24
    char pad28[248];
    int geometry;                   // 276
};

struct VideoPlayerBase {
    char pad0[8];
    void (*finished)(void*);        // 8
    void* owner;                    // 12
    char pad16[284];
};
struct VideoPlayer : VideoPlayerBase {
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Render();
    void Notify(void* target, void (*callback)(void*)) {
        finished = callback;
        owner = target;
    }
    void StopNotifying(void* target, void (*callback)(void*)) {
        if (finished == callback && owner == target) {
            finished = 0;
            owner = 0;
        }
    }
};

inline bool operator==(const vector3& a, const vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float SquaredLength(const vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

extern "C" {
vector3 XAxis(1.0f, 0.0f, 0.0f), YAxis(0.0f, 1.0f, 0.0f), ZAxis(0.0f, 0.0f, 1.0f);
vector3 lbl_80303A28(0.0f, 0.0f, 0.0f);
extern const char* CompiledAtiPrefix;            // what a compiled text file begins with
int x_strlen__FPCc(const char*);
unsigned int CompiledAtiPrefixLength = x_strlen__FPCc(CompiledAtiPrefix);   // the length of the text above
extern CActor* s_SharedStaticActorStorage[3000];
extern CActor* s_SharedStaticSpecialActorStorage[1000];
QuickVector<CActor*> SharedStaticActorList(s_SharedStaticActorStorage, 3000);   // the actors that update in this frame
QuickVector<CActor*> SharedStaticSpecialActorList(s_SharedStaticSpecialActorStorage, 1000);
CActor* s_SharedStaticActorStorage[3000];
CActor* s_SharedStaticSpecialActorStorage[1000];
extern AlphaManager* g_pAlphaManager;
extern DebugWatch Rendering__13DebugSettings;
extern Counter ActorCollisionTestsToActor__18DebugEventCounters, ActorQuickCollisionTestsToActor__18DebugEventCounters, ActorRegionTests__18DebugEventCounters;    // of the debug statistics
extern int UpdatingActors_3503;                    // set while the actors update
extern CLevel* LevelThatLastInstalledHandlerForEndOfVideoStream;                 // the level that waits for the end of a video
extern VideoPlayer* g_pStreamingVideoManager;
extern char lbl_80309C00;                   // the debug object
extern MaterialManager* _g_pMaterialManager;
extern FogManager* _g_pFogManager;
extern void (*_STDIO_Synchronize)();              // waits for the asynchronous loads

int abs(int);
extern PostProcessing* _s_pPostProcessing__15CPostProcessing;
extern LoadScreen* lbl_802A629C;
extern char lbl_80309C16;
extern int (*_STDIO_ResolveFile)(const char** name, int* size, int* offset);
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_FileLength)(void*);
extern void (*_STDIO_Close)(void*);

char* x_strcpy__FPcPCc(char*, const char*);
char* x_strcat__FPcPCc(char*, const char*);
char* x_strrchr__FPCci(const char*, int);
int x_memcmp__FPCvT0i(const void*, const void*, int);
void* x_memset__FPvii(void*, int, int);
void x_memcpy_pointer(void*, const void*, int);
int x_printf__FPCce(const char*, ...);
int x_sprintf__FPcPCce(char*, const char*, ...);
void Fatal__FPCce(const char*, ...);
double x_GetTime__Fv();
float x_ModAngle__Ff(float);
void ENG_WaitForGraphicsSynch();
void AAA_AudioDriverTick();
String* __as__Q25x_std6stringFPCc(String*, const char*);
int ReportSeriousError__5CGameFPCce(Game*, const char*, ...);
void SetFlags__4CFogFUi(CFog*, unsigned int);
int HashedId__6CLevelFPCc(const char*);
ActorInfo* LoadActorTypes__6CLevelFPCc(CLevel*, const char*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void AddPhysics__6CActorFv(CActor*);
void SetMass__13CBasicPhysicsFf(void*, float);
void ClearCrossPortalActors__14CPortalManagerFv(CPortalManager*);
int CActorTypeList_BytesReadFromAtrFiles(ActorTypeList*);
int BytesSavedFromAtrFiles__14CActorTypeListCFv(ActorTypeList*);            // CActorTypeList::BytesSaved
void KillAll__15CParticleSystemFv(void*);
void KillAll__13CSwooshSystemFv(void*);
void SetCollisionGridPlacement__6CActorFv(CActor*);
void SetUpdateGridPlacement__6CActorFv(CActor*);
void SetRenderGridPlacement__6CActorFv(CActor*);
Path* CreateByParsing__5CPathFR15CTextFileParser(Parser&);
CNavData* CreateByParsing__8CNavDataFR15CTextFileParser(Parser&);
void push_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCP5CPath(void* paths, Path* const&);    // push_back
CProp* CreateProp__6CLevelCFPCc(const CLevel*, const char*);
void AddLinks__6CActorFv(CActor*);
void ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType(Links*, Parser&, int);
void SetScale__6CActorFRC7vector3(CActor*, const vector3&);
int AddFragment__6CLevelFP6CActorPCcPCci(CLevel*, CActor*, const char* nickName, const char* name, int active);
void SetCurrentFragmentNumber__6CLevelFi(CLevel*, int);              // CLevel::SetCurrentFragmentNumber
void reserveProps(CLevelList<CProp*>*, unsigned int);
void push_backProp(CLevelList<CProp*>*, CProp* const&);
void AddActor__10CActorTreeFP6CActor(CActorTree*, CActor*);
void AddLight__13CLightManagerFP6CLight(void*, CActor*);
void Add__14CPortalManagerFP7CPortal(CPortalManager*, CActor*);
void AttachChild__6CActorFP6CActor(CActor*, CActor*);
void AttachAdministrativeChild__6CActorFP6CActor(CActor*, CActor*);

void Print__7CDebugIFiPCce(void*, int, const char*, ...);
String* __ct__Q25x_std6stringFPCc(String*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String*);
char* GetDataFileName__5CGameCFPCcPc(Game*, const char*, char*);
char* DataFileName__5CGameCFPCc(Game*, const char*);
ActorInfo* FindType__14CActorTypeListCFPCc(ActorTypeList*, const char*);
inline ActorType* FindType(ActorTypeList* types, const char* name) { return reinterpret_cast<ActorType*>(FindType__14CActorTypeListCFPCc(types, name)); }
ActorInfo* AddTypeInfoFromFile__14CActorTypeListFPCc(ActorTypeList*, const char*);
void AddReference__14CActorTypeInfoCFPC6CLevel(ActorInfo*, const CLevel*);
void SetupActor__14CActorTypeInfoCFP6CActor(ActorInfo*, CActor*);
CActor* CreateActor__6CLevelCFPCcPCcPCc(const CLevel*, const char* type, const char* name, const char* values);
void ReduceMemory__6CActorFv(CActor*);

void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(CLevelList<CActor*>*, int);
void reserve__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUi(CLevelList<CActor*>*, unsigned int);                       // reserve
void resize__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUiQ26CLevel10CActorInfo(CLevelList<CActor*>*, unsigned int, ActorSlot);             // resize
void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(CLevelList<CActor*>*);                                     // clear
void erase__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FPP6CActor(CLevelList<CActor*>*, CActor**);                           // erase
void insert__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FPP6CActorRCP6CActor(CLevelList<CActor*>*, CActor**, CActor* const&);           // insert
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(CLevelList<CActor*>*, CActor* const&);
void swapActors(CLevelList<CActor*>&, CLevelList<CActor*>&);
const unsigned int& max_i___5x_stdFRCiRCi(const unsigned int&, const unsigned int&);      // max
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void fill_Pf_f___5x_stdFPfPfRCf(float* first, float* last, const float& value);        // fill
void popActorMaker(CLevelList<ActorMaker>*);
void eraseCamera(CLevelList<CCamera*>*, CCamera**);
void eraseMicrophone(CLevelList<CMicrophone*>*, CMicrophone**);
CActor** findActor(CActor** first, CActor** last, CActor* const&);
CCamera** findCamera(CCamera** first, CCamera** last, CActor* const&);
CMicrophone** findMicrophone(CMicrophone** first, CMicrophone** last, CActor* const&);
void erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FPQ26CLevel9CTaskInfo(CLevelList<CExpensiveTask>*, CExpensiveTask*);               // erase

void AddActorNames__10CActorTreeFP6CActor(CActorTree*, CActor*);
void RemoveActorNames__10CActorTreeFP6CActor(CActorTree*, CActor*);
void RemoveActor__10CActorTreeFP6CActor(CActorTree*, CActor*);
void DetachChild__6CActorFP6CActor(CActor*, CActor*);
void RemoveLight__13CLightManagerFP6CLight(void*, CActor*);
int LastJoystickId__6CActorCFv(const CActor*);             // the number of the player's controller
void DeleteSounds__6CActorFv(CActor*);
void UpdateHideTime__6CActorFf(CActor*, float seconds);   // CActor::UpdateDelay

int FindFileName__18CPerformanceGroupsCFPCc(CPerformanceGroups*, const char*);   // CPerformanceGroups::FindFileName
int PlayGroup__18CPerformanceGroupsFiR6CLevel(CPerformanceGroups*, int, CLevel*);   // CPerformanceGroups::Play
void LoadIndex__18CPerformanceGroupsFPCc(CPerformanceGroups*, const char*);
void SetPreviousLevelName__5CGameFPCc(Game*, const char*);
CLevel* FindLevelById__5CGameFi(Game*, int id);          // CGame::FindLevel
void CGame_MoveLevelToStandby(Game*, CLevel*);
void SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(CSounds*, int);             // CSounds::SuppressSound
void CSounds_UnSuppressSound(CSounds*);
void Apply__4CFogCFv(const CFog*);
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char);
void Setup__13CActorGridSetFP6CLevelffPCc(CActorGrids*, CLevel*, const char* name, float, float);
void ListUpdatingActors__17CActorUpdateGridsCFR22CQuickVector_P6CActor_RC7vector3(CActorGrids*, QuickVector<CActor*>*, const vector3&);
void Update__15CLevelFragmentsFv(CLevelFragments*);
void CParticleContainer_Update(CParticleContainer*);
void CParticleContainer_Render(CParticleContainer*, int);
void RumblePlay__13CInputManagerFiiff(int, int, float, float);   // CInputManager::RumblePlay
void PreRender__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);
void PostPreRender__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);
void PostRender__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);
void PostPostRender__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);
void Apply__9CLightingCFR6CLevel(void*, CLevel*);

void AddMinutes__13CGeneralClockFi(CGeneralClock*, int minutes);       // CGeneralClock::AddMinutes
int AddSeconds__13CGeneralClockFf(CGeneralClock*, float seconds);      // CGeneralClock::AddSeconds
void SetSeconds__13CGeneralClockFf(CGeneralClock*, float seconds);     // CGeneralClock::SetSeconds

// CLevel.cpp, back part
int CameraCount__6CLevelCFv(const CLevel*);              // CLevel::CameraCount
CCamera* Camera__6CLevelCFi(const CLevel*, int);
void CLevel_AddCamera(CLevel*, CCamera*);
int MicrophoneCount__6CLevelCFv(const CLevel*);
void RemoveChildren__6CLevelFP6CActor(CLevel*, CActor*);
CActor* SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor* parent);
void CLevel_UpdateIncrementalLoad(CLevel*);
void DoNotUpdateActor__6CLevelFR6CActor(CLevel*, CActor*);          // CLevel::DoNotUpdateActor
void UpdateSounds__6CLevelFf(CLevel*, float);            // CLevel::UpdateSounds
void UpdateNavigationData__6CLevelFf(CLevel*, float);            // CLevel::UpdateNavigationData
void UpdateFog__6CLevelFf(CLevel*, float);            // CLevel::UpdateFog
void UpdatePerformanceGroups__6CLevelFf(CLevel*, float);            // CLevel::UpdatePerformanceGroups
void UpdateClock__6CLevelFf(CLevel*, float);            // CLevel::UpdateClock
void CleanUp__6CLevelFv(CLevel*);                   // CLevel::CleanUp
void CLevel_BeginDeferredRender(CLevel*);
void EndDeferredRender__6CLevelFv(CLevel*);                   // CLevel::EndDeferredRender
void TurnOnFog__6CLevelFv(CLevel*);                   // CLevel::TurnOnFog
void TurnOffFog__6CLevelFv(CLevel*);                   // CLevel::TurnOffFog
void RenderFogPostEffect__6CLevelFP7CCamera(CLevel*, CCamera*);          // CLevel::RenderFogPostEffect
void RenderDebugInfo__6CLevelFP7CCamera(CLevel*, CCamera*);          // CLevel::RenderDebugInfo
void RenderPortals__6CLevelFP7CCamera(CLevel*, CCamera*);          // CLevel::RenderPortals
void RenderParticlesIfAppropriate__6CLevelFP7CCamera(CLevel*, CCamera*);          // CLevel::RenderParticlesIfAppropriate
void CLevel_SetupPostRenderSpecialEffects(CLevel*, CCamera*);
void CLevel_FinishPostRenderSpecialEffects(CLevel*);
void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(CLevel*);
void EndRender__6CLevelFP7CCamera(CLevel*, CCamera*);          // CLevel::EndRender
int RenderProps__6CLevelFP7CCamera(CLevel*, CCamera*);           // CLevel::RenderProps
void DoNotRenderActor__6CLevelFR6CActor(CLevel*, CActor*);
int RenderInPortalFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>&);
int RenderInPortalActors__6CLevelFR22CQuickVector_P6CActor_(CLevel*, const QuickVector<CActor*>&);
int RenderInPortalLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>&);
void StartNewDeferredRenderPhase__6CLevelFRi(CLevel*, int& pending);
int CLevel_GetCurrentCameraMatrix(const CLevel*, Matrix4&);
void CAlphaManager_SetBlinkingStatus(AlphaManager*, int);
void Render__13CAlphaManagerFRC7matrix4(AlphaManager*, const Matrix4&);
void PreRenderEnd__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);
void CMaterialManager_DeferredPreRender(MaterialManager*);
void CVisibility_DrawPVSStats(CVisibility*);
void ENG_SetActiveView__FRC4view(const View*);
void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(CActorGrids*, QuickVector<CActor*>&, const Box&, int kinds);
void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(CActorGrids*, QuickVector<Region*>*, const vector3&, int kinds);
void ListNearPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(CActorGrids*, QuickVector<CActor*>* normal, QuickVector<CActor*>* special, const vector3&);
void ListFarPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(CActorGrids*, QuickVector<CActor*>* normal, QuickVector<CActor*>* special, const vector3&);
void ListOverlayActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_(CActorGrids*, QuickVector<CActor*>*);
int ContainsPoint__7CRegionCFRC7vector3(const Region*, const vector3&);
int Has__20CActorList_7CRegion_FPC7CRegion(RegionList*, Region*);
void Add__20CActorList_7CRegion_FP7CRegion(RegionList*, Region*);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(CActor*, Collision*, const vector3&, const vector3&, float);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(CActor*, Collision*, const vector3&, const vector3&, float, int);
void Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(Box*, const Sphere&, const vector3& motion);
int FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(const CActor&, Collision&, const CActor& other, const vector3& motion);
int FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3(const CActor&, Collision&, int part, int ghost, int solid, const CActor& other,
                                                                          const vector3& motion);
void SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(Collision*, const CActor*, const CActor*, const vector3&, const vector3&);
void Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(Box*, const vector3&, float, const vector3&);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, Matrix4&);
CCamera* __ct__7CCameraFv(void*);                 // CMenuCamera::CMenuCamera
void SetLookAtPoint__7CCameraFRC7vector3RC7vector3(CCamera*, const vector3& eye, const vector3& target);
float x_atan__Ff(float);
int CGame_ScreenWidth(Game*);
int CGame_ScreenHeight(Game*);
CMicrophone* __ct__11CMicrophoneFPCcPCcPCc(void*, const char*, const char*, const char*);
void clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(CLevelList<CMicrophone*>*);     // clear
void push_back__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCP11CMicrophone(CLevelList<CMicrophone*>*, CMicrophone* const&);     // push_back
CMicrophone** find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(CMicrophone** first, CMicrophone** last, CMicrophone* const&);    // find
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void SetRotations__6CActorFRC7radian3(CActor*, const Angles&);
void TriggerLinks__6CLevelFsP6CActorPCv(CLevel*, short link, CActor* sender, const void* data);     // CLevel::TriggerLinks
int PlayerCount__6CLevelCFv(const CLevel*);
CActor* Player__6CLevelCFi(const CLevel*, int);
void SetDeity__6CLevelFP6CDeity(CLevel*, CDeity*);
void CLevel_SetRendered(CLevel*, int);
void CLevel_SetWasJustMovedOffStandby(CLevel*, int);
void CGame_StartThreadedLevelLoad(CLevel*, float);   // the symbol has another name; it loads the next part of the level

// This part
int CLevel_GetPreCacheFileName(const CLevel*, char*);
void LoadPreCacheFiles__6CLevelFv(CLevel*);
void LoadVisibilityInfo__6CLevelFPCc(CLevel*, const char*);
CActor* CreateActor__6CLevelCFPCcPCc(const CLevel*, const char* type, const char* name);
void AddActorInstancesFromType__6CLevelFPCcPC6CActor(CLevel*, const char*, const CActor* parent);
void AddActorInstances__6CLevelFPCcPC6CActor(CLevel*, const char*, const CActor* parent);
void ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(CLevel*, Parser&, const char* parentName, const CActor* origin);
void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(CLevel*, CActor&, CActor&, Collision&, CollisionResponse&);
struct LevelObject;
void Reset__6CLevelFv(LevelObject*);
void DoSetup__6CLevelFv(CLevel*);
void SetupWorldCollisionOctree__6CLevelFv(CLevel*);
void CLevel_SetupActor(CLevel*, CActor*);
void CLevel_SetupProps(CLevel*);
void AddChildren__6CLevelFP6CActor(CLevel*, CActor*);
int FindUpdateReferencePoint(const CLevel*, vector3&);
void SetupActors__6CLevelFv(CLevel*);
void DoCleanUpAndInitialUpdateManagement__6CLevelFv(CLevel*);
int FindUpdateReferencePoint__6CLevelCFR7vector3(const CLevel*, vector3&);
void ListAllUpdatingActors__6CLevelCFR22CQuickVector_P6CActor_(const CLevel*, QuickVector<CActor*>&);
void ListUpdatingActors__6CLevelCFv(CLevel*, const float* times);
void UpdateLastActors__6CLevelFPf(CLevel*, const float* times);
void UpdateRegularActors__6CLevelFPfRC22CQuickVector_P6CActor_(CLevel*, const float* times, const QuickVector<CActor*>& actors);
void UpdateFirstActors__6CLevelFPf(CLevel*, const float* times);
void RenderActorsAndProps__6CLevelFP7CCamera(CLevel*, CCamera*);
void CLevel_RenderAlphaTriangles(CLevel*);
void BeginRender__6CLevelFP7CCamera(CLevel*, CCamera*);
void TriggerHistoryEvents__6CLevelFPCv(CLevel*, const void* event);
void TriggerAllHistoryEvents__6CLevelFv(CLevel*);
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(CLevel*, const ClockTime*);
void UpdateExpensiveTasks__6CLevelFf(CLevel*, float);
CCamera* AddMenuCamera__6CLevelFv(CLevel*);
CMicrophone* AddMenuMicrophone__6CLevelFv(CLevel*);
int FindRenderReferencePoint__6CLevelCFR7vector3P7CCamera(const CLevel*, vector3&, const CCamera*);
void ListAllRenderingActors__6CLevelCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_(const CLevel*, QuickVector<CActor*>& normal, QuickVector<CActor*>& special);
int RenderFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>&);
int RenderActors__6CLevelFR22CQuickVector_P6CActor_(CLevel*, const QuickVector<CActor*>&);
int RenderFirstActorsWithoutFog__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>&);
int RenderLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>&);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel*, QuickVector<CActor*>&, const Box&, int kinds);
}

// The bodies of two functions of the back part, which retail expands here.
inline void SpawnNow(CLevel* level, CActor* actor, CActor* parent) {
    if (actor) {
        AddActor__6CLevelFP6CActorP6CActor(level, actor, parent);
        actor->Initialize();
        if (!actor->Has(1024))
            actor->Start();
    }
}
inline void SendToAll(CLevel* level, int event, const void* sender, const void* data) {
    for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(event, sender, data);
}
inline bool IsUpdating(const CActor* actor) { return !HasPublicSettings__6CActorCFUi(actor, 16384) && actor->active; }

inline bool IsFinished(int orphan, const SimpleTask* task) { return orphan || task->done; }

inline bool FileExists(const char* fileName) {
    const char* name = fileName;
    int size = -1;
    int offset = 0;
    if (!_STDIO_ResolveFile(&name, &size, &offset)) {
        void* file = _STDIO_Open(fileName, "rb");
        if (file) {
            size = _STDIO_FileLength(file);
            _STDIO_Close(file);
        }
    }
    bool exists = true;
    if (!(size > 0))
        exists = false;
    return exists;
}

// A compiled text file begins with the text at CompiledAtiPrefix.
inline int IsCompiled(const char* data, int length) {
    return length >= (int)CompiledAtiPrefixLength && !x_memcmp__FPCvT0i(data, CompiledAtiPrefix, CompiledAtiPrefixLength);
}

inline void SetMass(CActor* actor, float mass) {
    if (!actor->attachment)
        AddPhysics__6CActorFv(actor);
    SetMass__13CBasicPhysicsFf(actor->attachment, mass);
}

inline void AddInstances(CLevel* level, const ActorType* type, const CActor* parent) {
    for (int i = 0; i < type->files.Size(); ++i) {
        AddActorInstances__6CLevelFPCcPC6CActor(level, *type->files[i], parent);
        if (level->m_loadState == 10)
            return;
    }
}

inline void SetFogFlags(CFog* fog, int flags) {
    SetFlags__4CFogFUi(fog, flags);
    Apply__4CFogCFv(fog);
}

inline void AddPath(CLevel* level, Path* path) { push_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCP5CPath(level->m_paths, path); }

inline void RemoveFrom(CLevelList<CActor*>& actors, CActor* const& actor) {
    CActor** found = findActor(actors.first, actors.last, actor);
    if (found != actors.last)
        erase__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FPP6CActor(&actors, found);
}

inline bool UpdatesBefore(CActor* const& a, CActor* const& b) { return a->updateOrder < b->updateOrder; }

inline bool UpdatesEarly(const CActor* actor) { return actor->updateOrder < 0; }

// Keeps the list in the order of updateOrder.
inline void InsertByOrder(CLevelList<CActor*>& actors, CActor* actor) {
    if (actor->active) {
        int inserted = 0;
        for (CActor** it = actors.first; !inserted && it != actors.last; ++it) {
            if (UpdatesBefore(actor, *it)) {
                inserted = 1;
                insert__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FPP6CActorRCP6CActor(&actors, it, actor);
            }
        }
        if (!inserted)
            push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&actors, actor);
    }
}

inline void Append(CLevelList<CActor*>& actors, CActor* actor) {
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&actors, actor);
}

inline void AddUpdating(CLevelList<CActor*>& actors, CActor* actor) {
    actor->SetUpdateIndex(actors.Size());
    Append(actors, actor);
}

// Retail tests a copy of the index here. INFERRED: the function and its name.
inline void EndUpdating(CLevel* level, CActor* actor, int updateIndex) {
    int index = updateIndex;
    if (index) {
        actor->SetUpdateIndex(0);
        level->m_updatedActors[index] = 0;
    }
}

inline void UpdateActor(CLevel* level, CActor* actor, float seconds) {
    if (actor->level == level) {
        int index = actor->updateIndex;
        int starts = actor->Has(0x200000) && !index;
        EndUpdating(level, actor, index);
        vector3 before = actor->position;
        actor->motion = actor->attachment ? actor->attachment->motion : m_ZeroVector__6CActor;
        actor->Update(seconds);
        actor->lastPosition = before;
        if (starts)
            actor->SetUpdating(1);
        if (actor->Has(0x200000))
            AddUpdating(level->m_updatingActors, actor);
    }
}

inline void UpdateSortedActors(CLevel* level, CLevelList<CActor*>& actors, const float* times) {
    if (!actors.IsEmpty()) {
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            if (actor->DelayTime() > 0.0f)
                UpdateHideTime__6CActorFf(actor, times[actor->timeKind]);
            else if (IsUpdating(actor))
                UpdateActor(level, actor, times[actor->timeKind]);
        }
        clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&actors);
    }
}

inline CCamera* CameraAt(const CLevel* level, int index) {
    return index >= 0 && index < level->m_cameras.Size() ? level->m_cameras[index] : 0;
}
inline bool HasCamera(const CLevel* level) { return CameraCount__6CLevelCFv(level) > 0; }

inline void SetActorId(CLevel* level, CActor* actor) {
    unsigned int id = actor->id;
    if (id) {
        CLevelList<CActor*>& actors = level->m_actorsByNumber;
        if (id >= actors.Reserved())
            reserve__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUi(&actors, max_i___5x_stdFRCiRCi(id + 1, 1000));
        if (id >= actors.Count())
            resize__Q25x_std72vector_Q26CLevel10CActorInfo_Q25x_std32allocator_Q26CLevel10CActorInfo__FUiQ26CLevel10CActorInfo(&actors, id + 1, ActorSlot());
        actors[id] = actor;
    }
}

// Retail tests a copy of the index here. INFERRED: the function and its name.
inline void EndRendering(CLevel* level, CActor* actor, int renderIndex) {
    int index = renderIndex;
    if (index) {
        actor->SetRenderIndex(0);
        level->m_renderedActors[index] = 0;
    }
}

inline void RenderActor(CLevel* level, CActor* actor) {
    if (actor->level == level) {
        int index = actor->renderIndex;
        int starts = actor->Has(0x400000) && !index;
        EndRendering(level, actor, index);
        actor->Render();
        if (starts)
            actor->SetRendering(1);
        if (actor->Has(0x400000)) {
            actor->SetRenderIndex(level->m_renderingActors.Size());
            Append(level->m_renderingActors, actor);
        }
    }
}

inline int IsPortalPass(const CCamera* camera) { return camera ? camera->portalPass : 0; }
inline RenderLists Collect(CLevel* level, CCamera* camera, int inPortal) {
    SharedStaticActorList.Clear();
    SharedStaticSpecialActorList.Clear();
    vector3 point;
    if (Exists(level->m_renderGrids) && level->m_renderGrids->cells.Size() > 0 && FindRenderReferencePoint__6CLevelCFR7vector3P7CCamera(level, point, camera)) {
        if (inPortal)
            ListFarPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(level->m_renderGrids, &SharedStaticActorList, &SharedStaticSpecialActorList, point);
        else
            ListNearPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(level->m_renderGrids, &SharedStaticActorList, &SharedStaticSpecialActorList, point);
    } else if (!level->m_properties.m_flags) {
        ListAllRenderingActors__6CLevelCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_(level, SharedStaticActorList, SharedStaticSpecialActorList);
    }
    return RenderLists(&SharedStaticActorList, &SharedStaticSpecialActorList);
}

inline CActor* PlayerAt(const CLevel* level, int index) {
    CActor* player = 0;
    if (index >= 0 && index < level->m_players.Size())
        player = level->m_players[index];
    return player;
}
inline void AddPlayers(const CLevel* level, QuickVector<CActor*>& actors, const Box& box) {
    for (int i = 0; i < level->m_players.Size(); ++i) {
        CActor* player = PlayerAt(level, i);
        if (player->IsSolid() && box.Touches(player->Bounds()))
            actors.Add(player);
    }
}
inline void AddMicrophone(CLevelList<CMicrophone*>& microphones, CMicrophone* microphone) {
    if (microphone) {
        if (find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(microphones.first, microphones.last, microphone) == microphones.last)
            push_back__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCP11CMicrophone(&microphones, microphone);
    }
}

struct CameraReverseIterator {
    CCamera** position;
    CameraReverseIterator() : position(0) {}
    CameraReverseIterator(CCamera** newPosition) : position(newPosition) {}
    CCamera* operator*() const { return *(position - 1); }
    CameraReverseIterator& operator++() {
        --position;
        return *this;
    }
    bool operator!=(CCamera** other) const {
        bool different = true;
        if (position == other)
            different = false;
        return different;
    }
};

extern "C" {
}

// The level as its constructor, its destructor and the reset see it: LevelBase with members that own what they point to.
// The members of these helper classes are out of line in other units; their names come from tools/sym_fixups.json.
template <class T> struct OwnPointer {
    T* pointer;
    OwnPointer() : pointer(0) {}
    ~OwnPointer() { delete pointer; }
    void reset(T* newPointer) {
        delete pointer;
        pointer = newPointer;
    }
};
template <class T> struct List : CLevelList<T> {
    List(const Allocator& allocator = Allocator());
    ~List();
    void clear();
    void pop_back();
};
struct GridBase { int words[5]; GridBase(); };
struct Grid : GridBase { Grid() {} ~Grid(); };
struct RenderingGrid : Grid { int word20; RenderingGrid(CLevel* level); };
struct PropTreeObject { int words[2]; PropTreeObject(); ~PropTreeObject(); };
struct ActorTreeObject { int words[5]; ActorTreeObject(); ~ActorTreeObject(); };
struct Paths { int words[4]; Paths(); ~Paths(); };
struct PerformanceObject { int words[16]; PerformanceObject(); ~PerformanceObject(); };
struct ClockObject { int words[8]; ClockObject(float rate, int secondsPerMinute, int minutesPerHour, int hoursPerDay); };
struct ClockEvents { int words[11]; ClockEvents(); ~ClockEvents(); };
struct LightObject { int words[20]; LightObject(CLevel* level); ~LightObject(); };
struct PortalObject { int words[6]; PortalObject(CLevel* level); ~PortalObject(); };
struct NavigationMap { int words[9]; NavigationMap(); ~NavigationMap(); };
struct SoundObject { int word0; ~SoundObject(); };
struct FragmentObject { int words[4]; FragmentObject(); ~FragmentObject(); };
struct PostEffectObject { int words[4]; PostEffectObject(); ~PostEffectObject(); };

// CLevel as its constructor and destructor see it: the managers belong to it. The shared class has them as plain pointers.
struct LevelObject {
    float m_timeWarp, m_timeWarpDuration, m_timeWarpRamp;     // 0
    List<ActorMaker> m_actorMakers;                       // 12
    OwnPointer<Grid> m_collisionGrids;                     // 28
    OwnPointer<Grid> m_updateGrids;                        // 32
    OwnPointer<Grid> m_renderGrids;                        // 36
    OwnPointer<PropTreeObject> m_propTree;                // 40
    String m_name;                                    // 44
    int m_id;                                         // 48
    LevelSettings m_properties;                             // 52
    String unknown168;
    OwnPointer<ActorTreeObject> m_actors;                 // 172
    List<CProp*> m_props;                                  // 176
    List<ActorSlot> m_actorsByNumber;                         // 192
    OwnPointer<Paths> m_paths;                            // 208
    List<CCamera*> m_cameras;                              // 212
    List<CMicrophone*> m_microphones;                      // 228
    List<CActor*> m_endingActors;                         // 244
    OwnPointer<CNavData> m_navData;                  // 260
    List<CActor*> m_firstActors;                          // 264
    List<CActor*> m_lastActors;                           // 280
    List<CActor*> m_updatedActors;                        // 296
    List<CActor*> m_updatingActors;                       // 312
    List<CActor*> m_renderedActors;                       // 328
    List<CActor*> m_renderingActors;                      // 344
    int unknown360;
    CCamera* m_renderCamera;                              // 364
    CCamera* m_lastRenderCamera;                               // 368
    int unknown372;
    List<CActor*> m_players;                              // 376
    int m_frame;                                    // 392
    float m_time;                                    // 396
    float m_updateTime;                                   // 400
    OwnPointer<PerformanceObject> m_performances;         // 404
    CActor* m_worldActor;                                  // 408
    CCollisionOctree* m_worldOctree;                                // 412
    CDeity* m_deity;                                       // 416
    OwnPointer<ClockObject> m_clock;                      // 420
    OwnPointer<ClockEvents> clockEvents;                // 424
    float m_clockRate;                                    // 428
    float m_opacity;
    int m_collision;
    int m_collisionTest;                                  // 440
    CActor* m_screenProxy;                                // 444
    List<CLevel*> m_childLevels;                           // 448
    OwnPointer<LightObject> m_lightManager;                     // 464
    OwnPointer<PortalObject> m_portalManager;                   // 468
    OwnPointer<NavigationMap> navigationMap;            // 472
    OwnPointer<CVisibility> m_visibility;                  // 476
    OwnPointer<SoundObject> m_sounds;                     // 480
    OwnPointer<FragmentObject> m_fragments;               // 484
    OwnPointer<CPreCacheManager> m_preCache;               // 488
    OwnPointer<CParticleContainer> m_particles;               // 492
    OwnPointer<PostEffectObject> m_postEffects;           // 496
    int m_fragmentNumber;                                 // 500
    CActor* m_fragment;                                   // 504
    ActorPtr m_focus[9];                                  // 508
    ActorPtr m_previousFocus[9];                          // 616
    ActorPtr m_fingeredActors[5];                               // 724
    int m_loadState;                                      // 784
    List<CActor*> m_timedActors;                          // 788
    List<int> m_standbyChildren;                          // 804
    int m_parentId, unknown824;
    List<CExpensiveTask> m_expensiveTasks;                 // 828
    unsigned char m_isUpdated, m_isReloadPending, m_allowsOthersToUpdate, m_isDead, m_isPortalTarget, m_isStandby, m_isStandbyPending, m_isRendered, m_wasJustMovedOffStandby, unknown853, m_wasJustLoaded;
    unsigned char m_hasNoParticles, m_areParticlesEnabled, m_areParticlesInitialized;

    LevelObject(const char* name);
    virtual void SetStandby(int standby);
    virtual ~LevelObject();
};
extern "C" {
void fill_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(ActorPtr* first, ActorPtr* last, CActor* const& value);    // x_std::fill
}
template <int N> inline void Fill(ActorPtr (&links)[N], CActor* value) { fill_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(links, links + N, value); }
extern "C" {
void CleanUp__Q26CLevel9CTaskInfoFv(CExpensiveTask*);                                           // CExpensiveTask::Delete
void Initialize__6CLevelFv(CLevel*);
void DeleteProps__6CLevelFv(CLevel*);
void RemoveMemoryUnitCallbacks__20CMemoryUnitLinkEventFP6CLevel(CLevel*);
int CLevel_Flags(CLevel*);
void CLevel_StopPostProcessing(PostProcessing*);
void CleanUp__6CLevelFv(CLevel*);
void CLevel_ForgetInMaterials(void*, CLevel*);
void CLevel_RemoveProp(CProp*, CLevel*);
void HandleEndOfVideoStream__FPv(void* owner);

}
// CLevel::CLevel
LevelObject::LevelObject(const char* name) {
    m_properties.unknown28 = name;
    Initialize__6CLevelFv(reinterpret_cast<CLevel*>(this));
}
extern "C" {

// CLevel::Reset: empties the level and gives it new managers
void Reset__6CLevelFv(LevelObject* level) {
    ENG_WaitForGraphicsSynch();
    lbl_802A629C->V7();

    level->m_id = 0;
    level->m_renderCamera = 0;
    level->m_lastRenderCamera = 0;
    level->unknown372 = 0;
    level->m_frame = 0;
    level->m_time = 0.0f;
    level->m_updateTime = 0.0f;
    level->m_worldActor = 0;
    level->m_worldOctree = 0;
    level->m_deity = 0;
    level->m_collision = 0;
    level->m_timeWarp = 0.0f;
    level->m_timeWarpDuration = 0.0f;
    level->m_timeWarpRamp = 0.0f;
    level->m_clockRate = 1.0f;
    level->m_screenProxy = 0;
    level->m_collisionTest = 0;
    level->m_visibility.reset(0);
    level->m_fragment = 0;
    level->m_fragmentNumber = 0;
    level->m_preCache.reset(0);
    level->m_opacity = 1.0f;

    level->m_isUpdated = 1;
    level->m_isReloadPending = 1;
    level->m_allowsOthersToUpdate = 0;
    level->m_isDead = 0;
    level->m_isPortalTarget = 0;
    level->m_isStandby = 0;
    level->m_isStandbyPending = 0;
    level->m_isRendered = 0;
    level->unknown853 = 0;
    level->m_wasJustMovedOffStandby = 0;
    level->m_wasJustLoaded = 0;
    level->unknown824 = 0;
    while (!level->m_expensiveTasks.IsEmpty()) {
        CleanUp__Q26CLevel9CTaskInfoFv(&level->m_expensiveTasks.Back());
        level->m_expensiveTasks.pop_back();
    }
    level->m_id = 0;
    level->m_properties = LevelSettings();
    level->m_actors.reset(0);
    level->m_collisionGrids.reset(0);
    level->m_updateGrids.reset(0);
    level->m_renderGrids.reset(0);
    level->m_actorsByNumber.clear();
    level->m_cameras.clear();
    level->m_microphones.clear();
    level->m_endingActors.clear();
    level->m_navData.reset(0);
    level->m_firstActors.clear();
    level->m_lastActors.clear();
    level->m_players.clear();
    level->m_childLevels.clear();
    level->m_visibility.reset(0);
    level->m_loadState = 0;
    level->m_updatedActors.clear();
    level->m_updatingActors.clear();
    level->m_renderedActors.clear();
    level->m_renderingActors.clear();
    level->m_paths.reset(0);
    level->m_performances.reset(0);
    level->m_clock.reset(0);
    level->clockEvents.reset(0);
    level->m_lightManager.reset(0);
    level->m_portalManager.reset(0);
    level->navigationMap.reset(0);
    level->m_fragments.reset(0);
    level->m_particles.reset(0);
    level->m_postEffects.reset(0);
    {
        List<CActor*> none;
        swapActors(level->m_timedActors, none);
    }
    DeleteProps__6CLevelFv(reinterpret_cast<CLevel*>(level));
    level->m_propTree.reset(0);
    fill_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(level->m_focus, level->m_focus + 9, 0);
    fill_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(level->m_previousFocus, level->m_previousFocus + 9, 0);
    fill_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(level->m_fingeredActors, level->m_fingeredActors + 5, 0);
    level->unknown360 = 0;
    level->m_performances.reset(new PerformanceObject);
    level->m_lightManager.reset(new LightObject(reinterpret_cast<CLevel*>(level)));
    level->m_portalManager.reset(new PortalObject(reinterpret_cast<CLevel*>(level)));
    level->m_clock.reset(new ClockObject(1.0f, 60, 60, 24));
    level->clockEvents.reset(new ClockEvents);
    level->m_fragments.reset(new FragmentObject);
    level->m_postEffects.reset(new PostEffectObject);
    level->navigationMap.reset(new NavigationMap);
    level->m_paths.reset(new Paths);
    level->m_preCache.reset(0);
    level->m_particles.reset(new CParticleContainer(reinterpret_cast<CLevel*>(level)));
    level->m_collisionGrids.reset(new Grid);
    level->m_updateGrids.reset(new Grid);
    level->m_renderGrids.reset(new RenderingGrid(reinterpret_cast<CLevel*>(level)));
    level->m_propTree.reset(new PropTreeObject);
    level->m_actors.reset(new ActorTreeObject);
}

CLevel* LevelThatLastInstalledHandlerForEndOfVideoStream = 0;                    // the level that waits for the end of a video
const char* CompiledAtiPrefix = "\001ati";       // what a compiled text file begins with
int UpdatingActors_3503 = 0;                       // set while the actors update

// INFERRED: an inline function. Its string comes before those of CLevel_GetPreCacheFileName in .rodata.
inline CActor* CreateLevelActor(const CLevel* level, const ActorInfo* type) { return CreateActor__6CLevelCFPCcPCc(level, "[Level]", type->name); }

}

// Declarations and helpers of the small functions
struct Property { const char* name; int kind; int offset; int count; };
struct TextFileParser;
struct Debug;
struct MaterialGroup;
struct Fragment {
    CActor* actor;
    String name;                    // 4
    String nickName;                // 8
};
struct StringHash { int value; };
// The compiler writes this table behind the constants of the static initializer. The first two words are not read: a function that
// the original linker removed left them.
static const float kNoTime[] = { 1e30f, 0.0f, 0.0f };
extern "C" {
void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(CLevelList<int>*, int);
CSounds* __ct__7CSoundsFv(void*);
void __dt__7CSoundsFv(CSounds*, int);
void CParticleContainer_EnableParticleSystem(CParticleContainer*);
void InitializeParticleSystem__18CParticleContainerFv(CParticleContainer*);               // CParticleContainer::InitializeParticleSystem
void SetLevel__16CRenderOptimizerFP6CLevel(CPropTree*, CLevel*);
void CProp_SetRenderPlacement(CProp*, CLevel*);
void CProp_RemoveRenderPlacement(CProp*, CLevel*);
void popProp(CLevelList<CProp*>*);
void push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(CLevelList<CLevel*>*, CLevel* const&);
CCamera** find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(CCamera**, CCamera**, CCamera* const&);
void push_back__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FRCP7CCamera(CLevelList<CCamera*>*, CCamera* const&);
void clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(CLevelList<CCamera*>*);
void SetTrackingId__6CActorFPCv(CActor*, const void*);
CProp* __ct__5CPropFPC14CActorTypeInfo(void*, const ActorInfo*);
void SetupProp__14CActorTypeInfoCFP5CProp(ActorInfo*, CProp*);
void Update__7CSoundsFP6CLevel(CSounds*, CLevel*);          // CSounds::Update
void Update__4CFogFf(void*);
void Update__18CPerformanceGroupsFf(CPerformanceGroups*, float);    // CPerformanceGroups::Update
int Update__13CGeneralClockFf(CGeneralClock*, float);      // CGeneralClock::Update
void RenderProps__16CRenderOptimizerCFR7CCamera(CPropTree*);
void Push__13CAlphaManagerFv(void*);
void Pop__13CAlphaManagerFv(void*);
void Render__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);        // CPortalManager::Render
void TurnOnAllEffects__12CPostEffectsFv(CPostEffects*);             // CPostEffects::TurnOnAllEffects
void TurnOffAllEffects__12CPostEffectsFv(CPostEffects*);             // CPostEffects::TurnOffAllEffects
void StartRender__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StartRender
void StopRender__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StopRender
void StopRenderAfterOverlays__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StopRenderAfterOverlays
void Display__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::Display
void DisplayAfterOverlays__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::DisplayAfterOverlays
void Clear__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::Clear
void GetViewToWorldMatrix__7CCameraCFR7matrix4(CCamera*, Matrix4&);
Region* FirstFluidRegion__7CRegionFRC23CQuickVector_P7CRegion_(const QuickVector<Region*>&);   // CRegion::FirstFluidRegion
CActor* __ct__12CScreenShakeFfUiUiffffff(void*, float, unsigned int, unsigned int, float, float, float, float, float, float);
CActor* __ct__12CScreenFlashFffffffffPC7CCamera(void*, float, float, float, float, float, float, float, float, const CCamera*);
void ActivateRumble__6CLevelFffffRC7vector3(CLevel*, float, float, float, float, const vector3&);   // CLevel::ActivateRumble
int GetProperty__15CTextFileParserFPvPC9CProperty(TextFileParser*, void*, const Property*);
void StopGroup__18CPerformanceGroupsFi(CPerformanceGroups*, int);          // CPerformanceGroups::StopPlaying
void push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(void*, const CExpensiveTask&);
int FindNumberByNickName__15CLevelFragmentsCFPCc(CLevelFragments*, const char*);
Fragment* Add__15CLevelFragmentsFi(CLevelFragments*, int);
CActor* __ct__6CActorFv_800BA1C4(void*);
void SetActor__14CLevelFragmentFP6CActor(Fragment*, CActor*);
void SetUpdated__14CLevelFragmentFi(Fragment*, int);
void SetRendered__14CLevelFragmentFi(Fragment*, int);
CActor* __rf__17safe_ptrCFv(const ActorPtr*);
void __as__11CStringHashFPCc(StringHash*, const char*);
CActor** find_PUi_Ui___5x_stdFPUiPUiRCUi(CActor** first, CActor** last, CActor* const* value);
void push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(CLevelList<CActor*>*, CActor* const*);
int ResourcesHaveBeenLoaded__6CLevelCFv(const CLevel*);
int FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const CLevel* level, QuickVector<Region*>& regions, const vector3& point, const Contacts* contacts, const Region* except);
}
inline void AddOneCamera(CLevel* level, CCamera* camera) {
    if (camera) {
        CLevelList<CCamera*>& cameras = level->m_cameras;
        if (find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(cameras.first, cameras.last, camera) == cameras.last)
            push_back__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FRCP7CCamera(&cameras, camera);
    }
}
inline void AddOneMicrophone(CLevel* level, CMicrophone* microphone) {
    if (microphone) {
        CLevelList<CMicrophone*>& microphones = level->m_microphones;
        if (find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(microphones.first, microphones.last, microphone) == microphones.last)
            push_back__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCP11CMicrophone(&microphones, microphone);
    }
}
inline Region* FluidRegionAt(const CLevel* level, const vector3& position) {
    Region* buffer[40];
    QuickVector<Region*> regions(buffer, 40);
    Region* region = 0;
    if (FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(level, regions, position, 0, 0) > 0)
        region = FirstFluidRegion__7CRegionFRC23CQuickVector_P7CRegion_(regions);
    return region;
}
inline void SendEvent(const ActorPtr& to, int event, const void* sender, const int& data) {
    __rf__17safe_ptrCFv(&to)->HandleEvent(event, sender, &data);
}
inline void SendFocus(const ActorPtr& to, int focused) { SendEvent(to, 25, 0, focused); }
inline bool HasFinishedLoading(const CLevel* level) {
    bool finished = false;
    if (level->m_loadState == 0 || level->m_loadState == 11)
        finished = true;
    return finished;
}

extern "C" {
// CLevel::GetPreCacheFileName: true if the file exists
int CLevel_GetPreCacheFileName(const CLevel* level, char* preCacheName) {
    char name[256];
    x_strcpy__FPcPCc(name, level->m_name);
    x_strcpy__FPcPCc(name, x_strrchr__FPCci(name, '\\') + 1);
    *x_strrchr__FPCci(name, '.') = 0;
    x_strcpy__FPcPCc(preCacheName, "y:\\data\\precachelists\\autolists\\");
    x_strcat__FPcPCc(preCacheName, name);
    x_strcat__FPcPCc(preCacheName, ".pcl");
    return FileExists(DataFileName__5CGameCFPCc(_g_Game, preCacheName));
}

void LoadPreCacheFiles__6CLevelFv(CLevel* level) {
    if (level->m_loadState != 10 && !level->m_preCache) {
        int flags = level->m_properties.m_fog.m_flags;
        SetFlags__4CFogFUi(&level->m_properties.m_fog, 1);
        Apply__4CFogCFv(&level->m_properties.m_fog);
        int names = 0;
        if (level->m_worldActor)
            names = level->m_worldActor->word508;
        if (!names) {
            ReportSeriousError__5CGameFPCce(_g_Game, "Level seems to be empty - perhaps it needs to be compiled.");
        } else {
            char name[256];
            if (CLevel_GetPreCacheFileName(level, name)) {
                Strings files;
                files.Add(name);
                CPreCacheManager* manager = new CPreCacheManager(level);
                delete level->m_preCache;
                level->m_preCache = manager;
                manager->Load(files);
            } else {
                x_printf__FPCce("No pre-cache file found for %s. That's bad for final (or near-final) builds, except maybe for really small levels\n", level->m_name);
            }
            _STDIO_Synchronize();
        }
        SetFlags__4CFogFUi(&level->m_properties.m_fog, flags);
        Apply__4CFogCFv(&level->m_properties.m_fog);
    }
}

// INFERRED: an inline function. Its strings come before those of Load in .rodata.
inline void ReportAtrBytes() {
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Total game .atr bytes processed: %i\n", CActorTypeList_BytesReadFromAtrFiles(_g_Game->actorTypes));
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Total game .atr bytes saved    : %i\n", BytesSavedFromAtrFiles__14CActorTypeListCFv(_g_Game->actorTypes));
}

void Load__6CLevelFPCc(CLevel* level, const char* name) {
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "----------------------------------- Start level load: %s\n", name ? name : "<unnamed>");
    _s_pPostProcessing__15CPostProcessing->word144 = 1;
    double start = x_GetTime__Fv();
    _g_pMaterialManager->loadingLevel = level;
    lbl_802A629C->V7();
    __as__Q25x_std6stringFPCc(const_cast<String*>(&Text(level->m_name)), name);
    level->m_id = HashedId__6CLevelFPCc(name);
    if (!name) {
        Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Making an empty level\n");
    } else {
        ActorInfo* type = LoadActorTypes__6CLevelFPCc(level, name);
        if (!type) {
            ReportSeriousError__5CGameFPCce(_g_Game, "Level seems to be empty - perhaps it needs to be compiled.");
        } else {
            if (!level->m_worldActor) {
                LoadVisibilityInfo__6CLevelFPCc(level, level->m_name);
                level->m_properties.m_flags = 1;
                level->m_worldActor = CreateLevelActor(level, type);
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(level->m_worldActor, 256);
                AddActor__6CLevelFP6CActorP6CActor(level, level->m_worldActor, 0);
                SetMass(level->m_worldActor, 1e30f);
                level->m_worldActor->damageKinds = 2;
                level->m_worldActor->word540 |= 1;
                level->m_worldActor->state |= 0x2000;
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(level->m_worldActor, 0x80000);
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(level->m_worldActor, 0x1000000);
                AddReference__14CActorTypeInfoCFPC6CLevel(type, level);
            }
            level->InitializeParticleSystem();
            level->EnableParticleSystem();
            LoadPreCacheFiles__6CLevelFv(level);
            AddActorInstancesFromType__6CLevelFPCcPC6CActor(level, type->name, 0);
        }
    }
    if (level->m_loadState != 10) {
        ClearCrossPortalActors__14CPortalManagerFv(level->m_portalManager);
        DoSetup__6CLevelFv(level);
        ReportAtrBytes();
        level->m_loadState = 11;
    }
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "----------------------------------- End level load\n");
    x_printf__FPCce("Level Load Took. %f\n", (float)(x_GetTime__Fv() - start));
}

// CLevel::Reload: empties the level and, if asked, loads its file again; particles and pre-cached files stay
void Reload__6CLevelFv(CLevel* level, int load) {
    ENG_WaitForGraphicsSynch();
    CActor* collision = 0;
    String name(Text(level->m_name));
    CParticleContainer* particles = level->m_particles;
    CPreCacheManager* preCache = level->m_preCache;
    unsigned char flag844 = level->m_isUpdated;
    unsigned char flag845 = level->m_isReloadPending;
    unsigned char flag846 = level->m_allowsOthersToUpdate;
    unsigned char flag847 = level->m_isDead;
    int word824 = level->unknown824;
    level->m_hasNoParticles = 1;
    level->m_preCache = 0;
    level->m_particles = 0;
    if (particles) {
        if (Exists(particles->systems))
            KillAll__15CParticleSystemFv(particles->systems);
        if (Exists(particles->swooshes))
            KillAll__13CSwooshSystemFv(particles->swooshes);
    }
    if (level->m_worldActor) {
        collision = level->m_worldActor;
        level->m_worldActor = 0;
        RemoveActor__6CLevelFP6CActor(level, collision);
    }
    Reset__6CLevelFv(reinterpret_cast<LevelObject*>(level));
    delete level->m_preCache;
    level->m_preCache = preCache;
    delete level->m_particles;
    level->m_particles = particles;
    if (collision) {
        level->m_worldActor = collision;
        AddActor__6CLevelFP6CActorP6CActor(level, collision, 0);
    }
    level->m_isUpdated = flag844;
    level->m_isReloadPending = flag845;
    level->m_allowsOthersToUpdate = flag846;
    level->m_isDead = flag847;
    level->unknown824 = word824;
    for (int i = 0; i < 20; ++i)
        AAA_AudioDriverTick();
    if (load)
        Load__6CLevelFPCc(level, name.data);
    if (collision)
        SetCollisionGridPlacement__6CActorFv(level->m_worldActor);
    level->m_hasNoParticles = 0;
}

void LoadVisibilityInfo__6CLevelFPCc(CLevel* level, const char* name) {
    char path[1024];
    const char* extension = ".pvsx";
    x_memset__FPvii(path, 0, sizeof(path));
    int length;
    for (length = x_strlen__FPCc(name); length >= 0 && name[length] != '.'; --length) {
    }
    x_memcpy_pointer(path, name, length);
    x_memcpy_pointer(path + length, extension, x_strlen__FPCc(extension) + 1);
    String file(DataFileName__5CGameCFPCc(_g_Game, path));
    if (FileExists(file.data)) {
        CVisibility* visibility = new CVisibility(file.data);
        delete level->m_visibility;
        level->m_visibility = visibility;
        if (!visibility->isValid()) {
            delete level->m_visibility;
            level->m_visibility = 0;
        }
    }
}

void AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor(CLevel* level, Parser& parser, const CActor* parent) {
    parser.Next();
    while (!parser.IsAtEnd()) {
        if (parser.Is("Actor")) {
            ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(level, parser, 0, parent);
        } else if (!parser.Is("Level")) {
            if (parser.Is("Fragment")) {
                ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(level, parser, 0, parent);
            } else if (parser.Is("Path")) {
                Path* path = CreateByParsing__5CPathFR15CTextFileParser(parser);
                if (path)
                    AddPath(level, path);
            } else if (parser.Is("NavData")) {
                delete level->m_navData;
                level->m_navData = 0;
                CNavData* navigation = CreateByParsing__8CNavDataFR15CTextFileParser(parser);
                if (navigation) {
                    delete level->m_navData;
                    level->m_navData = navigation;
                }
            } else {
                Print__7CDebugIFiPCce(&lbl_80309C00, 0, "** ERROR ** Invalid token '%s' in .ati file\n", parser.Token());
                parser.Next();
            }
        }
        if (!_g_Game->settings->word28)
            _g_Game->B1();
    }
}

void AddActorInstances__6CLevelFPCcPC6CActor(CLevel* level, const char* name, const CActor* parent) {
    if (name && *name && level->m_loadState != 10) {
        String file(DataFileName__5CGameCFPCc(_g_Game, name));
        PlainParser parser(0);
        if (_g_Game->settings->word28) {
            Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Loading actor instances from file '%s'\n", file.data);
            parser.Load(file.data, 0);
        } else {
            Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Loading actor instances from file '%s'\n", file.data);
            parser.Load(file.data, 0);
        }
        if (Exists(parser.data)) {
            const char* data = parser.RawData();
            int length = parser.RawDataLength();
            if (IsCompiled(data, length)) {
                CompiledParser compiled;
                if (compiled.OpenStream(data + CompiledAtiPrefixLength, length - CompiledAtiPrefixLength))
                    AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor(level, compiled, parent);
                else
                    LogWarning__5CGameFPCce(_g_Game, "Unable to open compiled .ati file: %s", name);
            } else {
                AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor(level, parser, parent);
            }
        } else {
            Fatal__FPCce("Unable to load level actor instances file '%s'", file.data);
        }
    }
}

// CLevel::DoSetup
void DoSetup__6CLevelFv(CLevel* level) {
    if (level->m_deity)
        reinterpret_cast<LevelSettings&>(level->m_properties) = level->m_deity->settings;  // it copies the texts
    level->Setup();
}

// CLevel::Setup
void Setup__6CLevelFv(CLevel* level) {
    LoadIndex__18CPerformanceGroupsFPCc(level->m_performances, level->m_properties.m_performanceIndex);
    Apply__4CFogCFv(&level->m_properties.m_fog);
    SetupActors__6CLevelFv(level);
    if (Exists(level->m_navData))
        level->m_navData->V2(level);
    TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, 0);
    TriggerAllHistoryEvents__6CLevelFv(level);
    if (level->Flags() & 2) {
        if (!Camera__6CLevelCFi(level, 0))
            CLevel_AddCamera(level, AddMenuCamera__6CLevelFv(level));
        if (!MicrophoneCount__6CLevelCFv(level))
            AddMenuMicrophone__6CLevelFv(level);
    }
    if (level->Flags() & 1)
        SetPreviousLevelName__5CGameFPCc(_g_Game, level->m_name);
}

// CLevel::SetupWorldCollisionOctree
void SetupWorldCollisionOctree__6CLevelFv(CLevel* level) {
    if (level->m_worldActor) {
        CollisionFile* file;
        while (!(file = level->m_worldActor->collisionFile))
            _STDIO_Synchronize();
        CollisionNode* node = file->nodes[0];
        if (node && node->kind == 4)
            level->m_worldOctree = node->octree;
        Setup__13CActorGridSetFP6CLevelffPCc(level->m_collisionGrids, level, "Collision grids", 7.0f, 2.0f);
    } else {
        level->m_worldOctree = 0;
        Setup__13CActorGridSetFP6CLevelffPCc(level->m_collisionGrids, 0, "Collision grids", 7.0f, 2.0f);
    }
}

// CLevel::SetupActors
void SetupActors__6CLevelFv(CLevel* level) {
    if (level->m_worldActor) {
        level->m_worldActor->Initialize();
        SetupWorldCollisionOctree__6CLevelFv(level);
    }
    Setup__13CActorGridSetFP6CLevelffPCc(level->m_updateGrids, level, "Update grids", _g_Game->settings->updateDistance * 0.51f, 1.5f);
    Setup__13CActorGridSetFP6CLevelffPCc(level->m_renderGrids, level, "Update grids", _g_Game->settings->renderDistance * 0.51f, 1.5f);
    if (level->m_deity)
        level->m_deity->Initialize();
    DeepIterator it(level->m_actors->First());
    for (; it.HasMore(); ++it) {
        CActor* actor = it.actor;
        CLevel_SetupActor(level, actor);
        if (actor->IsDamagedBy(8))
            actor->Initialize();
    }
    for (it = DeepIterator(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        if (!actor->Has(512))
            actor->Initialize();
        SetUpdateGridPlacement__6CActorFv(actor);
        SetRenderGridPlacement__6CActorFv(actor);
        if (!_g_Game->settings->word28)
            _g_Game->B1();
    }
    if (level->m_deity)
        level->m_deity->Start();
    for (it = DeepIterator(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        if (!actor->Has(1024))
            actor->Start();
    }
    CLevel_SetupProps(level);
}

}
// CLevel::~CLevel
LevelObject::~LevelObject() {
    ENG_WaitForGraphicsSynch();
    RemoveMemoryUnitCallbacks__20CMemoryUnitLinkEventFP6CLevel(reinterpret_cast<CLevel*>(this));
    if (!(CLevel_Flags(reinterpret_cast<CLevel*>(this)) & 2))
        CLevel_StopPostProcessing(_s_pPostProcessing__15CPostProcessing);
    CleanUp__6CLevelFv(reinterpret_cast<CLevel*>(this));
    while (!m_childLevels.IsEmpty()) {
        CLevel* child = m_childLevels.Back();
        m_childLevels.pop_back();
        delete child;
    }
    if (_g_pMaterialManager->ambientVolumes)
        CLevel_ForgetInMaterials(_g_pMaterialManager->ambientVolumes, reinterpret_cast<CLevel*>(this));
    if (LevelThatLastInstalledHandlerForEndOfVideoStream == reinterpret_cast<CLevel*>(this)) {
        if (g_pStreamingVideoManager && g_pStreamingVideoManager->finished == HandleEndOfVideoStream__FPv && g_pStreamingVideoManager->owner == this)
            g_pStreamingVideoManager->Notify(0, 0);
        LevelThatLastInstalledHandlerForEndOfVideoStream = 0;
    }
    while (!m_props.IsEmpty()) {
        CProp* prop = m_props.Back();
        m_props.pop_back();
        CLevel_RemoveProp(prop, reinterpret_cast<CLevel*>(this));
        delete prop;
    }
}
extern "C" {

void ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(CLevel* level, Parser& parser, const char* parentName, const CActor* origin) {
    int depth = parser.Depth();
    int isFragment = parser.Is("Fragment");
    String type(parser.String());
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, type.data, type.data);
    CProp* prop;
    if (!actor)
        prop = CreateProp__6CLevelCFPCc(level, type.data);
    else
        prop = 0;
    if (actor) {
        parser.Next();
        while (!parser.IsAtEnd() && parser.Depth() > depth) {
            if (parser.Is("Actor_Variables")) {
                parser.Next();
            } else if (actor->ParseProperty(parser)) {
                parser.Expect(&lbl_80259E70[0]);
                parser.Next();
            } else if (parser.Is("Actor")) {
                ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(level, parser, actor->name, origin);
            } else if (parser.Is("Link")) {
                AddLinks__6CActorFv(actor);
                ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType(actor->links, parser, 0);
            } else {
                parser.ReportUnknown("Actor property");
                parser.Next();
            }
        }
        ReduceMemory__6CActorFv(actor);
    } else if (prop) {
        parser.Next();
        while (!parser.IsAtEnd() && parser.Depth() > depth) {
            if (prop->ParseProperty(parser)) {
                parser.Expect(&lbl_80259E70[0]);
                parser.Next();
            } else {
                parser.ReportUnknown("Prop property");
                parser.Next();
            }
        }
    } else {
        parser.Next();
        while (!parser.IsAtEnd() && parser.Depth() > depth)
            parser.Next();
    }
    if (actor && origin) {
        {
            vector3 position = origin->WorldPosition(actor->position);
            SetPosition__6CActorFRC7vector3(actor, position);
        }
        {
            vector3 scale = actor->scale;
            const vector3& factor = origin->scale;
            scale.Set(scale.x * factor.x, scale.y * factor.y, scale.z * factor.z);
            SetScale__6CActorFRC7vector3(actor, scale);
        }
        Angles rotations = actor->Rotations();
        rotations.pitch = x_ModAngle__Ff(rotations.pitch + origin->Rotations().pitch);
        rotations.yaw = x_ModAngle__Ff(rotations.yaw + origin->Rotations().yaw);
        rotations.roll = x_ModAngle__Ff(rotations.roll + origin->Rotations().roll);
        SetRotations__6CActorFRC7radian3(actor, rotations);
    }
    int previousFragment = level->m_fragmentNumber;
    FragmentInfo* info = 0;
    if (actor)
        info = actor->fragmentInfo;
    int isNamed;
    if (info)
        isNamed = info->nickName.IsEmpty() ^ 1;
    else
        isNamed = 0;
    if (actor) {
        CActor* parent = parentName ? level->m_actors->FirstActorByName(parentName).actor : 0;
        if (parent)
            AddActor__6CLevelFP6CActorP6CActor(level, actor, parent);
        else
            AddActor__6CLevelFP6CActorP6CActor(level, actor, 0);
    }
    if (isNamed || isFragment) {
        const char* nickName = 0;
        if (isFragment)
            nickName = actor->name;
        else if (info)
            nickName = info->nickName.data;
        SetCurrentFragmentNumber__6CLevelFi(level, AddFragment__6CLevelFP6CActorPCcPCci(level, actor, nickName, info->file, 0));
    }
    ActorType* actorType = FindType(_g_Game->actorTypes, type.data);
    if (actorType)
        AddInstances(level, actorType, actor);
    SetCurrentFragmentNumber__6CLevelFi(level, previousFragment);
    if (prop) {
        if (level->m_props.IsEmpty())
            reserveProps(&level->m_props, 1000);
        push_backProp(&level->m_props, prop);
    }
}

// Small functions that the compiler writes at the end of the file, behind the static initializer.
#pragma implementation
#pragma interface
inline void PrepareForPlayerEntry__6CLevelFi() {}

// CLevel::Flags; retail shares the symbol with a camera getter that has the same code
// Name INFERRED (not recovered): describes what the code does.
inline int Flags__6CLevelCFv(const CLevel* level) { return level->m_properties.m_flags; }

inline void Print__6CLevelCFPCcii() {}

inline vector3* XAxis__6CLevelFv() { return &XAxis; }
inline vector3* YAxis__6CLevelFv() { return &YAxis; }
inline vector3* ZAxis__6CLevelFv() { return &ZAxis; }

inline void Initialize__6CLevelFv(CLevel* level) {
    reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(&level->m_endingActors, 15);
    reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(&level->m_standbyChildren, 10);
    level->m_hasNoParticles = 0;
    level->m_areParticlesEnabled = 0;
    level->m_areParticlesInitialized = 0;
    CSounds* sounds = __ct__7CSoundsFv(__nw__19CGameClassAllocatorUi(24));
    if (level->m_sounds)
        __dt__7CSoundsFv(level->m_sounds, 3);
    level->m_sounds = sounds;
    Reset__6CLevelFv(reinterpret_cast<LevelObject*>(level));
}

inline void AddActorInstancesFromType__6CLevelFPCcPC6CActor(CLevel* level, const char* typeName, const CActor* parent) {
    ActorType* type = FindType(_g_Game->actorTypes, typeName);
    if (type) {
        for (int i = 0; i < type->files.Size(); ++i) {
            AddActorInstances__6CLevelFPCcPC6CActor(level, *type->files[i], parent);
            if (level->m_loadState == 10)
                return;
        }
    }
}

// CLevel::EnableParticleSystem
inline void EnableParticleSystem__6CLevelFv(CLevel* level) {
    if (!level->m_hasNoParticles && !level->m_areParticlesEnabled) {
        CParticleContainer_EnableParticleSystem(level->m_particles);
        level->m_areParticlesEnabled = 1;
    }
}

// CLevel::InitializeParticleSystem
inline void InitializeParticleSystem__6CLevelFv(CLevel* level) {
    if (!level->m_hasNoParticles && !level->m_areParticlesInitialized) {
        InitializeParticleSystem__18CParticleContainerFv(level->m_particles);
        level->m_areParticlesInitialized = 1;
    }
}

inline void CLevel_SetupProps(CLevel* level) {
    CLevelList<CProp*>& props = level->m_props;
    if (props.last > props.first) {
        SetLevel__16CRenderOptimizerFP6CLevel(level->m_propTree, level);
        CProp** end = props.last;
        for (CProp** it = props.first; it != end;) {
            CProp* prop = *it++;
            prop->Setup();
            CProp_SetRenderPlacement(prop, level);
        }
    }
}

inline void CLevel_SetupActor(CLevel*, CActor*) {}

// CLevel::DeleteProps
inline void DeleteProps__6CLevelFv(CLevel* level) {
    while (!level->m_props.IsEmpty()) {
        CProp* prop = level->m_props.Back();
        popProp(&level->m_props);
        CProp_RemoveRenderPlacement(prop, level);
        delete prop;
    }
}

inline int CLevel_GetWorldLimits(const CLevel* level, vector3& low, vector3& high) {
    int found = 0;
    if (level->m_worldOctree) {
        found = 1;
        low = level->m_worldOctree->low;
        high = level->m_worldOctree->high;
    }
    return found;
}

// CLevel::AddChild
inline void AddChild__6CLevelFPCc(CLevel* level, const char* fileName) {
    CLevel* child = _g_Game->CreateLevel(0);
    Load__6CLevelFPCc(child, fileName);
    push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(&level->m_childLevels, child);
}

// CLevel::CameraCount
inline int CameraCount__6CLevelCFv(const CLevel* level) { return level->m_cameras.Size(); }

inline CCamera* Camera__6CLevelCFi(const CLevel* level, int index) {
    return index >= 0 && index < level->m_cameras.Size() ? level->m_cameras[index] : 0;
}

inline void CLevel_AddCamera(CLevel* level, CCamera* camera) { AddOneCamera(level, camera); }

inline int RemoveCamera__6CLevelPv(CLevel* level, CCamera* camera) {
    int removed = 0;
    if (camera) {
        CLevelList<CCamera*>& cameras = level->m_cameras;
        CCamera** found = find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(cameras.first, cameras.last, camera);
        if (found != cameras.last) {
            removed = 1;
            eraseCamera(&cameras, found);
        }
    }
    return removed;
}

// CLevel::SetCamera by its PS2 position; the symbol table has another name
inline void CLevel_SetCamera(CLevel* level, CCamera* camera) {
    clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(&level->m_cameras);
    AddOneCamera(level, camera);
}

inline int MicrophoneCount__6CLevelCFv(const CLevel* level) { return level->m_microphones.Size(); }

inline CMicrophone* Microphone__6CLevelCFi(const CLevel* level, int index) {
    return index >= 0 && index < level->m_microphones.Size() ? level->m_microphones[index] : 0;
}

// CLevel::RemoveMicrophone
// Name INFERRED (not recovered): describes what the code does.
inline int RemoveMicrophone__6CLevelFP11CMicrophone(CLevel* level, CMicrophone* microphone) {
    int removed = 0;
    if (microphone) {
        CLevelList<CMicrophone*>& microphones = level->m_microphones;
        CMicrophone** found = find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(microphones.first, microphones.last, microphone);
        if (found != microphones.last) {
            removed = 1;
            eraseMicrophone(&microphones, found);
        }
    }
    return removed;
}

// CLevel::SetMicrophone
inline void SetMicrophone__6CLevelFP11CMicrophone(CLevel* level, CMicrophone* microphone) {
    clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(&level->m_microphones);
    AddOneMicrophone(level, microphone);
}

inline ActorInfo* LoadActorTypes__6CLevelFPCc(CLevel* level, const char* fileName) {
    if (fileName)
        Print__7CDebugIFiPCce(&lbl_80309C16, 0, "----- Loading actor library from: '%s'\n", fileName);
    return AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, fileName);
}
#pragma interface "level_helpers"

CActor* AddActor__6CLevelFP6CActorP6CActor(CLevel* level, CActor* actor, CActor* parent) {
    CActor* fragment = level->m_fragment;
    actor->level = level;
    if (!parent && !level->m_fragment) {
        if (actor->fragmentNumber) {
            char name[16];
            x_sprintf__FPcPCce(name, "%i", actor->fragmentNumber);
            CActor* loaded = level->m_fragments->Get(AddFragment__6CLevelFP6CActorPCcPCci(level, 0, name, lbl_80259E70, 1));
            fragment = loaded;
        } else {
            AddActor__10CActorTreeFP6CActor(level->m_actors, actor);
        }
    }
    AddActorNames__10CActorTreeFP6CActor(level->m_actors, actor);
    if (actor->HasLinkOfKind(8) || actor->HasLinkOfKind(16))
        push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->m_timedActors, actor);
    if (actor->IsDamagedBy(8))
        push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->m_players, actor);
    if (actor->IsDamagedBy(8192))
        AddLight__13CLightManagerFP6CLight(level->m_lightManager, actor);
    SetActorId(level, actor);
    if (actor->IsDamagedBy(16384))
        Add__14CPortalManagerFP7CPortal(level->m_portalManager, actor);
    if (parent) {
        Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Adding actor '%s' to parent '%s'\n", actor->Name(), parent->Name());
        AttachChild__6CActorFP6CActor(parent, actor);
    } else if (fragment) {
        AttachAdministrativeChild__6CActorFP6CActor(*reinterpret_cast<CActor**>(fragment), actor);
        actor->state |= 128;
    }
    actor->HandleAddition();
    AddChildren__6CLevelFP6CActor(level, actor);
    return actor;
}

extern "C" const char lbl_8025A260[] = "<none>";    // the name of an actor type that has none

void AddChildren__6CLevelFP6CActor(CLevel* level, CActor* parent) {
    for (CActor* child = parent->FirstChild(); child; child = child->next) {
        child->level = level;
        AddActorNames__10CActorTreeFP6CActor(level->m_actors, child);
        SetActorId(level, child);
        AddChildren__6CLevelFP6CActor(level, child);
    }
}

void RemoveActor__6CLevelFP6CActor(CLevel* level, CActor* actor) {
    actor->HandleRemoval();
    if (actor->id)
        level->m_actorsByNumber[actor->id] = 0;
    RemoveChildren__6CLevelFP6CActor(level, actor);
    RemoveActorNames__10CActorTreeFP6CActor(level->m_actors, actor);
    if (actor->parent)
        DetachChild__6CActorFP6CActor(actor->parent, actor);
    if (!actor->owner)
        RemoveActor__10CActorTreeFP6CActor(level->m_actors, actor);
    actor->level = 0;
    if (actor->IsDamagedBy(8))
        RemoveFrom(level->m_players, actor);
    if (actor->IsDamagedBy(4096)) {
        CLevelList<CCamera*>& cameras = level->m_cameras;
        CCamera** found = findCamera(cameras.first, cameras.last, actor);
        if (found != cameras.last)
            eraseCamera(&cameras, found);
    }
    if (actor->IsDamagedBy(2048)) {
        CLevelList<CMicrophone*>& microphones = level->m_microphones;
        CMicrophone** found = findMicrophone(microphones.first, microphones.last, actor);
        if (found != microphones.last)
            eraseMicrophone(&microphones, found);
    }
    if (actor == level->m_deity)
        SetDeity__6CLevelFP6CDeity(level, 0);
    if (actor->IsDamagedBy(8192))
        RemoveLight__13CLightManagerFP6CLight(level->m_lightManager, actor);
    if (actor->updateIndex) {
        int index = actor->updateIndex;
        actor->SetUpdateIndex(0);
        level->m_updatedActors[index] = 0;
    }
    if (actor->renderIndex) {
        int index = actor->renderIndex;
        actor->SetRenderIndex(0);
        level->m_renderedActors[index] = 0;
    }
    RemoveFrom(level->m_timedActors, actor);
    RemoveFrom(level->m_firstActors, actor);
    RemoveFrom(level->m_lastActors, actor);
}

CActor* CreateActor__6CLevelCFPCcPCc(const CLevel* level, const char* type, const char* fileName) {
    char path[260];
    CActor* actor = 0;
    GetDataFileName__5CGameCFPCcPc(_g_Game, fileName, path);
    ActorInfo* info = FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, path);
    if (!info)
        info = AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, path);
    if (!info) {
        actor = CreateActor__6CLevelCFPCcPCcPCc(level, type, path, 0);
    } else if (info->geometry) {
        actor = 0;
    } else if (info) {
        AddReference__14CActorTypeInfoCFPC6CLevel(info, level);
        actor = CreateActor__6CLevelCFPCcPCcPCc(level, type, info->typeName, info->values);
        if (actor)
            SetupActor__14CActorTypeInfoCFP6CActor(info, actor);
    }
    if (actor)
        ReduceMemory__6CActorFv(actor);
    return actor;
}

// CLevel::DoCleanUpAndInitialUpdateManagement
void DoCleanUpAndInitialUpdateManagement__6CLevelFv(CLevel* level) {
    CleanUp__6CLevelFv(level);
    Update__15CLevelFragmentsFv(level->m_fragments);
    if (level->m_wasJustMovedOffStandby) {
        CLevel_SetWasJustMovedOffStandby(level, 0);
        int reason = 256;
        TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &reason);
    }
    while (level->m_actors->count == 0 && !level->m_actorMakers.IsEmpty()) {
        ActorMaker make = level->m_actorMakers.Back();
        popActorMaker(&level->m_actorMakers);
        SpawnNow(level, make(), 0);
    }
}

// CLevel::Update
void Update__6CLevelFf(CLevel* level, float seconds) {
    level->m_opacity = 1.0f;
    SetNonCollidingFaceFlags__15CollisionOctreeUc(0);
    if (level->m_isRendered && !level->m_isStandby) {
        CLevel_SetRendered(level, 0);
        level->Reload(1);
    }
    level->m_updateTime = 0.0f;
    if (level->m_loadState != 0 && level->m_loadState != 11) {
        CGame_StartThreadedLevelLoad(level, seconds);
        return;
    }
    float timeKinds[3];
    float* times = timeKinds;
    DoCleanUpAndInitialUpdateManagement__6CLevelFv(level);
    float realSeconds = seconds;
    float levelSeconds = realSeconds;
    if (level->m_timeWarp != 0.0f) {
        levelSeconds = realSeconds * level->m_timeWarpRamp;
        if (level->m_timeWarp > 0.0f)
            level->m_timeWarp = max__H1Zf_5x_stdRCX01T1_RCX01(level->m_timeWarp - realSeconds, 0.0f);
        times[0] = levelSeconds;
        times[1] = realSeconds * level->m_timeWarpDuration;
        times[2] = realSeconds;
    } else {
        fill_Pf_f___5x_stdFPfPfRCf(times, times + 3, realSeconds);
    }
    level->m_updateTime = levelSeconds;
    level->m_time += levelSeconds;
    UpdateClock__6CLevelFf(level, levelSeconds);
    ListUpdatingActors__6CLevelCFv(level, timeKinds);
    UpdatePerformanceGroups__6CLevelFf(level, levelSeconds);
    UpdateExpensiveTasks__6CLevelFf(level, levelSeconds);
    CParticleContainer_Update(level->m_particles);
    UpdateNavigationData__6CLevelFf(level, seconds);
    UpdateFog__6CLevelFf(level, seconds);
    UpdateSounds__6CLevelFf(level, seconds);
    CLevel_UpdateIncrementalLoad(level);
    ++level->m_frame;
}

// CLevel::FindUpdateReferencePoint
int FindUpdateReferencePoint__6CLevelCFR7vector3(const CLevel* level, vector3& point) {
    int found = 0;
    point.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; !found && i < level->m_cameras.Size(); ++i) {
        CCamera* camera = CameraAt(level, i);
        if (camera->active) {
            point = camera->position;
            found = 1;
        }
    }
    if (!found) {
        CActor* player = Player__6CLevelCFi(level, 0);
        if (player) {
            point = player->position;
            found = 1;
        }
    }
    return found;
}

// CLevel::FindRenderReferencePoint
int FindRenderReferencePoint__6CLevelCFR7vector3P7CCamera(const CLevel* level, vector3& point, const CCamera* camera) {
    int found = 0;
    point.Set(0.0f, 0.0f, 0.0f);
    if (camera) {
        point = camera->position;
        found = 1;
    }
    if (!found) {
        for (int i = 0; !found && i < level->m_cameras.Size(); ++i) {
            CCamera* other = CameraAt(level, i);
            if (other->active) {
                point = other->position;
                found = 1;
            }
        }
    }
    if (!found) {
        CActor* player = Player__6CLevelCFi(level, 0);
        if (player) {
            point = player->position;
            found = 1;
        }
        if (!found && level->m_properties.m_flags)
            LogWarning__5CGameFPCce(_g_Game, "Could not find camera o~r player for using render distances.");
    }
    return found;
}

// CLevel::ListAllUpdatingActors
void ListAllUpdatingActors__6CLevelCFR22CQuickVector_P6CActor_(const CLevel* level, QuickVector<CActor*>& actors) {
    for (DeepIteratorAll it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (IsUpdating(actor) || actor->DelayTime() > 0.0f) {
            if (actors.last < actors.limit)
                actors.Add(actor);
            else
                LogWarning__5CGameFPCce(_g_Game, "Too many updating actors - limit is %i", actors.Capacity());
        }
    }
}

// CLevel::ListAllRenderingActors
void ListAllRenderingActors__6CLevelCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_(const CLevel* level, QuickVector<CActor*>& normal, QuickVector<CActor*>& special) {
    for (DeepIteratorAll it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor->IsRendering()) {
            int order = actor->order;
            if (order == 0) {
                if (normal.last < normal.limit)
                    normal.Add(actor);
                else
                    LogWarning__5CGameFPCce(_g_Game, "Too many normal rendering actors - limit is %i", normal.Capacity());
            } else if (order < 112 || order > 118) {
                if (special.last < special.limit)
                    special.Add(actor);
                else
                    LogWarning__5CGameFPCce(_g_Game, "Too many special rendering actors - limit is %i", special.Capacity());
            }
        }
    }
}

// CLevel::ListUpdatingActors by the PS2 list; it also updates them
void ListUpdatingActors__6CLevelCFv(CLevel* level, const float* times) {
    SharedStaticActorList.Clear();
    UpdatingActors_3503 = 1;
    vector3 point;
    if (Exists(level->m_updateGrids) && level->m_updateGrids->cells.Size() > 0 && FindUpdateReferencePoint__6CLevelCFR7vector3(level, point))
        ListUpdatingActors__17CActorUpdateGridsCFR22CQuickVector_P6CActor_RC7vector3(level->m_updateGrids, &SharedStaticActorList, point);
    else if (!level->m_properties.m_flags)
        ListAllUpdatingActors__6CLevelCFR22CQuickVector_P6CActor_(level, SharedStaticActorList);
    const QuickVector<CActor*>& actors = SharedStaticActorList;
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->m_updatingActors);
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->m_updatingActors, 0);
    UpdateFirstActors__6CLevelFPf(level, times);
    UpdateRegularActors__6CLevelFPfRC22CQuickVector_P6CActor_(level, times, actors);
    UpdateLastActors__6CLevelFPf(level, times);
    UpdatingActors_3503 = 0;
    CActor** end = level->m_updatedActors.End();
    for (CActor** it = level->m_updatedActors.Begin(); it != end; ++it) {
        if (*it)
            DoNotUpdateActor__6CLevelFR6CActor(level, *it);
    }
    swapActors(level->m_updatingActors, level->m_updatedActors);
}

// CLevel::UpdateLastActors
void UpdateLastActors__6CLevelFPf(CLevel* level, const float* times) { UpdateSortedActors(level, level->m_lastActors, times); }

// CLevel::UpdateRegularActors
void UpdateRegularActors__6CLevelFPfRC22CQuickVector_P6CActor_(CLevel* level, const float* times, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    for (CActor** it = actors.first; it != end; ++it) {
        CActor* actor = *it;
        if (actor->DelayTime() > 0.0f) {
            UpdateHideTime__6CActorFf(actor, times[actor->timeKind]);
        } else if (actor->active) {
            if (actor->updateOrder) {
                if (UpdatesEarly(actor)) {
                    InsertByOrder(level->m_firstActors, actor);
                    // INFERRED: this value, which nothing reads. Retail shows that a statement stood here and left no instructions, but not which one.
                    actor = 0;
                } else
                    InsertByOrder(level->m_lastActors, actor);
            } else {
                if (IsUpdating(actor))
                    UpdateActor(level, actor, times[actor->timeKind]);
                if (actor->updateOrder < 0)
                    InsertByOrder(level->m_firstActors, actor);
            }
        }
    }
}

// CLevel::UpdateFirstActors
void UpdateFirstActors__6CLevelFPf(CLevel* level, const float* times) { UpdateSortedActors(level, level->m_firstActors, times); }

void CLevel_Render(CLevel* level) {
    // INFERRED: retail reserves 880 bytes of the stack here (the size of two views) for something that left no instructions. The type is a guess.
    char unused[880];
    level->m_renderCamera = 0;
    if (g_pStreamingVideoManager)
        g_pStreamingVideoManager->Render();
    CLevelList<CCamera*>* cameras = 0;
    if (level->m_loadState == 0 || level->m_loadState == 11) {
        if (HasCamera(level)) {
            cameras = &level->m_cameras;
            if (!(level->Flags() & 2))
                CLevel_SetupPostRenderSpecialEffects(level, (*cameras)[0]);
            CameraReverseIterator it;
            for (it.position = cameras->last; it != cameras->first; ++it) {
                CCamera* camera = *it;
                if (camera->active) {
                    level->m_renderCamera = camera;
                    BeginRender__6CLevelFP7CCamera(level, camera);
                    level->Render(camera);
                    EndRender__6CLevelFP7CCamera(level, camera);
                    level->m_renderCamera = 0;
                }
            }
            if (!(level->Flags() & 2)) {
                BeginRender__6CLevelFP7CCamera(level, (*cameras)[0]);
                CLevel_FinishPostRenderSpecialEffects(level);
                EndRender__6CLevelFP7CCamera(level, (*cameras)[0]);
            }
            for (it.position = cameras->last; it != cameras->first; ++it) {
                CCamera* camera = *it;
                if (camera->active) {
                    level->m_renderCamera = camera;
                    BeginRender__6CLevelFP7CCamera(level, camera);
                    level->RenderOverlays(camera);
                    EndRender__6CLevelFP7CCamera(level, camera);
                    level->m_renderCamera = 0;
                }
            }
            for (it.position = cameras->last; it != cameras->first; ++it) {
                CCamera* camera = *it;
                if (camera->active) {
                    level->m_renderCamera = camera;
                    BeginRender__6CLevelFP7CCamera(level, camera);
                    CParticleContainer_Render(level->m_particles, 2);
                    EndRender__6CLevelFP7CCamera(level, camera);
                    level->m_renderCamera = 0;
                }
            }
            if (!(level->Flags() & 2)) {
                BeginRender__6CLevelFP7CCamera(level, (*cameras)[0]);
                CLevel_FinishPostRenderSpecialEffectsAfterOverlays(level);
                EndRender__6CLevelFP7CCamera(level, (*cameras)[0]);
            }
        } else {
            BeginRender__6CLevelFP7CCamera(level, 0);
            level->Render(static_cast<CCamera*>(0));
            level->RenderOverlays(0);
            EndRender__6CLevelFP7CCamera(level, 0);
        }
    }
    level->m_renderCamera = 0;
}

// CLevel::Render through one camera
void Render__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    _g_pMaterialManager->level = level;
    CCamera* previous = level->m_renderCamera;
    if (camera)
        level->m_renderCamera = camera;
    level->m_lastRenderCamera = camera;
    if (level->m_loadState == 0 || level->m_loadState == 11) {
        const CFog& fog = level->m_properties.m_fog;
        PreRender__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        _g_pMaterialManager->level = level;
        Apply__9CLightingCFR6CLevel(level->m_tuning, level);
        Apply__4CFogCFv(&fog);
        PostPreRender__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        TurnOnFog__6CLevelFv(level);
        CLevel_BeginDeferredRender(level);
        RenderActorsAndProps__6CLevelFP7CCamera(level, camera);
        EndDeferredRender__6CLevelFv(level);
        RenderPortals__6CLevelFP7CCamera(level, camera);
        Apply__4CFogCFv(&fog);
        _g_pFogManager->TurnOn();
        CLevel_RenderAlphaTriangles(level);
        RenderParticlesIfAppropriate__6CLevelFP7CCamera(level, camera);
        TurnOffFog__6CLevelFv(level);
        RenderDebugInfo__6CLevelFP7CCamera(level, camera);
        PostRender__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        RenderFogPostEffect__6CLevelFP7CCamera(level, camera);
        PostPostRender__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
    }
    level->m_renderCamera = previous;
    level->m_lastRenderCamera = 0;
}

// CLevel::RenderActors: outside of a portal, or in one
void RenderActorsAndProps__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    int pass = IsPortalPass(camera);
    if (!pass) {
        RenderLists lists = Collect(level, camera, 0);
        clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->m_renderingActors);
        push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->m_renderingActors, 0);
        CActor** next = lists.special->first;
        int pending = 0;
        pending = RenderFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(level, next, *lists.special);
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        PreRenderEnd__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        pending = 0;
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        if (RenderActors__6CLevelFR22CQuickVector_P6CActor_(level, *lists.normal))
            pending = 1;
        if (RenderProps__6CLevelFP7CCamera(level, camera))
            pending = 1;
        _g_pMaterialManager->DeferredRender(1, 0);
        pending = RenderFirstActorsWithoutFog__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(level, next, *lists.special);
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        pending = RenderLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(level, next, *lists.special);
        CActor** end = level->m_renderedActors.End();
        for (CActor** it = level->m_renderedActors.Begin(); it != end; ++it) {
            if (*it)
                DoNotRenderActor__6CLevelFR6CActor(level, *it);
        }
        swapActors(level->m_renderingActors, level->m_renderedActors);
    } else {
        RenderLists lists = Collect(level, camera, 1);
        CActor** next = lists.special->first;
        int pending = 0;
        pending = RenderInPortalFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(level, next, *lists.special);
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        PreRenderEnd__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        pending = 0;
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        if (RenderInPortalActors__6CLevelFR22CQuickVector_P6CActor_(level, *lists.normal))
            pending = 1;
        if (RenderProps__6CLevelFP7CCamera(level, camera))
            pending = 1;
        StartNewDeferredRenderPhase__6CLevelFRi(level, pending);
        pending = RenderInPortalLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(level, next, *lists.special);
    }
}

// CLevel::RenderInPortalActors by the PS2 list: the actors with an order below 0
int RenderFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel* level, CActor**& it, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    int rendered = 0;
    while (it != end) {
        if ((*it)->order >= 0)
            break;
        RenderActor(level, *it);
        ++it;
        rendered = 1;
    }
    return rendered;
}

// CLevel::RenderNormalActors
int RenderActors__6CLevelFR22CQuickVector_P6CActor_(CLevel* level, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    int rendered = 0;
    for (CActor** it = actors.first; it != end; ++it) {
        RenderActor(level, *it);
        rendered = 1;
    }
    return rendered;
}

// CLevel::Render the actors with an order up to 9; those up to 4 without fog
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int RenderFirstActorsWithoutFog__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel* level, CActor**& it, const QuickVector<CActor*>& actors) {
    int rendered = 0;
    TurnOffFog__6CLevelFv(level);
    _g_pMaterialManager->word12568 = 1;
    CActor** end = actors.last;
    while (it != end) {
        if ((*it)->order > 4)
            break;
        RenderActor(level, *it);
        ++it;
        rendered = 1;
    }
    TurnOnFog__6CLevelFv(level);
    while (it != end) {
        if ((*it)->order > 9)
            break;
        RenderActor(level, *it);
        ++it;
        rendered = 1;
    }
    StartNewDeferredRenderPhase__6CLevelFRi(level, rendered);
    _g_pMaterialManager->word12568 = 0;
    return rendered;
}

// CLevel::Render the rest of the actors
int RenderLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel* level, CActor**& it, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    int rendered = 0;
    while (it != end) {
        RenderActor(level, *it);
        ++it;
        rendered = 1;
    }
    return rendered;
}

void CLevel_RenderAlphaTriangles(CLevel* level) {
    if (g_pAlphaManager) {
        if (Rendering__13DebugSettings.enabled && Rendering__13DebugSettings.sortTriangles) {
            Matrix4 toCamera;
            CLevel_GetCurrentCameraMatrix(level, toCamera);
            toCamera.InvertSRT();
            CAlphaManager_SetBlinkingStatus(g_pAlphaManager, Rendering__13DebugSettings.blinkTriangles);
            Render__13CAlphaManagerFRC7matrix4(g_pAlphaManager, toCamera);
        } else {
            g_pAlphaManager->Clear();
        }
    }
}

void CLevel_RenderOverlays(CLevel* level, CCamera*) {
    if (_g_pFogManager)
        _g_pFogManager->TurnOff();
    SharedStaticActorList.Clear();
    ListOverlayActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_(level->m_renderGrids, &SharedStaticActorList);
    CActor** first = SharedStaticActorList.first;
    CActor** end = SharedStaticActorList.last;
    if (first != end) {
        CActor** it = first + 1;
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
        CActor* actor = *first;
        actor->Render();
        int order = actor->order;
        float depth = actor->position.z;
        while (it != end) {
            CActor* next = *it;
            int nextOrder = next->order;
            float nextDepth = next->position.z;
            if (nextOrder != order || nextDepth > depth) {
                _g_pMaterialManager->DeferredRender(1, 1);
                order = nextOrder;
                depth = nextDepth;
                CMaterialManager_DeferredPreRender(_g_pMaterialManager);
            }
            ++it;
            next->Render();
        }
        _g_pMaterialManager->DeferredRender(1, 1);
    }
    if (Exists(level->m_visibility))
        CVisibility_DrawPVSStats(level->m_visibility);
}

// CLevel::BeginRender: makes the camera's view the current one; a debug menu can change its field of view and limits
void BeginRender__6CLevelFP7CCamera(CLevel*, CCamera* camera) {
    if (camera) {
        camera->BeginRender();
        if (Rendering__13DebugSettings.changeFieldOfView || Rendering__13DebugSettings.changeLimits) {
            View view;
            view = camera->CurrentView();
            if (Rendering__13DebugSettings.changeFieldOfView)
                view.SetXFOV(Rendering__13DebugSettings.fieldOfView * 0.017453292f);
            if (Rendering__13DebugSettings.changeLimits)
                view.SetZLimits(Rendering__13DebugSettings.nearLimit, Rendering__13DebugSettings.farLimit);
            ENG_SetActiveView__FRC4view(&view);
        } else {
            ENG_SetActiveView__FRC4view(&camera->CurrentView());
        }
    }
}

extern const float lbl_8025A370 = 0.0f;    // not read: left by a function that the original linker removed

int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(const CLevel* constLevel, Collision& closest, const CActor& actor,
                                                                         const vector3& motion) {
    CLevel* level = const_cast<CLevel*>(constLevel);
    int found = 0;
    ++level->m_collisionTest;
    if (actor.IsSolid() && actor.solidKinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, actor.Bounds(), motion);
        FixedVector<CActor*, 1000> actors;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, actor.solidKinds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (other->collisionTest != level->m_collisionTest && other != &actor && actor.IsStoppedBy(*other) && box.Touches(other->Bounds())) {
                Collision collision;
                other->collisionTest = level->m_collisionTest;
                if (FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(actor, collision, *other, motion) &&
                    (!found || collision < closest)) {
                    closest = collision;

                    SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(&closest, &actor, other, actor.position, motion);
                    found = 1;
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestSolidCollision among the actors of a list
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(const CLevel* constLevel, Collision& closest, const CActor& actor, const vector3& motion, const QuickVector<CActor*>& actors) {
    CLevel* level = const_cast<CLevel*>(constLevel);
    int found = 0;
    ++level->m_collisionTest;
    if (actor.IsSolid() && actor.solidKinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, actor.Bounds(), motion);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (other->collisionTest == level->m_collisionTest || other == &actor) {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            } else if (!actor.IsStoppedBy(*other)) {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            } else if (box.Touches(other->Bounds())) {
                Collision collision;
                other->collisionTest = level->m_collisionTest;
                if (FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(actor, collision, *other, motion) &&
                    (!found || collision < closest)) {
                    closest = collision;

                    SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(&closest, &actor, other, actor.position, motion);
                    found = 1;
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestSolidCollisionOnTurn: the closest collision if the actor turns, and the movement that leads to it
int FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(CLevel* level, Collision& closest, vector3& movement, const CActor* actor, const Quaternion& turn, const QuickVector<CActor*>& actors) {
    int found = 0;
    ++level->m_collisionTest;
    if (actor->IsSolid() && actor->solidKinds && !actor->Has(4)) {
        const Sphere& bounds = actor->Bounds();
        Box box(bounds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (other->collisionTest != level->m_collisionTest && other != actor && actor->IsStoppedBy(*other) && bounds.Touches(other->Bounds())) {
                Collision collision;
                other->collisionTest = level->m_collisionTest;
                vector3 local = actor->LocalPosition(other->position);
                vector3 turned = turn.Rotate(local);
                vector3 motion = actor->WorldDirection(turned - local);
                if (FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(*actor, collision, *other, motion) &&
                    (!found || collision < closest)) {
                    closest = collision;
                    found = 1;
                    SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(&closest, actor, other, actor->position, motion);
                    movement = motion;
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
    return found;
}

// CLevel::FindRegions: adds the regions that hold a point to a list
int FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const CLevel* level, QuickVector<Region*>& regions, const vector3& point, const Contacts* contacts, const Region* except) {
    int count = 0;
    if (level->m_worldOctree) {
        FixedVector<Region*, 1000> near;
        const QuickVector<Region*>* candidates;
        if (!contacts) {
            ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(level->m_collisionGrids, &near, point, 128);
            candidates = &near;
        } else {
            candidates = &contacts->regions;
        }
        for (Region** it = candidates->first; it != candidates->last; ++it) {
            Region* region = *it;
            if (region->IsDamagedBy(128) && region->isRegion && region->active && region != except && region->collisionFile) {
                ++ActorRegionTests__18DebugEventCounters.count;
                Region* parent = region->group;
                if (!parent) {
                    if (ContainsPoint__7CRegionCFRC7vector3(region, point) && !regions.Contains(region) && regions.last < regions.limit) {
                        *regions.last = region;
                        ++count;
                        ++regions.last;
                    }
                } else if (parent->isRegion && parent->active) {
                    int add = 0;
                    if (!regions.Contains(parent) && ContainsPoint__7CRegionCFRC7vector3(parent, point))
                        add = 1;
                    if (add) {
                        ++count;
                        *regions.last = parent;
                        ++regions.last;
                    }
                }
            }
        }
    }
    return count;
}

int FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const CLevel* level, RegionList* regions, const vector3& point, const Contacts* contacts, const Region* except) {
    int count = 0;
    if (level->m_worldOctree) {
        FixedVector<Region*, 1000> near;
        const QuickVector<Region*>* candidates;
        if (!contacts) {
            ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(level->m_collisionGrids, &near, point, 128);
            candidates = &near;
        } else {
            candidates = &contacts->regions;
        }
        for (Region** it = candidates->first; it != candidates->last; ++it) {
            Region* region = *it;
            if (region->IsDamagedBy(128) && region->isRegion && region->active && region != except && region->collisionFile) {
                ++ActorRegionTests__18DebugEventCounters.count;
                Region* parent = region->group;
                if (!parent) {
                    if (ContainsPoint__7CRegionCFRC7vector3(region, point) && !Has__20CActorList_7CRegion_FPC7CRegion(regions, region)) {
                        ++count;
                        Add__20CActorList_7CRegion_FP7CRegion(regions, region);
                    }
                } else if (parent->isRegion && parent->active && !Has__20CActorList_7CRegion_FPC7CRegion(regions, parent) &&
                           ContainsPoint__7CRegionCFRC7vector3(parent, point)) {
                    ++count;
                    Add__20CActorList_7CRegion_FP7CRegion(regions, parent);
                }
            }
        }
    }
    return count;
}

// CLevel::HandleGhostCollisions: tells an actor about what it touches but what does not stop it
void HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(CLevel* level, CActor& actor, const vector3& motion, const QuickVector<CActor*>& actors, const CActor* blocker) {
    ++level->m_collisionTest;
    if (actor.IsSolid() && (actor.ghostKinds || actor.Has(0x8000))) {
        bool touchesAll = actor.Has(0x8000);
        const CollisionFile* file = actor.collisionFile;
        Box box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, actor.Bounds(), motion);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (other->collisionTest != level->m_collisionTest && other != &actor && (other != blocker || touchesAll) &&
                (actor.PassesThrough(*other) || touchesAll) && actor.Notices(*other) && box.Touches(other->Bounds())) {
                other->collisionTest = level->m_collisionTest;
                bool isBlocker = other == blocker;

                for (int i = 0; i < file->Parts().Size(); ++i) {
                    const CollisionPart* part = file->Parts()[i];
                    if (part->active && (!isBlocker || !part->isSolid)) {
                        Collision collision;
                        if (FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3(actor, collision, i, !part->isSolid, part->isSolid, *other, motion)) {
                            CollisionResponse response;
                            HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(level, actor, *other, collision, response);
                        }
                    }
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
}

void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(CLevel* level, CActor& actor, CActor& other, Collision& collision,
                                                                                     CollisionResponse& response) {
    collision.motion = actor.Motion();
    if (other.Notices(actor))
        response.KeepStopping(other.HandleCollisionBy(actor, collision));
    if (actor.Notices(other))
        actor.HandleCollisionWith(other, collision, response);
}

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel* constLevel, Collision& closest,
                                                                                                  const CActor* except, int kinds, const vector3& from,
                                                                                                  const vector3& to, float radius) {
    CLevel* level = const_cast<CLevel*>(constLevel);
    int found = 0;
    ++level->m_collisionTest;
    if (kinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&box, from, radius, to);
        FixedVector<CActor*, 1000> actors;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, kinds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (actor->collisionTest != level->m_collisionTest && actor != except && actor->IsSolid() && actor->IsDamagedBy(kinds) &&
                box.Touches(actor->Bounds())) {
                Collision collision;
                actor->collisionTest = level->m_collisionTest;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(actor, &collision, from, to, radius) &&
                    (!found || collision < closest)) {
                    closest = collision;
                    found = 1;
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestBlockingCollisionFromSphere among the actors of a contact list
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(CLevel* level, Collision& closest, const ActorContacts* contacts, const CActor* except, int kinds, const vector3& from,
                const vector3& to, float radius) {
    ++level->m_collisionTest;
    int found = 0;
    if (kinds) {
        CActor** next;
        const QuickVector<CActor*>& actors = contacts->actors;
        for (CActor** it = actors.first; it != actors.last; it++) {
            CActor* actor = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (actor->collisionTest != level->m_collisionTest && actor != except && actor->IsSolid() && actor->IsDamagedBy(kinds)) {
                Collision collision;
                Collision& result = collision;
                actor->collisionTest = level->m_collisionTest;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(actor, &result, from, to, radius) &&
                    (!found || result < closest)) {
                    closest = result;
                    found = 1;
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestCollisionFromSphere among the actors near the path
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3fUi(CLevel* level, Collision& closest, const CActor* except, int kinds, const vector3& from, const vector3& to, float radius,
                int flags) {
    ++level->m_collisionTest;
    int found = 0;
    if (kinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&box, from, radius, to);
        FixedVector<CActor*, 1000> actors;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, kinds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            ++ActorCollisionTestsToActor__18DebugEventCounters.count;
            if (actor->collisionTest != level->m_collisionTest && actor != except && actor->IsSolid() && actor->IsDamagedBy(kinds) &&
                box.Touches(actor->Bounds())) {
                Collision collision;
                actor->collisionTest = level->m_collisionTest;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(actor, &collision, from, to, radius, flags) && (!found || collision < closest)) {
                    closest = collision;
                    found = 1;
                }
            } else {
                ++ActorQuickCollisionTestsToActor__18DebugEventCounters.count;
            }
        }
    }
    return found;
}

// CLevel::DamageInRadius: around an actor or one of its hot points
int DamageActorsWithinRadiusOfActor__6CLevelFPC6CActorRCfRCfRCfRCiiiiiPC6CActor(CLevel* level, CActor* attacker, const float& radius, const float& nearDamage, const float& farDamage, const int& kinds,
                int damageOthers, int damageAttacker, int hotPoint, int damageKind, const CActor* except) {
    float squaredRadius = radius * radius;
    int damaged = 0;
    vector3 center;
    if (hotPoint != -1) {
        Matrix4 matrix;
        GetHotPoint__6CActorCFiR7matrix4(attacker, hotPoint, matrix);
        center = matrix.Translation();
    } else {
        center = attacker->position;
    }
    for (DeepIteratorAll it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor->active && except != actor && actor->IsAlive() && (actor != attacker ? damageOthers : damageAttacker) &&
            (kinds == 0 || actor->IsDamagedBy(kinds))) {
            vector3 toCenter;
            toCenter = center - actor->position;
            float squared = SquaredLength(toCenter);
            if (squared <= squaredRadius) {
                float amount = nearDamage;
                if (farDamage != amount) {
                    if (farDamage < amount)
                        amount = (amount - farDamage) * ((squaredRadius - squared) / squaredRadius) + farDamage;
                    else
                        amount = (farDamage - amount) * (squared / squaredRadius) + amount;
                }
                DamageInfo damage = DamageInfo(amount, damageKind, attacker, 0);
                actor->TakeDamage(damage, 1);
                damaged = 1;
            }
        }
    }
    return damaged;
}

// CLevel::DamageInRadius around a particle
int DamageActorsWithinRadiusOfParticle__6CLevelFPC9CParticleRCfRCfRCfRCiiiiPC6CActor(CLevel* level, Particle* particle, const float& radius, const float& nearDamage, const float& farDamage, const int& kinds,
                int, int, int damageKind, const CActor* except) {
    float squaredRadius = radius * radius;
    int damaged = 0;
    for (DeepIteratorAll it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor->active && except != actor && actor->IsAlive() && (kinds == 0 || actor->IsDamagedBy(kinds))) {
            vector3 toCenter;
            toCenter = particle->Position() - actor->position;
            float squared = SquaredLength(toCenter);
            if (squared <= squaredRadius) {
                float amount = nearDamage;
                if (farDamage != amount) {
                    if (farDamage < amount)
                        amount = (amount - farDamage) * ((squaredRadius - squared) / squaredRadius) + farDamage;
                    else
                        amount = (farDamage - amount) * (squared / squaredRadius) + amount;
                }
                DamageInfo damage(amount, damageKind, particle->Owner(), particle);
                damaged = 1;
                actor->TakeDamage(damage, 1);
            }
        }
    }
    return damaged;
}

// CLevel::ActivateRumble: the strength falls with the distance from a point, down to `falloff` at the radius
void ActivateRumble__6CLevelFffffRC7vector3(CLevel* level, float strength, float duration, float radius, float falloff, const vector3& position) {
    float scaled = strength;
    float squaredRadius = radius * radius;
    for (int i = 0; i < PlayerCount__6CLevelCFv(level); ++i) {
        CActor* player = Player__6CLevelCFi(level, i);
        if (LastJoystickId__6CActorCFv(player) <= 7) {
            int isNear = 0;
            if (squaredRadius == 0.0f) {
                isNear = 1;
            } else {
                vector3 toPlayer;
                toPlayer = position - player->position;
                float squared = SquaredLength(toPlayer);
                if (squared <= squaredRadius) {
                    isNear = 1;
                    if (falloff == 1.0f) {
                        scaled = strength;
                    } else {
                        scaled = (1.0f - falloff) * ((squaredRadius - squared) / squaredRadius) + falloff;
                        if (scaled == 0.0f)
                            isNear = 0;
                    }
                }
            }
            if (isNear) {
                GameClock* clock = _g_Game->clock;
                if (!clock->IsStopped(LastJoystickId__6CActorCFv(player)))
                    RumblePlay__13CInputManagerFiiff(LastJoystickId__6CActorCFv(player), 0, _g_Game->clock->scale * _g_Game->clock->seconds * scaled, duration);
            }
        }
    }
}

// CLevel::TriggerHistoryEvents
void TriggerHistoryEvents__6CLevelFPCv(CLevel* level, const void* event) { SendToAll(level, 7, 0, event); }

// CLevel::TriggerAllHistoryEvents
void TriggerAllHistoryEvents__6CLevelFv(CLevel* level) {
    if (Exists(_g_Game->histories)) {
        int count = _g_Game->histories->histories.Size();
        for (int i = 0; i < count; ++i) {
            short history = i + 1;
            String name(_g_Game->histories->histories[i]->file.data);
            int items = _g_Game->histories->histories[i]->values.Size();
            for (int j = 0; j < items; ++j) {
                HistoryEvent event((history << 16) | (unsigned short)(j + 1), _g_Game->histories->histories[i]->values[j].value, 1);
                TriggerHistoryEvents__6CLevelFPCv(level, &event);
            }
        }
    }
}

// CLevel::m_MemberProperties: the level has no properties of its own
extern const Property m_MemberProperties__6CLevel = { 0, 0, 0, 0 };

// Small functions that the compiler writes at the end of the file, behind the static initializer.
#pragma implementation
#pragma interface

inline void RemoveChildren__6CLevelFP6CActor(CLevel* level, CActor* parent) {
    for (CActor* child = parent->FirstChild(); child; child = child->next)
        RemoveActor__6CLevelFP6CActor(level, child);
}

inline void SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(CLevel* level, const void* id, const char* type, const char* name,
                                                      const vector3& position, CActor* parent) {
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, type, name);
    if (actor) {
        SetPosition__6CActorFRC7vector3(actor, position);
        SetTrackingId__6CActorFPCv(actor, id);
    }
    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, parent);
}

inline CActor* SpawnActor__6CLevelFP6CActorP6CActor(CLevel* level, CActor* actor, CActor* parent) {
    SpawnNow(level, actor, parent);
    return actor;
}

inline CProp* CreateProp__6CLevelCFPCc(const CLevel* level, const char* fileName) {
    char path[260];
    CProp* prop = 0;
    GetDataFileName__5CGameCFPCcPc(_g_Game, fileName, path);
    ActorInfo* type = FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, path);
    if (!type)
        type = AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, path);
    if (type && type->geometry) {
        AddReference__14CActorTypeInfoCFPC6CLevel(type, level);
        prop = __ct__5CPropFPC14CActorTypeInfo(__nw__19CGameClassAllocatorUi(104), type);
        SetupProp__14CActorTypeInfoCFP5CProp(type, prop);
    }
    return prop;
}

inline CActor* CreateActor__6CLevelCFPCcPCcPCc(const CLevel* level, const char* type, const char* name, const char* values) {
    return _g_Game->CreateActor(level, type, name, values);
}

inline void EndActor__6CLevelFP6CActor(CLevel* level, CActor* actor) {
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->m_endingActors, actor);
}

// CLevel::DoNotUpdate
inline void DoNotUpdate__6CLevelFv(CLevel* level) { level->m_updateTime = kNoTime[2]; }

inline void CLevel_UpdateIncrementalLoad(CLevel*) {}

// CLevel::DoNotUpdateActor
inline void DoNotUpdateActor__6CLevelFR6CActor(CLevel* level, CActor* actor) {
    if (actor->level == level) {
        actor->updateIndex = 0;
        actor->SetUpdating(0);
    }
}

// CLevel::UpdateSounds
inline void UpdateSounds__6CLevelFf(CLevel* level, float) {
    if (Exists(level->m_sounds))
        Update__7CSoundsFP6CLevel(level->m_sounds, level);
}

// CLevel::UpdateNavigationData
inline void UpdateNavigationData__6CLevelFf(CLevel* level, float) {
    if (Exists(level->m_navData))
        level->m_navData->Update(level);
}

// CLevel::UpdateFog
inline void UpdateFog__6CLevelFf(CLevel* level, float) { Update__4CFogFf(&level->m_properties.m_fog); }

// CLevel::UpdatePerformanceGroups
inline void UpdatePerformanceGroups__6CLevelFf(CLevel* level, float seconds) { Update__18CPerformanceGroupsFf(level->m_performances, seconds); }

// CLevel::UpdateClock
inline void UpdateClock__6CLevelFf(CLevel* level, float seconds) {
    ClockTime before = level->m_clock->time;
    if (Update__13CGeneralClockFf(level->m_clock, seconds * level->m_clockRate) > 1)
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
}

// CLevel::CleanUp
inline void CleanUp__6CLevelFv(CLevel* level) {
    for (unsigned int i = 0; i < level->m_endingActors.Count(); ++i) {
        CActor* actor = level->m_endingActors[i];
        RemoveActor__6CLevelFP6CActor(level, actor);
        delete actor;
    }
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->m_endingActors);
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->m_lastActors);
}

// CLevel::RenderProps
inline int RenderProps__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    int rendered = 0;
    if (!level->m_props.IsEmpty() && camera && Rendering__13DebugSettings.renderProps) {
        rendered = 1;
        RenderProps__16CRenderOptimizerCFR7CCamera(level->m_propTree);
    }
    return rendered;
}

// CLevel::DoNotRenderActor
inline void DoNotRenderActor__6CLevelFR6CActor(CLevel*, CActor* actor) {
    actor->renderIndex = 0;
    actor->SetRendering(0);
}

// CLevel::RenderInPortalFirstActors
inline int RenderInPortalFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>& actors) {
    int rendered = 0;
    CActor** end = actors.last;
    while (it != end) {
        if (!((*it)->order < 0))
            break;
        rendered = 1;
        (*it)->Render();
        ++it;
    }
    return rendered;
}

// CLevel::RenderInPortalActors
inline int RenderInPortalActors__6CLevelFR22CQuickVector_P6CActor_(CLevel*, const QuickVector<CActor*>& actors) {
    int rendered = 0;
    CActor** end = actors.last;
    for (CActor** it = actors.first; it != end;) {
        CActor* actor = *it++;
        rendered = 1;
        actor->Render();
    }
    return rendered;
}

// CLevel::RenderInPortalLastActors
inline int RenderInPortalLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, const QuickVector<CActor*>& actors) {
    int rendered = 0;
    CActor** end = actors.last;
    while (it != end) {
        rendered = 1;
        (*it)->Render();
        ++it;
    }
    return rendered;
}

inline void CLevel_BeginDeferredRender(CLevel*) { CMaterialManager_DeferredPreRender(_g_pMaterialManager); }

inline void StartNewDeferredRenderPhase__6CLevelFRi(CLevel*, int& pending) {
    if (pending) {
        _g_pMaterialManager->DeferredRender(1, 1);
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
    }
    pending = 0;
}

inline void EndDeferredRender__6CLevelFv(CLevel*) { _g_pMaterialManager->DeferredRender(1, 1); }

// CLevel::TurnOnFog
inline void TurnOnFog__6CLevelFv(CLevel*) {
    if (_g_pFogManager)
        _g_pFogManager->TurnOn();
}

// CLevel::TurnOffFog
inline void TurnOffFog__6CLevelFv(CLevel*) {
    if (_g_pFogManager)
        _g_pFogManager->TurnOff();
}

// CLevel::RenderFogPostEffect
inline void RenderFogPostEffect__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    if (camera && camera->portalPass)
        return;
    if (_g_pFogManager && !(level->Flags() & 2))
        _g_pFogManager->RenderPostEffect();
}

// CLevel::RenderDebugInfo
inline void RenderDebugInfo__6CLevelFP7CCamera(CLevel*, CCamera*) {}

// CLevel::RenderPortals
inline void RenderPortals__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    if (camera) {
        if (g_pAlphaManager)
            Push__13CAlphaManagerFv(g_pAlphaManager);
        Render__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        if (g_pAlphaManager)
            Pop__13CAlphaManagerFv(g_pAlphaManager);
    }
}

// CLevel::RenderParticlesIfAppropriate
inline void RenderParticlesIfAppropriate__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    int pass = camera ? camera->portalPass : 0;
    if (pass == 0 || pass == 3) {
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
        CParticleContainer_Render(level->m_particles, 1);
        _g_pMaterialManager->DeferredRender(1, 1);
    }
}

inline void CLevel_SetupPostRenderSpecialEffects(CLevel* level, CCamera* camera) {
    TurnOnAllEffects__12CPostEffectsFv(level->m_postEffects);
    _s_pPostProcessing__15CPostProcessing->camera = camera;
    _s_pPostProcessing__15CPostProcessing->level = level;
    StartRender__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    Clear__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
}

inline void CLevel_FinishPostRenderSpecialEffects(CLevel*) {
    StopRender__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    _s_pPostProcessing__15CPostProcessing->level = 0;
    Display__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
}

inline void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(CLevel* level) {
    StopRenderAfterOverlays__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    _s_pPostProcessing__15CPostProcessing->level = 0;
    DisplayAfterOverlays__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    TurnOffAllEffects__12CPostEffectsFv(level->m_postEffects);
}

inline int CLevel_GetCurrentCameraMatrix(const CLevel* level, Matrix4& matrix) {
    CCamera* camera = level->m_renderCamera;
    int found = Exists(camera);
    if (found)
        GetViewToWorldMatrix__7CCameraCFR7matrix4(camera, matrix);
    return found;
}

// CLevel::EndRender
inline void EndRender__6CLevelFP7CCamera(CLevel*, CCamera* camera) {
    if (camera)
        camera->EndRender();
}

inline int FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(const CLevel*, Collision&, const CActor*,
                                                                                const vector3&) {
    return 0;
}

inline Region* FluidRegionContaining__6CLevelCFRC7vector3(const CLevel* level, const vector3& position) {
    return FluidRegionAt(level, position);
}

// CLevel::IsInFluid
inline bool PointIsInFluid__6CLevelCFRC7vector3(const CLevel* level, const vector3& position) {
    return Exists(FluidRegionAt(level, position));
}

inline void HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor() {}

// CLevel::DamageActors
inline int DamageActors__6CLevelFPC6CActorRCfRCiiiiPC6CActor(CLevel* level, const CActor* attacker, const float& amount, const int& kinds, int damageOthers,
                int damageAttacker, int damageKind, const CActor* except) {
    int damaged = 0;
    for (DeepIteratorAll it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (except != actor && actor->IsAlive() && ((actor != attacker && damageOthers) || (actor == attacker && damageAttacker)) &&
            (kinds == 0 || actor->IsDamagedBy(kinds))) {
            DamageInfo damage(amount, damageKind, attacker, 0);
            actor->TakeDamage(damage, 1);
            damaged = 1;
        }
    }
    return damaged;
}

// CLevel::ActivateScreenShake
inline void ActivateScreenShake__6CLevelFfUiUifffRC7vector3fff(CLevel* level, float seconds, unsigned int kind, unsigned int axes, float limitX, float limitY, float speedX,
                 const vector3& position, float speedY, float nearScale, float farScale) {
    CActor* shake = __ct__12CScreenShakeFfUiUiffffff(__nw__FUi(696), seconds, kind, axes, limitX, limitY, speedX, speedY, nearScale, farScale);
    SetPosition__6CActorFRC7vector3(shake, position);
    SpawnNow(level, shake, 0);
}

// CLevel::ActivateScreenFlash
inline CActor* ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(CLevel* level, float a, float b, float c, float d, float e, float f, float g, float h,
                    const vector3& position, const CCamera* camera) {
    CActor* flash = __ct__12CScreenFlashFffffffffPC7CCamera(__nw__FUi(672), a, b, c, d, e, f, g, h, camera);
    SetPosition__6CActorFRC7vector3(flash, position);
    SpawnNow(level, flash, 0);
    return flash;
}

// CLevel::ActivateRumble at an actor
inline void ActivateRumble__6CLevelFffffP6CActor(CLevel* level, CActor* actor, float a, float b, float c, float d) {
    ActivateRumble__6CLevelFffffRC7vector3(level, a, b, c, d, actor->position);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void ActivateRumble__6CLevelFiff(CLevel*, int player, float strength, float duration) {
    GameClock* clock = _g_Game->clock;
    if (!(clock->stopped & (1 << player)))
        RumblePlay__13CInputManagerFiiff(player, 0, clock->scale * clock->seconds * strength, duration);
}

// CLevel::TriggerLinks
inline void TriggerLinks__6CLevelFsP6CActorPCv(CLevel* level, short link, CActor* sender, const void* data) {
    for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(link, sender, data);
}

inline int PlayerCount__6CLevelCFv(const CLevel* level) { return level->m_players.Size(); }

inline CActor* Player__6CLevelCFi(const CLevel* level, int index) {
    CActor* player = 0;
    if (index >= 0 && index < level->m_players.Size())
        player = level->m_players[index];
    return player;
}

// CLevel::ParseProperty
inline int ParseProperty__6CLevelFR15CTextFileParser(CLevel* level, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, level, &m_MemberProperties__6CLevel))
        parsed = 1;
    return parsed;
}

inline void SetDeity__6CLevelFP6CDeity(CLevel* level, CDeity* deity) {
    if (deity && level->m_deity)
        LogWarning__5CGameFPCce(_g_Game, "There is more than one deity.");
    level->m_deity = deity;
}
#pragma interface "level_helpers"

// CLevel::PlayPerformanceGroup
void PlayPerformanceGroup__6CLevelFPCc(CLevel* level, const char* fileName) {
    CPerformanceGroups* performances = level->m_performances;
    String path(DataFileName__5CGameCFPCc(_g_Game, fileName));
    NormalizePath__5CGameFRQ25x_std6string(&path);
    int index = FindFileName__18CPerformanceGroupsCFPCc(performances, path.data);
    if (index < 0)
        LogWarning__5CGameFPCce(_g_Game, "Performance group not found: '%s'", fileName);
    else if (PlayGroup__18CPerformanceGroupsFiR6CLevel(performances, index, level))
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Playing group '%s'\n", fileName);
    else
        LogWarning__5CGameFPCce(_g_Game, "Could not play group: '%s'", fileName);
}

// CLevel::SetClockFractionOfDay: moves the clock the short way round, one minute at a time, so that all clock events happen
void SetClockFractionOfDay__6CLevelFf(CLevel* level, float fraction) {
    while (fraction < 0.0f)
        fraction += 1.0f;
    CGeneralClock* clock = level->m_clock;
    while (fraction > 1.0f)
        fraction -= 1.0f;
    int secondsPerDay = clock->SecondsPerDay();
    int half = secondsPerDay / 2;
    int now = clock->Now();
    float exact = fraction * secondsPerDay;
    int target = (int)exact;
    float rest = exact - target;
    if (target != now) {
        int seconds = target - now;
        int backwards = seconds < 0;
        seconds = abs(seconds);
        if (seconds > half) {
            seconds = secondsPerDay - seconds;
            backwards = !backwards;
        }
        int minutes = seconds / clock->secondsPerMinute;
        seconds %= clock->secondsPerMinute;
        for (; minutes; --minutes) {
            ClockTime before = clock->Time();
            AddMinutes__13CGeneralClockFi(clock, backwards ? -1 : 1);
            TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
        }
        if (seconds > 0) {
            float step = seconds;
            ClockTime before = ClockReader(clock).Time();
            if (backwards)
                step = -step;
            if (AddSeconds__13CGeneralClockFf(clock, step) > 1)
                TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
        }
    }
    SetSeconds__13CGeneralClockFf(clock, (float)(int)clock->time.seconds + rest);
}

// CLevel::TriggerClockEvents
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(CLevel* level, const ClockTime* before) {
    CLevelList<CActor*>& actors = level->m_timedActors;
    for (unsigned int i = 0; i < actors.Count(); ++i) {
        CActor* actor = actors[i];
        actor->HandleEvent(3, 0, before);
        actor->HandleEvent(4, 0, before);
    }
    return;

    // INFERRED (approved exception, see AGENTS.md): never runs. This is the body of the same function in the PS2 game, which visits all actors
    // instead of the list. Retail still reserves the stack of its iterator. Only its place after a `return` is a guess. A port can drop it.
    for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        actor->HandleEvent(3, 0, before);
        actor->HandleEvent(4, 0, before);
    }
}

// CLevel::UpdateExpensiveTasks
void UpdateExpensiveTasks__6CLevelFf(CLevel* level, float) {
    if (!level->m_expensiveTasks.IsEmpty()) {
        CExpensiveTask& entry = level->m_expensiveTasks.Front();
        int orphan = 0;
        SimpleTask* task = entry.task;
        if (entry.hasOwner && !entry.owner.target)
            orphan = 1;
        else if (!task->done)
            task->Run();
        if (IsFinished(orphan, task)) {
            CExpensiveTask& first = level->m_expensiveTasks.Front();
            if (first.ownsTask) {
                delete first.task;
                first.task = 0;
            }
            erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FPQ26CLevel9CTaskInfo(&level->m_expensiveTasks, level->m_expensiveTasks.Begin());
        }
    }
}

// CLevel::AddMenuCamera: a camera that sees all of the level's screen proxy
CCamera* AddMenuCamera__6CLevelFv(CLevel* level) {
    CCamera* camera = __ct__7CCameraFv(__nw__FUi(1232));
    SpawnNow(level, camera, 0);
    if (level->m_screenProxy) {
        CActor* proxy = level->m_screenProxy;
        float distance = proxy->scale.x * 10.0f;
        const float margin = 30.0f;
        float angle = x_atan__Ff(proxy->scale.x * 0.5f / distance);
        View view;
        view.SetViewport(0, 0, CGame_ScreenWidth(_g_Game), CGame_ScreenHeight(_g_Game));
        view.SetZLimits(1.0f, distance + margin);
        view.SetXFOV(angle + angle);
        camera->SetView(view);
        vector3 eye = proxy->UnscaledWorldPosition(vector3(0.0f, 0.0f, distance));
        SetLookAtPoint__7CCameraFRC7vector3RC7vector3(camera, eye, proxy->UnscaledWorldPosition(vector3(0.0f, 0.0f, 0.0f)));
    } else {
        LogWarning__5CGameFPCce(_g_Game, "No screen proxy in menu level: %s", level->m_name);
    }
    camera->farDistance = 10000.0f;
    return camera;
}

CMicrophone* AddMenuMicrophone__6CLevelFv(CLevel* level) {
    CMicrophone* microphone = __ct__11CMicrophoneFPCcPCcPCc(__nw__FUi(624), "[Microphone]", 0, 0);
    clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(&level->m_microphones);
    AddMicrophone(level->m_microphones, microphone);
    SpawnNow(level, microphone, 0);
    CActor* proxy = level->m_screenProxy;
    if (proxy) {
        SetPosition__6CActorFRC7vector3(microphone, proxy->position);
        Angles rotations = proxy->Rotations();
        SetRotations__6CActorFRC7radian3(microphone, rotations);
    }
    return microphone;
}

// A string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern "C" const char lbl_8025A45C[] = "Blocking on an async load for CRC=%x.\n";

// CLevel::FindActorsInBox: players, the level itself or, for other kinds, actors of the collision grid
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel* level, QuickVector<CActor*>& actors, const Box& box, int kinds) {
    switch (kinds) {
    case 8:
        AddPlayers(level, actors, box);
        break;
    case 10:
        AddPlayers(level, actors, box);
        if (!(kinds & 2))
            break;
    case 2:
        actors.Add(level->m_worldActor);
        break;
    default:
        ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level->m_collisionGrids, actors, box, kinds);
        break;
    }
}

// CLevel::HandleEndOfVideoStream
void HandleEndOfVideoStream__6CLevelFv(CLevel* level) {
    LevelThatLastInstalledHandlerForEndOfVideoStream = 0;
    if (g_pStreamingVideoManager)
        g_pStreamingVideoManager->Notify(0, 0);
    SendToAll(level, 46, 0, 0);
}

// CLevel::SetStandby, also for the levels that belong to it
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetStandby__6CLevelFi(CLevel* level, int standby) {
    if (!level->m_isStandby && standby) {
        Game* game = _g_Game;
        if (level->m_properties.m_flags & 512) {
            CGame_MoveLevelToStandby(game, level);
        } else {
            level->m_isStandby = 1;
            int reason = 2048;
            SendToAll(level, 28, 0, &reason);
            CLevelList<int>& children = level->m_standbyChildren;
            for (int* it = children.first; it != children.last; ++it) {
                CLevel* child = FindLevelById__5CGameFi(game, *it);
                if (child)
                    SetStandby__6CLevelFi(child, 1);
            }
        }
    }
}

// CLevel::SuppressSounds
void SuppressSounds__6CLevelFi(CLevel* level, int suppress) {
    if (suppress) {
        SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(level->m_sounds, 1);
        for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it) {
            if (it.actor->sounds)
                SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(it.actor->sounds, 1);
        }
    } else {
        CSounds_UnSuppressSound(level->m_sounds);
        for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it) {
            if (it.actor->sounds)
                CSounds_UnSuppressSound(it.actor->sounds);
        }
    }
}

// CLevel::StopSounds
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void StopSounds__6CLevelFv(CLevel* level) {
    if (Exists(level->m_sounds))
        RemoveAllSounds__7CSoundsFv(level->m_sounds);
    for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        CSounds* sounds = actor->sounds;
        if (sounds) {
            RemoveAllSounds__7CSoundsFv(sounds);
            DeleteSounds__6CActorFv(actor);
        }
    }
}

// Small functions that the compiler writes at the end of the file, behind the static initializer.
#pragma implementation
#pragma interface

// CLevel::StopPerformanceGroup
inline void StopPerformanceGroup__6CLevelFPCc(CLevel* level, const char* fileName) {
    CPerformanceGroups* performances = level->m_performances;
    String path(DataFileName__5CGameCFPCc(_g_Game, fileName));
    NormalizePath__5CGameFRQ25x_std6string(&path);
    int index = FindFileName__18CPerformanceGroupsCFPCc(performances, path.data);
    if (index < 0)
        LogWarning__5CGameFPCce(_g_Game, "Performance group not found: '%s'", fileName);
    else
        StopGroup__18CPerformanceGroupsFi(performances, index);
}

// CLevel::IsEmpty
inline bool IsEmpty__6CLevelCFv(const CLevel* level) {
    return level->m_actors->count == 0 && level->m_actorMakers.IsEmpty();
}

// CLevel::ActivateTimeWarp
inline void ActivateTimeWarp__6CLevelFfff(CLevel* level, float warp, float duration, float ramp) {
    level->m_timeWarp = warp;
    level->m_timeWarpDuration = duration;
    level->m_timeWarpRamp = ramp;
}

inline void CLevel_SetClock(CLevel* level, CGeneralClock* clock) {
    __builtin_delete(level->m_clock);
    level->m_clock = clock;
}

// CLevel::AddExpensiveTask
inline void AddExpensiveTask__6CLevelFP11CSimpleTaskiP6CActor(CLevel* level, SimpleTask* task, int ownsTask, CActor* owner) {
    push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(&level->m_expensiveTasks, CExpensiveTask(task, ownsTask, owner));
}

// HandleEndOfVideoStream
inline void HandleEndOfVideoStream__FPv(void* owner) {
    CLevel* level = (CLevel*)owner;
    if (level && level == LevelThatLastInstalledHandlerForEndOfVideoStream)
        level->HandleEndOfVideoStream();
}

// CLevel::SetHandlerForEndOfVideoStream
inline void SetHandlerForEndOfVideoStream__6CLevelFv(CLevel* level) {
    if (g_pStreamingVideoManager) {
        LevelThatLastInstalledHandlerForEndOfVideoStream = level;
        g_pStreamingVideoManager->Notify(level, HandleEndOfVideoStream__FPv);
    }
}

// CLevel::SetCurrentFragmentNumber
inline void SetCurrentFragmentNumber__6CLevelFi(CLevel* level, int number) {
    level->m_fragmentNumber = number;
    level->m_fragment = number ? level->m_fragments->Get(number) : 0;
}

inline int AddFragment__6CLevelFP6CActorPCcPCci(CLevel* level, CActor* actor, const char* nickName, const char* name, int active) {
    int number = FindNumberByNickName__15CLevelFragmentsCFPCc(level->m_fragments, nickName);
    if (number == 0) {
        number = level->m_fragments->Size() + 1;
        Fragment* fragment = Add__15CLevelFragmentsFi(level->m_fragments, number);
        if (!actor) {
            actor = __ct__6CActorFv_800BA1C4(__nw__FUi(616));
            AddActor__6CLevelFP6CActorP6CActor(level, actor, 0);
        }
        actor->state |= 0x2080;
        AddPublicSetting__6CActorFQ26CActor17PublicSettingType(actor, 0x80000);
        __as__Q25x_std6stringFPCc(&fragment->nickName, nickName);
        SetActor__14CLevelFragmentFP6CActor(fragment, actor);
        __as__Q25x_std6stringFPCc(&fragment->name, name);
        SetUpdated__14CLevelFragmentFi(fragment, active);
        SetRendered__14CLevelFragmentFi(fragment, active);
    }
    return number;
}

// CLevel::SetFingeredActor
inline void SetFingeredActor__6CLevelFiP6CActor(CLevel* level, int finger, CActor* actor) { reinterpret_cast<ActorPtr*>(level->m_fingeredActors)[finger].link(actor); }

// CLevel::SetFocus of the first focus
inline void SetFocus__6CLevelFP6CActori(CLevel* level, CActor* actor, int notify) {
    ActorPtr& focus = Pointer(level->m_focus[0]);
    ActorPtr& previous = Pointer(level->m_previousFocus[0]);
    previous = focus;
    focus.link(actor);
    if (notify) {
        if (previous.Exists())
            SendFocus(previous, 0);
        if (focus.Exists() && actor == focus)
            SendFocus(focus, 1);
    }
}

// CLevel::SetFocus of one controller
inline void SetFocus__6CLevelFiP6CActori(CLevel* level, int controller, CActor* actor, int notify) {
    ActorPtr& previous = reinterpret_cast<ActorPtr*>(level->m_previousFocus)[controller];
    ActorPtr& focus = reinterpret_cast<ActorPtr*>(level->m_focus)[controller];
    previous = focus;
    focus.link(actor);
    if (notify) {
        if (reinterpret_cast<ActorPtr*>(level->m_previousFocus)[controller].Exists())
            SendFocus(previous, 0);
        if (reinterpret_cast<ActorPtr*>(level->m_focus)[controller].Exists() && actor == focus)
            SendFocus(focus, 1);
    }
}

inline void UpdateLevelLoad__6CLevelFv() {}

inline void SetUpdated__6CLevelFi(CLevel* level, int value) { level->m_isUpdated = value; }
inline void CLevel_SetPendingReload(CLevel* level, int value) { level->m_isReloadPending = value; }
inline void SetAllowsOthersToUpdate__6CLevelFi(CLevel* level, int value) { level->m_allowsOthersToUpdate = value; }
inline void CLevel_SetDead(CLevel* level, int value) { level->m_isDead = value; }
inline void CLevel_SetIsPortalTarget(CLevel* level, int value) { level->m_isPortalTarget = value; }
inline void CLevel_SetPendingStandby(CLevel* level, int value) { level->m_isStandbyPending = value; }
inline void CLevel_SetRendered(CLevel* level, int value) { level->m_isRendered = value; }
inline void CLevel_SetWasJustMovedOffStandby(CLevel* level, int value) { level->m_wasJustMovedOffStandby = value; }

inline int HashedId__6CLevelFPCc(const char* name) {
    StringHash hash;
    __as__11CStringHashFPCc(&hash, name);
    return hash.value;
}

inline int LastActorId__6CLevelCFv(const CLevel* level) {
    return level->m_actorsByNumber.Size() - 1;
}

// 0x800524F0: true once, when the level has finished loading
inline int WasJustLoaded__6CLevelFv(CLevel* level) {
    int loaded = 0;
    if (!level->m_wasJustLoaded) {
        if (HasFinishedLoading(level) || (level->m_loadState == 4 && ResourcesHaveBeenLoaded__6CLevelCFv(level))) {
            loaded = 1;
            level->m_wasJustLoaded = loaded;
        }
    }
    return loaded;
}

inline int ResourcesHaveBeenLoaded__6CLevelCFv(const CLevel* level) {
    int loaded;
    if (_g_Game->settings->word28)
        loaded = level->m_loadState == 11;
    else
        loaded = 1;
    return loaded;
}

inline void CGame_StartThreadedLevelLoad(CLevel*, float) {}

inline void RemoveFromRenderList__6CLevelFR6CActor(CLevel* level, CActor* actor) {
    int index = actor->renderIndex;
    if (index) {
        int empty = 0;
        actor->renderIndex = empty;
        reinterpret_cast<CLevelList<int>&>(level->m_renderedActors)[index] = empty;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void SetParentId__6CLevelFi(CLevel* level, int value) { level->m_parentId = value; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void AddStandbyChild__6CLevelFi(CLevel* level, CActor* actor) {
    CLevelList<CActor*>& list = reinterpret_cast<CLevelList<CActor*>&>(level->m_standbyChildren);
    if (find_PUi_Ui___5x_stdFPUiPUiRCUi(list.first, list.last, &actor) == list.last)
        push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(&list, &actor);
}

// Name INFERRED (not recovered): describes what the code does.
inline void CLevel_SetState(CLevel* level, int state) { level->m_properties.m_state = state; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void PrepareForLevelLoad__6CLevelFP6CActorPCc() {}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void SetAllocatedBlocksBefore__6CLevelFi(CLevel* level, int value) { level->unknown824 = value; }
}
