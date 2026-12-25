// Vexx (GJXP51) - Level.cpp, front part: CLevel
// Range: 0x80046F80 - 0x80050620 (38560 bytes, 66 functions). Functions marked "not written yet" are empty stubs.
// Names without a symbol come from the PS2 match list or are inferred.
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
struct Visibility {
    char pad0[36];
    Visibility(const char* name) __asm__("__ct__11CVisibilityFPCc");
    ~Visibility();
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
struct PreCacheManager {
    char pad0[196];
    PreCacheManager(Level* level) __asm__("__ct__16CPreCacheManagerFP6CLevel");
    ~PreCacheManager();
    void Load(const Strings& files) __asm__("LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings");
};
struct Particles {
    int word0;
    void* systems;                  // 4
    char pad8[16];
    void* swooshes;                 // 24
    char pad28[4];
    Particles(Level* level);
    ~Particles();
};
struct PostProcessing { char pad0[144]; int word144; };
struct LoadScreenBase { char pad0[20]; };
struct LoadScreen : LoadScreenBase {
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7();
};

inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct Deity : CActor {
    int word612;
    LevelSettings settings;         // 616
};

struct Matrix4 {
    float M[4][4];
    Vector3 Translation() const { return Vector3(M[3][0], M[3][1], M[3][2]); }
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
    Vector3 motion;                 // 8: of the actor that moved
    int words20[21];
    float Distance() const __asm__("fn_802256B8");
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
struct Microphone : CActor { int word612; int word616; };

struct ParticleBase { char pad0[16]; Vector3 position; char pad28[424]; };
struct Particle : ParticleBase {
    VIRTUALS8(A) VIRTUALS8(B)
    virtual CActor* Owner();                                                                                  // 17
    Vector3 Position() const { return position; }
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
    char pad28[16];
    int changeLimits;               // 44
    float nearLimit, farLimit;      // 48
    int changeFieldOfView;          // 56
    float fieldOfView;              // 60: degrees
};
// The actors to render: with order 0, and the others in their order.
struct RenderLists {
    QuickVector<CActor*>* normal;
    QuickVector<CActor*>* special;
    RenderLists(Level* level, Camera* camera, int inPortal);
    RenderLists() {}
    RenderLists(QuickVector<CActor*>* newNormal, QuickVector<CActor*>* newSpecial) : normal(newNormal), special(newSpecial) {}
};

// The parts of the histories that the level needs (history_types.hpp has them all).
struct HistoryValue { int value, limit; };
struct History {
    Vector<HistoryValue> values;
    int table;
    short id;                       // 20
    String file;                    // 24
};
class CHistories {
public:
    Vector<History*> histories;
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

inline bool operator==(const Vector3& a, const Vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float SquaredLength(const Vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

extern "C" {
Vector3 XAxis(1.0f, 0.0f, 0.0f), YAxis(0.0f, 1.0f, 0.0f), ZAxis(0.0f, 0.0f, 1.0f);
Vector3 lbl_80303A28(0.0f, 0.0f, 0.0f);
extern const char* lbl_802A4A64;            // what a compiled text file begins with
int x_strlen__FPCc(const char*);
unsigned int lbl_80303A34 = x_strlen__FPCc(lbl_802A4A64);   // the length of the text above
extern CActor* lbl_80303A50[3000];
extern CActor* lbl_80306930[1000];
QuickVector<CActor*> lbl_80303A38(lbl_80303A50, 3000);   // the actors that update in this frame
QuickVector<CActor*> lbl_80303A44(lbl_80306930, 1000);
CActor* lbl_80303A50[3000];
CActor* lbl_80306930[1000];
extern AlphaManager* g_pAlphaManager;
extern DebugWatch Rendering__13DebugSettings;
extern Counter lbl_8030A4E0, lbl_8030A508, ActorRegionTests__18DebugEventCounters;    // of the debug statistics
extern int lbl_802A4A68;                    // set while the actors update
extern Level* LevelThatLastInstalledHandlerForEndOfVideoStream;                 // the level that waits for the end of a video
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
void SetFlags__4CFogFUi(Fog*, unsigned int);
int HashedId__6CLevelFPCc(const char*);
ActorInfo* LoadActorTypes__6CLevelFPCc(Level*, const char*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void AddPhysics__6CActorFv(CActor*);
void SetMass__13CBasicPhysicsFf(void*, float);
void ClearCrossPortalActors__14CPortalManagerFv(Portals*);
int CActorTypeList_BytesReadFromAtrFiles(ActorTypeList*);
int BytesSavedFromAtrFiles__14CActorTypeListCFv(ActorTypeList*);            // CActorTypeList::BytesSaved
void KillAll__15CParticleSystemFv(void*);
void KillAll__13CSwooshSystemFv(void*);
void SetCollisionGridPlacement__6CActorFv(CActor*);
void SetUpdateGridPlacement__6CActorFv(CActor*);
void SetRenderGridPlacement__6CActorFv(CActor*);
Path* CreateByParsing__5CPathFR15CTextFileParser(Parser&);
Navigation* CreateByParsing__8CNavDataFR15CTextFileParser(Parser&);
void push_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCP5CPath(void* paths, Path* const&);    // push_back
Prop* CreateProp__6CLevelCFPCc(const Level*, const char*);
void AddLinks__6CActorFv(CActor*);
void ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType(Links*, Parser&, int);
void SetScale__6CActorFRC7vector3(CActor*, const Vector3&);
int AddFragment__6CLevelFP6CActorPCcPCci(Level*, CActor*, const char* nickName, const char* name, int active);
void SetCurrentFragmentNumber__6CLevelFi(Level*, int);              // CLevel::SetCurrentFragmentNumber
void reserveProps(Vector<Prop*>*, unsigned int);
void push_backProp(Vector<Prop*>*, Prop* const&);
void AddActor__10CActorTreeFP6CActor(ActorTree*, CActor*);
void AddLight__13CLightManagerFP6CLight(void*, CActor*);
void Add__14CPortalManagerFP7CPortal(Portals*, CActor*);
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
void AddReference__14CActorTypeInfoCFPC6CLevel(ActorInfo*, const Level*);
void SetupActor__14CActorTypeInfoCFP6CActor(ActorInfo*, CActor*);
CActor* CreateActor__6CLevelCFPCcPCcPCc(const Level*, const char* type, const char* name, const char* values);
void ReduceMemory__6CActorFv(CActor*);

void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(Vector<CActor*>*, int);
void fn_80224BCC(Vector<CActor*>*, unsigned int);                       // reserve
void fn_80225038(Vector<CActor*>*, unsigned int, ActorSlot);             // resize
void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(Vector<CActor*>*);                                     // clear
void fn_80225EB8(Vector<CActor*>*, CActor**);                           // erase
void fn_80225FB4(Vector<CActor*>*, CActor**, CActor* const&);           // insert
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(Vector<CActor*>*, CActor* const&);
void swapActors(Vector<CActor*>&, Vector<CActor*>&);
const unsigned int& fn_80225DFC(const unsigned int&, const unsigned int&);      // max
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void fn_80226014(float* first, float* last, const float& value);        // fill
void popActorMaker(Vector<ActorMaker>*);
void eraseCamera(Vector<Camera*>*, Camera**);
void eraseMicrophone(Vector<Microphone*>*, Microphone**);
CActor** findActor(CActor** first, CActor** last, CActor* const&);
Camera** findCamera(Camera** first, Camera** last, CActor* const&);
Microphone** findMicrophone(Microphone** first, Microphone** last, CActor* const&);
void erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FPQ26CLevel9CTaskInfo(Vector<ExpensiveTask>*, ExpensiveTask*);               // erase

void AddActorNames__10CActorTreeFP6CActor(ActorTree*, CActor*);
void RemoveActorNames__10CActorTreeFP6CActor(ActorTree*, CActor*);
void RemoveActor__10CActorTreeFP6CActor(ActorTree*, CActor*);
void DetachChild__6CActorFP6CActor(CActor*, CActor*);
void RemoveLight__13CLightManagerFP6CLight(void*, CActor*);
int LastJoystickId__6CActorCFv(const CActor*);             // the number of the player's controller
void fn_800D6F80(CActor*);
void fn_800C00D4(CActor*, float seconds);   // CActor::UpdateDelay

int FindFileName__18CPerformanceGroupsCFPCc(PerformanceGroups*, const char*);   // CPerformanceGroups::FindFileName
int PlayGroup__18CPerformanceGroupsFiR6CLevel(PerformanceGroups*, int, Level*);   // CPerformanceGroups::Play
void LoadIndex__18CPerformanceGroupsFPCc(PerformanceGroups*, const char*);
void SetPreviousLevelName__5CGameFPCc(Game*, const char*);
Level* FindLevelById__5CGameFi(Game*, int id);          // CGame::FindLevel
void CGame_MoveLevelToStandby(Game*, Level*);
void SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(Sounds*, int);             // CSounds::SuppressSound
void CSounds_UnSuppressSound(Sounds*);
void Apply__4CFogCFv(const Fog*);
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char);
void Setup__13CActorGridSetFP6CLevelffPCc(ActorGrid*, Level*, const char* name, float, float);
void ListUpdatingActors__17CActorUpdateGridsCFR22CQuickVector_P6CActor_RC7vector3(ActorGrid*, QuickVector<CActor*>*, const Vector3&);
void Update__15CLevelFragmentsFv(FragmentList*);
void CParticleContainer_Update(Particles*);
void CParticleContainer_Render(Particles*, int);
void fn_8008646C(int, int, float, float);   // CInputManager::RumblePlay
void fn_800E7994(Portals*, Camera*);
void fn_800E7A5C(Portals*, Camera*);
void PostRender__14CPortalManagerFR7CCamera(Portals*, Camera*);
void PostPostRender__14CPortalManagerFR7CCamera(Portals*, Camera*);
void fn_80084650(void*, Level*);

void AddMinutes__13CGeneralClockFi(GeneralClock*, int minutes);       // CGeneralClock::AddMinutes
int AddSeconds__13CGeneralClockFf(GeneralClock*, float seconds);      // CGeneralClock::AddSeconds
void SetSeconds__13CGeneralClockFf(GeneralClock*, float seconds);     // CGeneralClock::SetSeconds

// Level.cpp, back part
int FollowBehavior__13CJinxedCameraCFv(const Level*);   // CLevel::Flags
int CameraCount__6CLevelCFv(const Level*);              // CLevel::CameraCount
Camera* Camera__6CLevelCFi(const Level*, int);
void CLevel_AddCamera(Level*, Camera*);
int MicrophoneCount__6CLevelCFv(const Level*);
void RemoveChildren__6CLevelFP6CActor(Level*, CActor*);
CActor* SpawnActor__6CLevelFP6CActorP6CActor(Level*, CActor*, CActor* parent);
void CLevel_UpdateIncrementalLoad(Level*);
void fn_80050F94(Level*, CActor*);          // CLevel::DoNotUpdateActor
void UpdateSounds__6CLevelFf(Level*, float);            // CLevel::UpdateSounds
void UpdateNavigationData__6CLevelFf(Level*, float);            // CLevel::UpdateNavigationData
void fn_80051078(Level*, float);            // CLevel::UpdateFog
void fn_8005109C(Level*, float);            // CLevel::UpdatePerformanceGroups
void UpdateClock__6CLevelFf(Level*, float);            // CLevel::UpdateClock
void fn_80051134(Level*);                   // CLevel::CleanUp
void CLevel_BeginDeferredRender(Level*);
void fn_8005149C(Level*);                   // CLevel::EndDeferredRender
void TurnOnFog__6CLevelFv(Level*);                   // CLevel::TurnOnFog
void TurnOffFog__6CLevelFv(Level*);                   // CLevel::TurnOffFog
void RenderFogPostEffect__6CLevelFP7CCamera(Level*, Camera*);          // CLevel::RenderFogPostEffect
void RenderDebugInfo__6CLevelFP7CCamera(Level*, Camera*);          // CLevel::RenderDebugInfo
void RenderPortals__6CLevelFP7CCamera(Level*, Camera*);          // CLevel::RenderPortals
void RenderParticlesIfAppropriate__6CLevelFP7CCamera(Level*, Camera*);          // CLevel::RenderParticlesIfAppropriate
void CLevel_SetupPostRenderSpecialEffects(Level*, Camera*);
void CLevel_FinishPostRenderSpecialEffects(Level*);
void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(Level*);
void EndRender__6CLevelFP7CCamera(Level*, Camera*);          // CLevel::EndRender
int RenderProps__6CLevelFP7CCamera(Level*, Camera*);           // CLevel::RenderProps
void fn_8005124C(Level*, CActor*);
int fn_80051290(Level*, CActor**& it, const QuickVector<CActor*>&);
int fn_80051328(Level*, const QuickVector<CActor*>&);
int fn_80051390(Level*, CActor**& it, const QuickVector<CActor*>&);
void fn_80051430(Level*, int& pending);
void CLevel_GetCurrentCameraMatrix(Level*, Matrix4&);
void CAlphaManager_SetBlinkingStatus(AlphaManager*, int);
void Render__13CAlphaManagerFRC7matrix4(AlphaManager*, const Matrix4&);
void fn_800E7A60(Portals*, Camera*);
void CMaterialManager_DeferredPreRender(MaterialManager*);
void CVisibility_DrawPVSStats(Visibility*);
void ENG_SetActiveView__FRC4view(const View*);
void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(ActorGrid*, QuickVector<CActor*>&, const Box&, int kinds);
void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(ActorGrid*, QuickVector<Region*>*, const Vector3&, int kinds);
void ListNearPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(ActorGrid*, QuickVector<CActor*>* normal, QuickVector<CActor*>* special, const Vector3&);
void ListFarPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(ActorGrid*, QuickVector<CActor*>* normal, QuickVector<CActor*>* special, const Vector3&);
void ListOverlayActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_(ActorGrid*, QuickVector<CActor*>*);
int ContainsPoint__7CRegionCFRC7vector3(const Region*, const Vector3&);
int Has__20CActorList_7CRegion_FPC7CRegion(RegionList*, Region*);
void fn_80225428(RegionList*, Region*);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(CActor*, Collision*, const Vector3&, const Vector3&, float);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(CActor*, Collision*, const Vector3&, const Vector3&, float, int);
void Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(Box*, const Sphere&, const Vector3& motion);
int FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(const CActor&, Collision&, const CActor& other, const Vector3& motion);
int FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3(const CActor&, Collision&, int part, int ghost, int solid, const CActor& other,
                                                                          const Vector3& motion);
void SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(Collision*, const CActor*, const CActor*, const Vector3&, const Vector3&);
void Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(Box*, const Vector3&, float, const Vector3&);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, Matrix4&);
Camera* __ct__7CCameraFv(void*);                 // CMenuCamera::CMenuCamera
void SetLookAtPoint__7CCameraFRC7vector3RC7vector3(Camera*, const Vector3& eye, const Vector3& target);
float x_atan__Ff(float);
int CGame_ScreenWidth(Game*);
int CGame_ScreenHeight(Game*);
Microphone* __ct__11CMicrophoneFPCcPCcPCc(void*, const char*, const char*, const char*);
void clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(Vector<Microphone*>*);     // clear
void fn_80225C88(Vector<Microphone*>*, Microphone* const&);     // push_back
Microphone** fn_80225C54(Microphone** first, Microphone** last, Microphone* const&);    // find
void SetPosition__6CActorFRC7vector3(CActor*, const Vector3&);
void SetRotations__6CActorFRC7radian3(CActor*, const Angles&);
void TriggerLinks__6CLevelFsP6CActorPCv(Level*, short link, CActor* sender, const void* data);     // CLevel::TriggerLinks
int PlayerCount__6CLevelCFv(const Level*);
CActor* Player__6CLevelCFi(const Level*, int);
void SetDeity__6CLevelFP6CDeity(Level*, Deity*);
void CLevel_SetRendered(Level*, int);
void CLevel_SetWasJustMovedOffStandby(Level*, int);
void CGame_StartThreadedLevelLoad(Level*, float);   // the symbol has another name; it loads the next part of the level

// This part
int CLevel_GetPreCacheFileName(const Level*, char*);
void LoadPreCacheFiles__6CLevelFv(Level*);
void LoadVisibilityInfo__6CLevelFPCc(Level*, const char*);
CActor* CreateActor__6CLevelCFPCcPCc(const Level*, const char* type, const char* name);
void AddActorInstancesFromType__6CLevelFPCcPC6CActor(Level*, const char*, const CActor* parent);
void AddActorInstances__6CLevelFPCcPC6CActor(Level*, const char*, const CActor* parent);
void ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(Level*, Parser&, const char* parentName, const CActor* origin);
void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(Level*, CActor&, CActor&, Collision&, CollisionResponse&);
struct LevelObject;
void Reset__6CLevelFv(LevelObject*);
void DoSetup__6CLevelFv(Level*);
void SetupWorldCollisionOctree__6CLevelFv(Level*);
void CLevel_SetupActor(Level*, CActor*);
void CLevel_SetupProps(Level*);
void AddChildren__6CLevelFP6CActor(Level*, CActor*);
int FindUpdateReferencePoint(const Level*, Vector3&);
void SetupActors__6CLevelFv(Level*);
void DoCleanUpAndInitialUpdateManagement__6CLevelFv(Level*);
int FindUpdateReferencePoint__6CLevelCFR7vector3(const Level*, Vector3&);
void ListAllUpdatingActors__6CLevelCFR22CQuickVector_P6CActor_(const Level*, QuickVector<CActor*>&);
void ListUpdatingActors__6CLevelCFv(Level*, const float* times);
void UpdateLastActors__6CLevelFPf(Level*, const float* times);
void UpdateRegularActors__6CLevelFPfRC22CQuickVector_P6CActor_(Level*, const float* times, const QuickVector<CActor*>& actors);
void UpdateFirstActors__6CLevelFPf(Level*, const float* times);
void fn_8004B92C(Level*, Camera*);
void CLevel_RenderAlphaTriangles(Level*);
void fn_8004C7D0(Level*, Camera*);
void TriggerHistoryEvents__6CLevelFPCv(Level*, const void* event);
void TriggerAllHistoryEvents__6CLevelFv(Level*);
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(Level*, const ClockTime*);
void UpdateExpensiveTasks__6CLevelFf(Level*, float);
Camera* AddMenuCamera__6CLevelFv(Level*);
Microphone* AddMenuMicrophone__6CLevelFv(Level*);
int FindRenderReferencePoint__6CLevelCFR7vector3P7CCamera(const Level*, Vector3&, const Camera*);
void ListAllRenderingActors__6CLevelCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_(const Level*, QuickVector<CActor*>& normal, QuickVector<CActor*>& special);
int fn_8004BD08(Level*, CActor**& it, const QuickVector<CActor*>&);
int fn_8004BE60(Level*, const QuickVector<CActor*>&);
int fn_8004BF88(Level*, CActor**& it, const QuickVector<CActor*>&);
int fn_8004C264(Level*, CActor**& it, const QuickVector<CActor*>&);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const Level*, QuickVector<CActor*>&, const Box&, int kinds);
}

// The bodies of two functions of the back part, which retail expands here.
inline void SpawnNow(Level* level, CActor* actor, CActor* parent) {
    if (actor) {
        AddActor__6CLevelFP6CActorP6CActor(level, actor, parent);
        actor->Initialize();
        if (!actor->Has(1024))
            actor->Start();
    }
}
inline void SendToAll(Level* level, int event, const void* sender, const void* data) {
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(event, sender, data);
}
inline bool IsUpdating(const CActor* actor) { return !fn_800D2358(actor, 16384) && actor->active; }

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

// A compiled text file begins with the text at lbl_802A4A64.
inline int IsCompiled(const char* data, int length) {
    return length >= (int)lbl_80303A34 && !x_memcmp__FPCvT0i(data, lbl_802A4A64, lbl_80303A34);
}

inline void SetMass(CActor* actor, float mass) {
    if (!actor->attachment)
        AddPhysics__6CActorFv(actor);
    SetMass__13CBasicPhysicsFf(actor->attachment, mass);
}

inline void AddInstances(Level* level, const ActorType* type, const CActor* parent) {
    for (int i = 0; i < type->files.Size(); ++i) {
        AddActorInstances__6CLevelFPCcPC6CActor(level, *type->files[i], parent);
        if (level->loadState == 10)
            return;
    }
}

inline void SetFogFlags(Fog* fog, int flags) {
    SetFlags__4CFogFUi(fog, flags);
    Apply__4CFogCFv(fog);
}

inline void AddPath(Level* level, Path* path) { push_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCP5CPath(level->paths, path); }

inline void RemoveFrom(Vector<CActor*>& actors, CActor* const& actor) {
    CActor** found = findActor(actors.first, actors.last, actor);
    if (found != actors.last)
        fn_80225EB8(&actors, found);
}

inline bool UpdatesBefore(CActor* const& a, CActor* const& b) { return a->updateOrder < b->updateOrder; }

inline bool UpdatesEarly(const CActor* actor) { return actor->updateOrder < 0; }

// Keeps the list in the order of updateOrder.
inline void InsertByOrder(Vector<CActor*>& actors, CActor* actor) {
    if (actor->active) {
        int inserted = 0;
        for (CActor** it = actors.first; !inserted && it != actors.last; ++it) {
            if (UpdatesBefore(actor, *it)) {
                inserted = 1;
                fn_80225FB4(&actors, it, actor);
            }
        }
        if (!inserted)
            push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&actors, actor);
    }
}

inline void Append(Vector<CActor*>& actors, CActor* actor) {
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&actors, actor);
}

inline void AddUpdating(Vector<CActor*>& actors, CActor* actor) {
    actor->SetUpdateIndex(actors.Size());
    Append(actors, actor);
}

// Retail tests a copy of the index here. INFERRED: the function and its name.
inline void EndUpdating(Level* level, CActor* actor, int updateIndex) {
    int index = updateIndex;
    if (index) {
        actor->SetUpdateIndex(0);
        level->updatedActors[index] = 0;
    }
}

inline void UpdateActor(Level* level, CActor* actor, float seconds) {
    if (actor->level == level) {
        int index = actor->updateIndex;
        int starts = actor->Has(0x200000) && !index;
        EndUpdating(level, actor, index);
        Vector3 before = actor->position;
        actor->motion = actor->attachment ? actor->attachment->motion : m_ZeroVector__6CActor;
        actor->Update(seconds);
        actor->lastPosition = before;
        if (starts)
            actor->SetUpdating(1);
        if (actor->Has(0x200000))
            AddUpdating(level->updatingActors, actor);
    }
}

inline void UpdateSortedActors(Level* level, Vector<CActor*>& actors, const float* times) {
    if (!actors.IsEmpty()) {
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            if (actor->DelayTime() > 0.0f)
                fn_800C00D4(actor, times[actor->timeKind]);
            else if (IsUpdating(actor))
                UpdateActor(level, actor, times[actor->timeKind]);
        }
        clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&actors);
    }
}

inline Camera* CameraAt(const Level* level, int index) {
    return index >= 0 && index < level->cameras.Size() ? level->cameras[index] : 0;
}
inline bool HasCamera(const Level* level) { return CameraCount__6CLevelCFv(level) > 0; }

inline void SetActorId(Level* level, CActor* actor) {
    unsigned int id = actor->id;
    if (id) {
        Vector<CActor*>& actors = level->actorsById;
        if (id >= actors.Reserved())
            fn_80224BCC(&actors, fn_80225DFC(id + 1, 1000));
        if (id >= actors.Count())
            fn_80225038(&actors, id + 1, ActorSlot());
        actors[id] = actor;
    }
}

// Retail tests a copy of the index here. INFERRED: the function and its name.
inline void EndRendering(Level* level, CActor* actor, int renderIndex) {
    int index = renderIndex;
    if (index) {
        actor->SetRenderIndex(0);
        level->renderedActors[index] = 0;
    }
}

inline void RenderActor(Level* level, CActor* actor) {
    if (actor->level == level) {
        int index = actor->renderIndex;
        int starts = actor->Has(0x400000) && !index;
        EndRendering(level, actor, index);
        actor->Render();
        if (starts)
            actor->SetRendering(1);
        if (actor->Has(0x400000)) {
            actor->SetRenderIndex(level->renderingActors.Size());
            Append(level->renderingActors, actor);
        }
    }
}

inline int IsPortalPass(const Camera* camera) { return camera ? camera->portalPass : 0; }
inline RenderLists Collect(Level* level, Camera* camera, int inPortal) {
    lbl_80303A38.Clear();
    lbl_80303A44.Clear();
    Vector3 point;
    if (Exists(level->renderGrid) && level->renderGrid->cells.Size() > 0 && FindRenderReferencePoint__6CLevelCFR7vector3P7CCamera(level, point, camera)) {
        if (inPortal)
            ListFarPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(level->renderGrid, &lbl_80303A38, &lbl_80303A44, point);
        else
            ListNearPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(level->renderGrid, &lbl_80303A38, &lbl_80303A44, point);
    } else if (!level->settings.flags) {
        ListAllRenderingActors__6CLevelCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_(level, lbl_80303A38, lbl_80303A44);
    }
    return RenderLists(&lbl_80303A38, &lbl_80303A44);
}

inline CActor* PlayerAt(const Level* level, int index) {
    CActor* player = 0;
    if (index >= 0 && index < level->players.Size())
        player = level->players[index];
    return player;
}
inline void AddPlayers(const Level* level, QuickVector<CActor*>& actors, const Box& box) {
    for (int i = 0; i < level->players.Size(); ++i) {
        CActor* player = PlayerAt(level, i);
        if (player->IsSolid() && box.Touches(player->Bounds()))
            actors.Add(player);
    }
}
inline void AddMicrophone(Vector<Microphone*>& microphones, Microphone* microphone) {
    if (microphone) {
        if (fn_80225C54(microphones.first, microphones.last, microphone) == microphones.last)
            fn_80225C88(&microphones, microphone);
    }
}

struct CameraReverseIterator {
    Camera** position;
    CameraReverseIterator() : position(0) {}
    CameraReverseIterator(Camera** newPosition) : position(newPosition) {}
    Camera* operator*() const { return *(position - 1); }
    CameraReverseIterator& operator++() {
        --position;
        return *this;
    }
    bool operator!=(Camera** other) const {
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
template <class T> struct List : Vector<T> {
    List(const Allocator& allocator = Allocator());
    ~List();
    void clear();
    void pop_back();
};
struct GridBase { int words[5]; GridBase(); };
struct Grid : GridBase { Grid() {} ~Grid(); };
struct RenderingGrid : Grid { int word20; RenderingGrid(Level* level); };
struct PropTreeObject { int words[2]; PropTreeObject(); ~PropTreeObject(); };
struct ActorTreeObject { int words[5]; ActorTreeObject(); ~ActorTreeObject(); };
struct Paths { int words[4]; Paths(); ~Paths(); };
struct PerformanceObject { int words[16]; PerformanceObject(); ~PerformanceObject(); };
struct ClockObject { int words[8]; ClockObject(float rate, int secondsPerMinute, int minutesPerHour, int hoursPerDay); };
struct ClockEvents { int words[11]; ClockEvents(); ~ClockEvents(); };
struct LightObject { int words[20]; LightObject(Level* level); ~LightObject(); };
struct PortalObject { int words[6]; PortalObject(Level* level); ~PortalObject(); };
struct NavigationMap { int words[9]; NavigationMap(); ~NavigationMap(); };
struct SoundObject { int word0; ~SoundObject(); };
struct FragmentObject { int words[4]; FragmentObject(); ~FragmentObject(); };
struct PostEffectObject { int words[4]; PostEffectObject(); ~PostEffectObject(); };

struct LevelObject {
    float timeWarp, timeWarpDuration, timeWarpRamp;     // 0
    List<ActorMaker> actorMakers;                       // 12
    OwnPointer<Grid> collisionGrid;                     // 28
    OwnPointer<Grid> updateGrid;                        // 32
    OwnPointer<Grid> renderGrid;                        // 36
    OwnPointer<PropTreeObject> propTree;                // 40
    String fileName;                                    // 44
    int nameId;                                         // 48
    LevelSettings settings;                             // 52
    String unknown168;
    OwnPointer<ActorTreeObject> actors;                 // 172
    List<Prop*> props;                                  // 176
    List<ActorSlot> actorsById;                         // 192
    OwnPointer<Paths> paths;                            // 208
    List<Camera*> cameras;                              // 212
    List<Microphone*> microphones;                      // 228
    List<CActor*> endingActors;                         // 244
    OwnPointer<Navigation> navigation;                  // 260
    List<CActor*> earlyActors;                          // 264
    List<CActor*> lateActors;                           // 280
    List<CActor*> updatedActors;                        // 296
    List<CActor*> updatingActors;                       // 312
    List<CActor*> renderedActors;                       // 328
    List<CActor*> renderingActors;                      // 344
    int word360;
    Camera* currentCamera;                              // 364
    Camera* renderCamera;                               // 368
    int word372;
    List<CActor*> players;                              // 376
    int updateCount;                                    // 392
    float totalTime;                                    // 396
    float updateTime;                                   // 400
    OwnPointer<PerformanceObject> performances;         // 404
    CActor* collision;                                  // 408
    WorldLimits* limits;                                // 412
    Deity* deity;                                       // 416
    OwnPointer<ClockObject> clock;                      // 420
    OwnPointer<ClockEvents> clockEvents;                // 424
    float clockRate;                                    // 428
    float word432;
    int word436;
    int collisionTest;                                  // 440
    CActor* screenProxy;                                // 444
    List<Level*> childLevels;                           // 448
    OwnPointer<LightObject> lights;                     // 464
    OwnPointer<PortalObject> portals;                   // 468
    OwnPointer<NavigationMap> navigationMap;            // 472
    OwnPointer<Visibility> visibility;                  // 476
    OwnPointer<SoundObject> sounds;                     // 480
    OwnPointer<FragmentObject> fragments;               // 484
    OwnPointer<PreCacheManager> preCache;               // 488
    OwnPointer<Particles> particles;               // 492
    OwnPointer<PostEffectObject> postEffects;           // 496
    int fragmentNumber;                                 // 500
    CActor* fragment;                                   // 504
    ActorPtr focus[9];                                  // 508
    ActorPtr previousFocus[9];                          // 616
    ActorPtr fingered[5];                               // 724
    int loadState;                                      // 784
    List<CActor*> timedActors;                          // 788
    List<int> standbyChildren;                          // 804
    int word820, word824;
    List<ExpensiveTask> expensiveTasks;                 // 828
    unsigned char flag844, flag845, flag846, flag847, flag848, isStandby, flag850, pendingStandby, movedOffStandby, flag853, flag854;
    unsigned char noParticles, particlesEnabled, particlesInitialized;

    LevelObject(const char* name);
    virtual void SetStandby(int standby);
    virtual ~LevelObject();
};
extern "C" {
void fn_80225B54(ActorPtr* first, ActorPtr* last, CActor* const& value);    // x_std::fill
}
template <int N> inline void Fill(ActorPtr (&links)[N], CActor* value) { fn_80225B54(links, links + N, value); }
extern "C" {
void fn_802256D4(ExpensiveTask*);                                           // CExpensiveTask::Delete
void fn_80050654(Level*);
void DeleteProps__6CLevelFv(Level*);
void RemoveMemoryUnitCallbacks__20CMemoryUnitLinkEventFP6CLevel(Level*);
int CLevel_Flags(Level*);
void CLevel_StopPostProcessing(PostProcessing*);
void fn_80051134(Level*);
void CLevel_ForgetInMaterials(void*, Level*);
void CLevel_RemoveProp(Prop*, Level*);
void HandleEndOfVideoStream__FPv(void* owner);

}
// CLevel::CLevel
LevelObject::LevelObject(const char* name) {
    settings.unknown28 = name;
    fn_80050654(reinterpret_cast<Level*>(this));
}
extern "C" {

// CLevel::Reset: empties the level and gives it new managers
void Reset__6CLevelFv(LevelObject* level) {
    ENG_WaitForGraphicsSynch();
    lbl_802A629C->V7();

    level->nameId = 0;
    level->currentCamera = 0;
    level->renderCamera = 0;
    level->word372 = 0;
    level->updateCount = 0;
    level->totalTime = 0.0f;
    level->updateTime = 0.0f;
    level->collision = 0;
    level->limits = 0;
    level->deity = 0;
    level->word436 = 0;
    level->timeWarp = 0.0f;
    level->timeWarpDuration = 0.0f;
    level->timeWarpRamp = 0.0f;
    level->clockRate = 1.0f;
    level->screenProxy = 0;
    level->collisionTest = 0;
    level->visibility.reset(0);
    level->fragment = 0;
    level->fragmentNumber = 0;
    level->preCache.reset(0);
    level->word432 = 1.0f;

    level->flag844 = 1;
    level->flag845 = 1;
    level->flag846 = 0;
    level->flag847 = 0;
    level->flag848 = 0;
    level->isStandby = 0;
    level->flag850 = 0;
    level->pendingStandby = 0;
    level->flag853 = 0;
    level->movedOffStandby = 0;
    level->flag854 = 0;
    level->word824 = 0;
    while (!level->expensiveTasks.IsEmpty()) {
        fn_802256D4(&level->expensiveTasks.Back());
        level->expensiveTasks.pop_back();
    }
    level->nameId = 0;
    level->settings = LevelSettings();
    level->actors.reset(0);
    level->collisionGrid.reset(0);
    level->updateGrid.reset(0);
    level->renderGrid.reset(0);
    level->actorsById.clear();
    level->cameras.clear();
    level->microphones.clear();
    level->endingActors.clear();
    level->navigation.reset(0);
    level->earlyActors.clear();
    level->lateActors.clear();
    level->players.clear();
    level->childLevels.clear();
    level->visibility.reset(0);
    level->loadState = 0;
    level->updatedActors.clear();
    level->updatingActors.clear();
    level->renderedActors.clear();
    level->renderingActors.clear();
    level->paths.reset(0);
    level->performances.reset(0);
    level->clock.reset(0);
    level->clockEvents.reset(0);
    level->lights.reset(0);
    level->portals.reset(0);
    level->navigationMap.reset(0);
    level->fragments.reset(0);
    level->particles.reset(0);
    level->postEffects.reset(0);
    {
        List<CActor*> none;
        swapActors(level->timedActors, none);
    }
    DeleteProps__6CLevelFv(reinterpret_cast<Level*>(level));
    level->propTree.reset(0);
    fn_80225B54(level->focus, level->focus + 9, 0);
    fn_80225B54(level->previousFocus, level->previousFocus + 9, 0);
    fn_80225B54(level->fingered, level->fingered + 5, 0);
    level->word360 = 0;
    level->performances.reset(new PerformanceObject);
    level->lights.reset(new LightObject(reinterpret_cast<Level*>(level)));
    level->portals.reset(new PortalObject(reinterpret_cast<Level*>(level)));
    level->clock.reset(new ClockObject(1.0f, 60, 60, 24));
    level->clockEvents.reset(new ClockEvents);
    level->fragments.reset(new FragmentObject);
    level->postEffects.reset(new PostEffectObject);
    level->navigationMap.reset(new NavigationMap);
    level->paths.reset(new Paths);
    level->preCache.reset(0);
    level->particles.reset(new Particles(reinterpret_cast<Level*>(level)));
    level->collisionGrid.reset(new Grid);
    level->updateGrid.reset(new Grid);
    level->renderGrid.reset(new RenderingGrid(reinterpret_cast<Level*>(level)));
    level->propTree.reset(new PropTreeObject);
    level->actors.reset(new ActorTreeObject);
}

Level* LevelThatLastInstalledHandlerForEndOfVideoStream = 0;                    // the level that waits for the end of a video
const char* lbl_802A4A64 = "\001ati";       // what a compiled text file begins with
int lbl_802A4A68 = 0;                       // set while the actors update

// INFERRED: an inline function. Its string comes before those of CLevel_GetPreCacheFileName in .rodata.
inline CActor* CreateLevelActor(const Level* level, const ActorInfo* type) { return CreateActor__6CLevelCFPCcPCc(level, "[Level]", type->name); }

// CLevel::GetPreCacheFileName: true if the file exists
int CLevel_GetPreCacheFileName(const Level* level, char* preCacheName) {
    char name[256];
    x_strcpy__FPcPCc(name, level->fileName.data);
    x_strcpy__FPcPCc(name, x_strrchr__FPCci(name, '\\') + 1);
    *x_strrchr__FPCci(name, '.') = 0;
    x_strcpy__FPcPCc(preCacheName, "y:\\data\\precachelists\\autolists\\");
    x_strcat__FPcPCc(preCacheName, name);
    x_strcat__FPcPCc(preCacheName, ".pcl");
    return FileExists(DataFileName__5CGameCFPCc(_g_Game, preCacheName));
}

void LoadPreCacheFiles__6CLevelFv(Level* level) {
    if (level->loadState != 10 && !level->preCache) {
        int flags = level->settings.fog.words[0];
        SetFlags__4CFogFUi(&level->settings.fog, 1);
        Apply__4CFogCFv(&level->settings.fog);
        int names = 0;
        if (level->collision)
            names = level->collision->word508;
        if (!names) {
            ReportSeriousError__5CGameFPCce(_g_Game, "Level seems to be empty - perhaps it needs to be compiled.");
        } else {
            char name[256];
            if (CLevel_GetPreCacheFileName(level, name)) {
                Strings files;
                files.Add(name);
                PreCacheManager* manager = new PreCacheManager(level);
                delete level->preCache;
                level->preCache = manager;
                manager->Load(files);
            } else {
                x_printf__FPCce("No pre-cache file found for %s. That's bad for final (or near-final) builds, except maybe for really small levels\n", level->fileName.data);
            }
            _STDIO_Synchronize();
        }
        SetFlags__4CFogFUi(&level->settings.fog, flags);
        Apply__4CFogCFv(&level->settings.fog);
    }
}

// INFERRED: an inline function. Its strings come before those of Load in .rodata.
inline void ReportAtrBytes() {
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Total game .atr bytes processed: %i\n", CActorTypeList_BytesReadFromAtrFiles(_g_Game->actorTypes));
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Total game .atr bytes saved    : %i\n", BytesSavedFromAtrFiles__14CActorTypeListCFv(_g_Game->actorTypes));
}

void Load__6CLevelFPCc(Level* level, const char* name) {
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "----------------------------------- Start level load: %s\n", name ? name : "<unnamed>");
    _s_pPostProcessing__15CPostProcessing->word144 = 1;
    double start = x_GetTime__Fv();
    _g_pMaterialManager->loadingLevel = level;
    lbl_802A629C->V7();
    __as__Q25x_std6stringFPCc(&level->fileName, name);
    level->nameId = HashedId__6CLevelFPCc(name);
    if (!name) {
        Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Making an empty level\n");
    } else {
        ActorInfo* type = LoadActorTypes__6CLevelFPCc(level, name);
        if (!type) {
            ReportSeriousError__5CGameFPCce(_g_Game, "Level seems to be empty - perhaps it needs to be compiled.");
        } else {
            if (!level->collision) {
                LoadVisibilityInfo__6CLevelFPCc(level, level->fileName.data);
                level->settings.flags = 1;
                level->collision = CreateLevelActor(level, type);
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(level->collision, 256);
                AddActor__6CLevelFP6CActorP6CActor(level, level->collision, 0);
                SetMass(level->collision, 1e30f);
                level->collision->damageKinds = 2;
                level->collision->word540 |= 1;
                level->collision->state |= 0x2000;
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(level->collision, 0x80000);
                AddPublicSetting__6CActorFQ26CActor17PublicSettingType(level->collision, 0x1000000);
                AddReference__14CActorTypeInfoCFPC6CLevel(type, level);
            }
            level->V4();
            level->V5();
            LoadPreCacheFiles__6CLevelFv(level);
            AddActorInstancesFromType__6CLevelFPCcPC6CActor(level, type->name, 0);
        }
    }
    if (level->loadState != 10) {
        ClearCrossPortalActors__14CPortalManagerFv(level->portals);
        DoSetup__6CLevelFv(level);
        ReportAtrBytes();
        level->loadState = 11;
    }
    Print__7CDebugIFiPCce(&lbl_80309C00, 0, "----------------------------------- End level load\n");
    x_printf__FPCce("Level Load Took. %f\n", (float)(x_GetTime__Fv() - start));
}

// CLevel::Reload: empties the level and, if asked, loads its file again; particles and pre-cached files stay
void Reload__6CLevelFv(Level* level, int load) {
    ENG_WaitForGraphicsSynch();
    CActor* collision = 0;
    String name(level->fileName);
    Particles* particles = level->particles;
    PreCacheManager* preCache = level->preCache;
    unsigned char flag844 = level->flag844;
    unsigned char flag845 = level->flag845;
    unsigned char flag846 = level->flag846;
    unsigned char flag847 = level->flag847;
    int word824 = level->word824;
    level->noParticles = 1;
    level->preCache = 0;
    level->particles = 0;
    if (particles) {
        if (Exists(particles->systems))
            KillAll__15CParticleSystemFv(particles->systems);
        if (Exists(particles->swooshes))
            KillAll__13CSwooshSystemFv(particles->swooshes);
    }
    if (level->collision) {
        collision = level->collision;
        level->collision = 0;
        RemoveActor__6CLevelFP6CActor(level, collision);
    }
    Reset__6CLevelFv(reinterpret_cast<LevelObject*>(level));
    delete level->preCache;
    level->preCache = preCache;
    delete level->particles;
    level->particles = particles;
    if (collision) {
        level->collision = collision;
        AddActor__6CLevelFP6CActorP6CActor(level, collision, 0);
    }
    level->flag844 = flag844;
    level->flag845 = flag845;
    level->flag846 = flag846;
    level->flag847 = flag847;
    level->word824 = word824;
    for (int i = 0; i < 20; ++i)
        AAA_AudioDriverTick();
    if (load)
        Load__6CLevelFPCc(level, name.data);
    if (collision)
        SetCollisionGridPlacement__6CActorFv(level->collision);
    level->noParticles = 0;
}

void LoadVisibilityInfo__6CLevelFPCc(Level* level, const char* name) {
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
        Visibility* visibility = new Visibility(file.data);
        delete level->visibility;
        level->visibility = visibility;
        if (!visibility->isValid()) {
            delete level->visibility;
            level->visibility = 0;
        }
    }
}

void AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor(Level* level, Parser& parser, const CActor* parent) {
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
                delete level->navigation;
                level->navigation = 0;
                Navigation* navigation = CreateByParsing__8CNavDataFR15CTextFileParser(parser);
                if (navigation) {
                    delete level->navigation;
                    level->navigation = navigation;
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

void AddActorInstances__6CLevelFPCcPC6CActor(Level* level, const char* name, const CActor* parent) {
    if (name && *name && level->loadState != 10) {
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
                if (compiled.OpenStream(data + lbl_80303A34, length - lbl_80303A34))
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
void DoSetup__6CLevelFv(Level* level) {
    if (level->deity)
        level->settings = level->deity->settings;
    level->Setup();
}

// CLevel::Setup
void Setup__6CLevelFv(Level* level) {
    LoadIndex__18CPerformanceGroupsFPCc(level->performances, level->settings.unknown44.data);
    Apply__4CFogCFv(&level->settings.fog);
    SetupActors__6CLevelFv(level);
    if (Exists(level->navigation))
        level->navigation->V2(level);
    TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, 0);
    TriggerAllHistoryEvents__6CLevelFv(level);
    if (FollowBehavior__13CJinxedCameraCFv(level) & 2) {
        if (!Camera__6CLevelCFi(level, 0))
            CLevel_AddCamera(level, AddMenuCamera__6CLevelFv(level));
        if (!MicrophoneCount__6CLevelCFv(level))
            AddMenuMicrophone__6CLevelFv(level);
    }
    if (FollowBehavior__13CJinxedCameraCFv(level) & 1)
        SetPreviousLevelName__5CGameFPCc(_g_Game, level->fileName.data);
}

// CLevel::SetupWorldCollisionOctree
void SetupWorldCollisionOctree__6CLevelFv(Level* level) {
    if (level->collision) {
        CollisionFile* file;
        while (!(file = level->collision->collisionFile))
            _STDIO_Synchronize();
        CollisionNode* node = file->nodes[0];
        if (node && node->kind == 4)
            level->limits = node->octree;
        Setup__13CActorGridSetFP6CLevelffPCc(level->collisionGrid, level, "Collision grids", 7.0f, 2.0f);
    } else {
        level->limits = 0;
        Setup__13CActorGridSetFP6CLevelffPCc(level->collisionGrid, 0, "Collision grids", 7.0f, 2.0f);
    }
}

// CLevel::SetupActors
void SetupActors__6CLevelFv(Level* level) {
    if (level->collision) {
        level->collision->Initialize();
        SetupWorldCollisionOctree__6CLevelFv(level);
    }
    Setup__13CActorGridSetFP6CLevelffPCc(level->updateGrid, level, "Update grids", _g_Game->settings->updateDistance * 0.51f, 1.5f);
    Setup__13CActorGridSetFP6CLevelffPCc(level->renderGrid, level, "Update grids", _g_Game->settings->renderDistance * 0.51f, 1.5f);
    if (level->deity)
        level->deity->Initialize();
    DeepIterator it(level->actors->First());
    for (; it.HasMore(); ++it) {
        CActor* actor = it.actor;
        CLevel_SetupActor(level, actor);
        if (actor->IsDamagedBy(8))
            actor->Initialize();
    }
    for (it = DeepIterator(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        if (!actor->Has(512))
            actor->Initialize();
        SetUpdateGridPlacement__6CActorFv(actor);
        SetRenderGridPlacement__6CActorFv(actor);
        if (!_g_Game->settings->word28)
            _g_Game->B1();
    }
    if (level->deity)
        level->deity->Start();
    for (it = DeepIterator(level->actors->First()); it.HasMore(); ++it) {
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
    RemoveMemoryUnitCallbacks__20CMemoryUnitLinkEventFP6CLevel(reinterpret_cast<Level*>(this));
    if (!(CLevel_Flags(reinterpret_cast<Level*>(this)) & 2))
        CLevel_StopPostProcessing(_s_pPostProcessing__15CPostProcessing);
    fn_80051134(reinterpret_cast<Level*>(this));
    while (!childLevels.IsEmpty()) {
        Level* child = childLevels.Back();
        childLevels.pop_back();
        delete child;
    }
    if (_g_pMaterialManager->ambientVolumes)
        CLevel_ForgetInMaterials(_g_pMaterialManager->ambientVolumes, reinterpret_cast<Level*>(this));
    if (LevelThatLastInstalledHandlerForEndOfVideoStream == reinterpret_cast<Level*>(this)) {
        if (g_pStreamingVideoManager && g_pStreamingVideoManager->finished == HandleEndOfVideoStream__FPv && g_pStreamingVideoManager->owner == this)
            g_pStreamingVideoManager->Notify(0, 0);
        LevelThatLastInstalledHandlerForEndOfVideoStream = 0;
    }
    while (!props.IsEmpty()) {
        Prop* prop = props.Back();
        props.pop_back();
        CLevel_RemoveProp(prop, reinterpret_cast<Level*>(this));
        delete prop;
    }
}
extern "C" {

void ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor(Level* level, Parser& parser, const char* parentName, const CActor* origin) {
    int depth = parser.Depth();
    int isFragment = parser.Is("Fragment");
    String type(parser.String());
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, type.data, type.data);
    Prop* prop;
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
            Vector3 position = origin->WorldPosition(actor->position);
            SetPosition__6CActorFRC7vector3(actor, position);
        }
        {
            Vector3 scale = actor->scale;
            const Vector3& factor = origin->scale;
            scale.Set(scale.x * factor.x, scale.y * factor.y, scale.z * factor.z);
            SetScale__6CActorFRC7vector3(actor, scale);
        }
        Angles rotations = actor->Rotations();
        rotations.pitch = x_ModAngle__Ff(rotations.pitch + origin->Rotations().pitch);
        rotations.yaw = x_ModAngle__Ff(rotations.yaw + origin->Rotations().yaw);
        rotations.roll = x_ModAngle__Ff(rotations.roll + origin->Rotations().roll);
        SetRotations__6CActorFRC7radian3(actor, rotations);
    }
    int previousFragment = level->fragmentNumber;
    FragmentInfo* info = 0;
    if (actor)
        info = actor->fragmentInfo;
    int isNamed;
    if (info)
        isNamed = info->nickName.IsEmpty() ^ 1;
    else
        isNamed = 0;
    if (actor) {
        CActor* parent = parentName ? level->actors->FirstActorByName(parentName).actor : 0;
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
        if (level->props.IsEmpty())
            reserveProps(&level->props, 1000);
        push_backProp(&level->props, prop);
    }
}

CActor* AddActor__6CLevelFP6CActorP6CActor(Level* level, CActor* actor, CActor* parent) {
    CActor* fragment = level->fragment;
    actor->level = level;
    if (!parent && !level->fragment) {
        if (actor->fragmentNumber) {
            char name[16];
            x_sprintf__FPcPCce(name, "%i", actor->fragmentNumber);
            CActor* loaded = level->fragments->Get(AddFragment__6CLevelFP6CActorPCcPCci(level, 0, name, lbl_80259E70, 1));
            fragment = loaded;
        } else {
            AddActor__10CActorTreeFP6CActor(level->actors, actor);
        }
    }
    AddActorNames__10CActorTreeFP6CActor(level->actors, actor);
    if (actor->HasLinkOfKind(8) || actor->HasLinkOfKind(16))
        push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->timedActors, actor);
    if (actor->IsDamagedBy(8))
        push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->players, actor);
    if (actor->IsDamagedBy(8192))
        AddLight__13CLightManagerFP6CLight(level->lights, actor);
    SetActorId(level, actor);
    if (actor->IsDamagedBy(16384))
        Add__14CPortalManagerFP7CPortal(level->portals, actor);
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

void AddChildren__6CLevelFP6CActor(Level* level, CActor* parent) {
    for (CActor* child = parent->FirstChild(); child; child = child->next) {
        child->level = level;
        AddActorNames__10CActorTreeFP6CActor(level->actors, child);
        SetActorId(level, child);
        AddChildren__6CLevelFP6CActor(level, child);
    }
}

void RemoveActor__6CLevelFP6CActor(Level* level, CActor* actor) {
    actor->HandleRemoval();
    if (actor->id)
        level->actorsById[actor->id] = 0;
    RemoveChildren__6CLevelFP6CActor(level, actor);
    RemoveActorNames__10CActorTreeFP6CActor(level->actors, actor);
    if (actor->parent)
        DetachChild__6CActorFP6CActor(actor->parent, actor);
    if (!actor->owner)
        RemoveActor__10CActorTreeFP6CActor(level->actors, actor);
    actor->level = 0;
    if (actor->IsDamagedBy(8))
        RemoveFrom(level->players, actor);
    if (actor->IsDamagedBy(4096)) {
        Vector<Camera*>& cameras = level->cameras;
        Camera** found = findCamera(cameras.first, cameras.last, actor);
        if (found != cameras.last)
            eraseCamera(&cameras, found);
    }
    if (actor->IsDamagedBy(2048)) {
        Vector<Microphone*>& microphones = level->microphones;
        Microphone** found = findMicrophone(microphones.first, microphones.last, actor);
        if (found != microphones.last)
            eraseMicrophone(&microphones, found);
    }
    if (actor == level->deity)
        SetDeity__6CLevelFP6CDeity(level, 0);
    if (actor->IsDamagedBy(8192))
        RemoveLight__13CLightManagerFP6CLight(level->lights, actor);
    if (actor->updateIndex) {
        int index = actor->updateIndex;
        actor->SetUpdateIndex(0);
        level->updatedActors[index] = 0;
    }
    if (actor->renderIndex) {
        int index = actor->renderIndex;
        actor->SetRenderIndex(0);
        level->renderedActors[index] = 0;
    }
    RemoveFrom(level->timedActors, actor);
    RemoveFrom(level->earlyActors, actor);
    RemoveFrom(level->lateActors, actor);
}

CActor* CreateActor__6CLevelCFPCcPCc(const Level* level, const char* type, const char* fileName) {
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
void DoCleanUpAndInitialUpdateManagement__6CLevelFv(Level* level) {
    fn_80051134(level);
    Update__15CLevelFragmentsFv(level->fragments);
    if (level->movedOffStandby) {
        CLevel_SetWasJustMovedOffStandby(level, 0);
        int reason = 256;
        TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &reason);
    }
    while (level->actors->count == 0 && !level->actorMakers.IsEmpty()) {
        ActorMaker make = level->actorMakers.Back();
        popActorMaker(&level->actorMakers);
        SpawnNow(level, make(), 0);
    }
}

// CLevel::Update
void Update__6CLevelFf(Level* level, float seconds) {
    level->word432 = 1.0f;
    SetNonCollidingFaceFlags__15CollisionOctreeUc(0);
    if (level->pendingStandby && !level->isStandby) {
        CLevel_SetRendered(level, 0);
        level->SetStandby(1);
    }
    level->updateTime = 0.0f;
    if (level->loadState != 0 && level->loadState != 11) {
        CGame_StartThreadedLevelLoad(level, seconds);
        return;
    }
    float timeKinds[3];
    float* times = timeKinds;
    DoCleanUpAndInitialUpdateManagement__6CLevelFv(level);
    float realSeconds = seconds;
    float levelSeconds = realSeconds;
    if (level->timeWarp != 0.0f) {
        levelSeconds = realSeconds * level->timeWarpRamp;
        if (level->timeWarp > 0.0f)
            level->timeWarp = max__H1Zf_5x_stdRCX01T1_RCX01(level->timeWarp - realSeconds, 0.0f);
        times[0] = levelSeconds;
        times[1] = realSeconds * level->timeWarpDuration;
        times[2] = realSeconds;
    } else {
        fn_80226014(times, times + 3, realSeconds);
    }
    level->updateTime = levelSeconds;
    level->totalTime += levelSeconds;
    UpdateClock__6CLevelFf(level, levelSeconds);
    ListUpdatingActors__6CLevelCFv(level, timeKinds);
    fn_8005109C(level, levelSeconds);
    UpdateExpensiveTasks__6CLevelFf(level, levelSeconds);
    CParticleContainer_Update(level->particles);
    UpdateNavigationData__6CLevelFf(level, seconds);
    fn_80051078(level, seconds);
    UpdateSounds__6CLevelFf(level, seconds);
    CLevel_UpdateIncrementalLoad(level);
    ++level->updateCount;
}

// CLevel::FindUpdateReferencePoint
int FindUpdateReferencePoint__6CLevelCFR7vector3(const Level* level, Vector3& point) {
    int found = 0;
    point.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; !found && i < level->cameras.Size(); ++i) {
        Camera* camera = CameraAt(level, i);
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
int FindRenderReferencePoint__6CLevelCFR7vector3P7CCamera(const Level* level, Vector3& point, const Camera* camera) {
    int found = 0;
    point.Set(0.0f, 0.0f, 0.0f);
    if (camera) {
        point = camera->position;
        found = 1;
    }
    if (!found) {
        for (int i = 0; !found && i < level->cameras.Size(); ++i) {
            Camera* other = CameraAt(level, i);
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
        if (!found && level->settings.flags)
            LogWarning__5CGameFPCce(_g_Game, "Could not find camera o~r player for using render distances.");
    }
    return found;
}

// CLevel::ListAllUpdatingActors
void ListAllUpdatingActors__6CLevelCFR22CQuickVector_P6CActor_(const Level* level, QuickVector<CActor*>& actors) {
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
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
void ListAllRenderingActors__6CLevelCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_(const Level* level, QuickVector<CActor*>& normal, QuickVector<CActor*>& special) {
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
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
void ListUpdatingActors__6CLevelCFv(Level* level, const float* times) {
    lbl_80303A38.Clear();
    lbl_802A4A68 = 1;
    Vector3 point;
    if (Exists(level->updateGrid) && level->updateGrid->cells.Size() > 0 && FindUpdateReferencePoint__6CLevelCFR7vector3(level, point))
        ListUpdatingActors__17CActorUpdateGridsCFR22CQuickVector_P6CActor_RC7vector3(level->updateGrid, &lbl_80303A38, point);
    else if (!level->settings.flags)
        ListAllUpdatingActors__6CLevelCFR22CQuickVector_P6CActor_(level, lbl_80303A38);
    const QuickVector<CActor*>& actors = lbl_80303A38;
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->updatingActors);
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->updatingActors, 0);
    UpdateFirstActors__6CLevelFPf(level, times);
    UpdateRegularActors__6CLevelFPfRC22CQuickVector_P6CActor_(level, times, actors);
    UpdateLastActors__6CLevelFPf(level, times);
    lbl_802A4A68 = 0;
    CActor** end = level->updatedActors.End();
    for (CActor** it = level->updatedActors.Begin(); it != end; ++it) {
        if (*it)
            fn_80050F94(level, *it);
    }
    swapActors(level->updatingActors, level->updatedActors);
}

// CLevel::UpdateLastActors
void UpdateLastActors__6CLevelFPf(Level* level, const float* times) { UpdateSortedActors(level, level->lateActors, times); }

// CLevel::UpdateRegularActors
void UpdateRegularActors__6CLevelFPfRC22CQuickVector_P6CActor_(Level* level, const float* times, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    for (CActor** it = actors.first; it != end; ++it) {
        CActor* actor = *it;
        if (actor->DelayTime() > 0.0f) {
            fn_800C00D4(actor, times[actor->timeKind]);
        } else if (actor->active) {
            if (actor->updateOrder) {
                if (UpdatesEarly(actor))
                    InsertByOrder(level->earlyActors, actor);
                else
                    InsertByOrder(level->lateActors, actor);
            } else {
                if (IsUpdating(actor))
                    UpdateActor(level, actor, times[actor->timeKind]);
                if (actor->updateOrder < 0)
                    InsertByOrder(level->earlyActors, actor);
            }
        }
    }
}

// CLevel::UpdateFirstActors
void UpdateFirstActors__6CLevelFPf(Level* level, const float* times) { UpdateSortedActors(level, level->earlyActors, times); }

void CLevel_Render(Level* level) {
    Camera* camera = 0;
    level->currentCamera = camera;
    if (g_pStreamingVideoManager)
        g_pStreamingVideoManager->Render();
    if (level->loadState == 0 || level->loadState == 11) {
        if (HasCamera(level)) {
            Vector<Camera*>& cameras = level->cameras;
            if (!(FollowBehavior__13CJinxedCameraCFv(level) & 2))
                CLevel_SetupPostRenderSpecialEffects(level, cameras[0]);
            CameraReverseIterator it;
            for (it.position = cameras.last; it != cameras.first; ++it) {
                camera = *it;
                if (camera->active) {
                    level->currentCamera = camera;
                    fn_8004C7D0(level, camera);
                    level->RenderView(camera);
                    EndRender__6CLevelFP7CCamera(level, camera);
                    level->currentCamera = 0;
                }
            }
            if (!(FollowBehavior__13CJinxedCameraCFv(level) & 2)) {
                fn_8004C7D0(level, cameras[0]);
                CLevel_FinishPostRenderSpecialEffects(level);
                EndRender__6CLevelFP7CCamera(level, cameras[0]);
            }
            for (it.position = cameras.last; it != cameras.first; ++it) {
                camera = *it;
                if (camera->active) {
                    level->currentCamera = camera;
                    fn_8004C7D0(level, camera);
                    level->RenderOverlays(camera);
                    EndRender__6CLevelFP7CCamera(level, camera);
                    level->currentCamera = 0;
                }
            }
            for (it.position = cameras.last; it != cameras.first; ++it) {
                camera = *it;
                if (camera->active) {
                    level->currentCamera = camera;
                    fn_8004C7D0(level, camera);
                    CParticleContainer_Render(level->particles, 2);
                    EndRender__6CLevelFP7CCamera(level, camera);
                    level->currentCamera = 0;
                }
            }
            if (!(FollowBehavior__13CJinxedCameraCFv(level) & 2)) {
                fn_8004C7D0(level, cameras[0]);
                CLevel_FinishPostRenderSpecialEffectsAfterOverlays(level);
                EndRender__6CLevelFP7CCamera(level, cameras[0]);
            }
        } else {
            fn_8004C7D0(level, 0);
            level->RenderView(0);
            level->RenderOverlays(0);
            EndRender__6CLevelFP7CCamera(level, 0);
        }
    }
    level->currentCamera = 0;
}

// CLevel::Render through one camera
void Render__6CLevelFP7CCamera(Level* level, Camera* camera) {
    _g_pMaterialManager->level = level;
    Camera* previous = level->currentCamera;
    if (camera)
        level->currentCamera = camera;
    level->renderCamera = camera;
    if (level->loadState == 0 || level->loadState == 11) {
        const Fog& fog = level->settings.fog;
        fn_800E7994(level->portals, camera);
        _g_pMaterialManager->level = level;
        fn_80084650(level->word472, level);
        Apply__4CFogCFv(&fog);
        fn_800E7A5C(level->portals, camera);
        TurnOnFog__6CLevelFv(level);
        CLevel_BeginDeferredRender(level);
        fn_8004B92C(level, camera);
        fn_8005149C(level);
        RenderPortals__6CLevelFP7CCamera(level, camera);
        Apply__4CFogCFv(&fog);
        _g_pFogManager->TurnOn();
        CLevel_RenderAlphaTriangles(level);
        RenderParticlesIfAppropriate__6CLevelFP7CCamera(level, camera);
        TurnOffFog__6CLevelFv(level);
        RenderDebugInfo__6CLevelFP7CCamera(level, camera);
        PostRender__14CPortalManagerFR7CCamera(level->portals, camera);
        RenderFogPostEffect__6CLevelFP7CCamera(level, camera);
        PostPostRender__14CPortalManagerFR7CCamera(level->portals, camera);
    }
    level->currentCamera = previous;
    level->renderCamera = 0;
}

// CLevel::RenderActors: outside of a portal, or in one
void fn_8004B92C(Level* level, Camera* camera) {
    int pass = IsPortalPass(camera);
    if (!pass) {
        RenderLists lists = Collect(level, camera, 0);
        clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->renderingActors);
        push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->renderingActors, 0);
        CActor** next = lists.special->first;
        int pending = 0;
        pending = fn_8004BD08(level, next, *lists.special);
        fn_80051430(level, pending);
        fn_800E7A60(level->portals, camera);
        pending = 0;
        fn_80051430(level, pending);
        fn_80051430(level, pending);
        if (fn_8004BE60(level, *lists.normal))
            pending = 1;
        if (RenderProps__6CLevelFP7CCamera(level, camera))
            pending = 1;
        _g_pMaterialManager->DeferredRender(1, 0);
        pending = fn_8004BF88(level, next, *lists.special);
        fn_80051430(level, pending);
        pending = fn_8004C264(level, next, *lists.special);
        CActor** end = level->renderedActors.End();
        for (CActor** it = level->renderedActors.Begin(); it != end; ++it) {
            if (*it)
                fn_8005124C(level, *it);
        }
        swapActors(level->renderingActors, level->renderedActors);
    } else {
        RenderLists lists = Collect(level, camera, 1);
        CActor** next = lists.special->first;
        int pending = 0;
        pending = fn_80051290(level, next, *lists.special);
        fn_80051430(level, pending);
        fn_800E7A60(level->portals, camera);
        pending = 0;
        fn_80051430(level, pending);
        fn_80051430(level, pending);
        if (fn_80051328(level, *lists.normal))
            pending = 1;
        if (RenderProps__6CLevelFP7CCamera(level, camera))
            pending = 1;
        fn_80051430(level, pending);
        pending = fn_80051390(level, next, *lists.special);
    }
}

// CLevel::RenderInPortalActors by the PS2 list: the actors with an order below 0
int fn_8004BD08(Level* level, CActor**& it, const QuickVector<CActor*>& actors) {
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
int fn_8004BE60(Level* level, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    int rendered = 0;
    for (CActor** it = actors.first; it != end; ++it) {
        RenderActor(level, *it);
        rendered = 1;
    }
    return rendered;
}

// CLevel::Render the actors with an order up to 9; those up to 4 without fog
int fn_8004BF88(Level* level, CActor**& it, const QuickVector<CActor*>& actors) {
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
    fn_80051430(level, rendered);
    _g_pMaterialManager->word12568 = 0;
    return rendered;
}

// CLevel::Render the rest of the actors
int fn_8004C264(Level* level, CActor**& it, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    int rendered = 0;
    while (it != end) {
        RenderActor(level, *it);
        ++it;
        rendered = 1;
    }
    return rendered;
}

void CLevel_RenderAlphaTriangles(Level* level) {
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

void CLevel_RenderOverlays(Level* level, Camera*) {
    if (_g_pFogManager)
        _g_pFogManager->TurnOff();
    lbl_80303A38.Clear();
    ListOverlayActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_(level->renderGrid, &lbl_80303A38);
    CActor** first = lbl_80303A38.first;
    CActor** end = lbl_80303A38.last;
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
    if (Exists(level->visibility))
        CVisibility_DrawPVSStats(level->visibility);
}

// CLevel::BeginRender: makes the camera's view the current one; a debug menu can change its field of view and limits
void fn_8004C7D0(Level*, Camera* camera) {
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

int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3(const Level* constLevel, Collision& closest, const CActor& actor,
                                                                         const Vector3& motion) {
    Level* level = const_cast<Level*>(constLevel);
    int found = 0;
    ++level->collisionTest;
    if (actor.IsSolid() && actor.solidKinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, actor.Bounds(), motion);
        FixedVector<CActor*, 1000> actors;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, actor.solidKinds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++lbl_8030A4E0.count;
            if (other->collisionTest != level->collisionTest && other != &actor && actor.IsStoppedBy(*other) && box.Touches(other->Bounds())) {
                Collision collision;
                other->collisionTest = level->collisionTest;
                if (FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(actor, collision, *other, motion) &&
                    (!found || collision < closest)) {
                    closest = collision;

                    SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(&closest, &actor, other, actor.position, motion);
                    found = 1;
                }
            } else {
                ++lbl_8030A508.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestSolidCollision among the actors of a list
int FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3RC22CQuickVector_P6CActor_(const Level* constLevel, Collision& closest, const CActor& actor, const Vector3& motion, const QuickVector<CActor*>& actors) {
    Level* level = const_cast<Level*>(constLevel);
    int found = 0;
    ++level->collisionTest;
    if (actor.IsSolid() && actor.solidKinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, actor.Bounds(), motion);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++lbl_8030A4E0.count;
            if (other->collisionTest == level->collisionTest || other == &actor) {
                ++lbl_8030A508.count;
            } else if (!actor.IsStoppedBy(*other)) {
                ++lbl_8030A508.count;
            } else if (box.Touches(other->Bounds())) {
                Collision collision;
                other->collisionTest = level->collisionTest;
                if (FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(actor, collision, *other, motion) &&
                    (!found || collision < closest)) {
                    closest = collision;

                    SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(&closest, &actor, other, actor.position, motion);
                    found = 1;
                }
            } else {
                ++lbl_8030A508.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestSolidCollisionOnTurn: the closest collision if the actor turns, and the movement that leads to it
int FindClosestSolidCollisionOnTurn__6CLevelCFR10CCollisionR7vector3PC6CActorRC10quaternionRC22CQuickVector_P6CActor_(Level* level, Collision& closest, Vector3& movement, const CActor* actor, const Quaternion& turn, const QuickVector<CActor*>& actors) {
    int found = 0;
    ++level->collisionTest;
    if (actor->IsSolid() && actor->solidKinds && !actor->Has(4)) {
        const Sphere& bounds = actor->Bounds();
        Box box(bounds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++lbl_8030A4E0.count;
            if (other->collisionTest != level->collisionTest && other != actor && actor->IsStoppedBy(*other) && bounds.Touches(other->Bounds())) {
                Collision collision;
                other->collisionTest = level->collisionTest;
                Vector3 local = actor->LocalPosition(other->position);
                Vector3 turned = turn.Rotate(local);
                Vector3 motion = actor->WorldDirection(turned - local);
                if (FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(*actor, collision, *other, motion) &&
                    (!found || collision < closest)) {
                    closest = collision;
                    found = 1;
                    SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3(&closest, actor, other, actor->position, motion);
                    movement = motion;
                }
            } else {
                ++lbl_8030A508.count;
            }
        }
    }
    return found;
}

// CLevel::FindRegions: adds the regions that hold a point to a list
int FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const Level* level, QuickVector<Region*>& regions, const Vector3& point, const Contacts* contacts, const Region* except) {
    int count = 0;
    if (level->limits) {
        FixedVector<Region*, 1000> near;
        const QuickVector<Region*>* candidates;
        if (!contacts) {
            ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(level->collisionGrid, &near, point, 128);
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

int FindRegions__6CLevelCFR20CActorList_7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const Level* level, RegionList* regions, const Vector3& point, const Contacts* contacts, const Region* except) {
    int count = 0;
    if (level->limits) {
        FixedVector<Region*, 1000> near;
        const QuickVector<Region*>* candidates;
        if (!contacts) {
            ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(level->collisionGrid, &near, point, 128);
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
                        fn_80225428(regions, region);
                    }
                } else if (parent->isRegion && parent->active && !Has__20CActorList_7CRegion_FPC7CRegion(regions, parent) &&
                           ContainsPoint__7CRegionCFRC7vector3(parent, point)) {
                    ++count;
                    fn_80225428(regions, parent);
                }
            }
        }
    }
    return count;
}

// CLevel::HandleGhostCollisions: tells an actor about what it touches but what does not stop it
void HandleGhostCollisions__6CLevelFR6CActorRC7vector3RC22CQuickVector_P6CActor_PC6CActor(Level* level, CActor& actor, const Vector3& motion, const QuickVector<CActor*>& actors, const CActor* blocker) {
    ++level->collisionTest;
    if (actor.IsSolid() && (actor.ghostKinds || actor.Has(0x8000))) {
        bool touchesAll = actor.Has(0x8000);
        const CollisionFile* file = actor.collisionFile;
        Box box;
        Enclose__Q212Intersection4CBoxFRC6sphereRC7vector3(&box, actor.Bounds(), motion);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* other = *it;
            ++lbl_8030A4E0.count;
            if (other->collisionTest != level->collisionTest && other != &actor && (other != blocker || touchesAll) &&
                (actor.PassesThrough(*other) || touchesAll) && actor.Notices(*other) && box.Touches(other->Bounds())) {
                other->collisionTest = level->collisionTest;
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
                ++lbl_8030A508.count;
            }
        }
    }
}

void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse(Level* level, CActor& actor, CActor& other, Collision& collision,
                                                                                     CollisionResponse& response) {
    collision.motion = actor.Motion();
    if (other.Notices(actor))
        response.KeepStopping(other.HandleCollisionBy(actor, collision));
    if (actor.Notices(other))
        actor.HandleCollisionWith(other, collision, response);
}

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const Level* constLevel, Collision& closest,
                                                                                                  const CActor* except, int kinds, const Vector3& from,
                                                                                                  const Vector3& to, float radius) {
    Level* level = const_cast<Level*>(constLevel);
    int found = 0;
    ++level->collisionTest;
    if (kinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&box, from, radius, to);
        FixedVector<CActor*, 1000> actors;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, kinds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            ++lbl_8030A4E0.count;
            if (actor->collisionTest != level->collisionTest && actor != except && actor->IsSolid() && actor->IsDamagedBy(kinds) &&
                box.Touches(actor->Bounds())) {
                Collision collision;
                actor->collisionTest = level->collisionTest;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(actor, &collision, from, to, radius) &&
                    (!found || collision < closest)) {
                    closest = collision;
                    found = 1;
                }
            } else {
                ++lbl_8030A508.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestBlockingCollisionFromSphere among the actors of a contact list
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(Level* level, Collision& closest, const ActorContacts* contacts, const CActor* except, int kinds, const Vector3& from,
                const Vector3& to, float radius) {
    ++level->collisionTest;
    int found = 0;
    if (kinds) {
        CActor** next;
        const QuickVector<CActor*>& actors = contacts->actors;
        for (CActor** it = actors.first; it != actors.last; it++) {
            CActor* actor = *it;
            ++lbl_8030A4E0.count;
            if (actor->collisionTest != level->collisionTest && actor != except && actor->IsSolid() && actor->IsDamagedBy(kinds)) {
                Collision collision;
                Collision& result = collision;
                actor->collisionTest = level->collisionTest;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(actor, &result, from, to, radius) &&
                    (!found || result < closest)) {
                    closest = result;
                    found = 1;
                }
            } else {
                ++lbl_8030A508.count;
            }
        }
    }
    return found;
}

// CLevel::FindClosestCollisionFromSphere among the actors near the path
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3fUi(Level* level, Collision& closest, const CActor* except, int kinds, const Vector3& from, const Vector3& to, float radius,
                int flags) {
    ++level->collisionTest;
    int found = 0;
    if (kinds) {
        Box box;
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&box, from, radius, to);
        FixedVector<CActor*, 1000> actors;
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, kinds);
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            ++lbl_8030A4E0.count;
            if (actor->collisionTest != level->collisionTest && actor != except && actor->IsSolid() && actor->IsDamagedBy(kinds) &&
                box.Touches(actor->Bounds())) {
                Collision collision;
                actor->collisionTest = level->collisionTest;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3fUi(actor, &collision, from, to, radius, flags) && (!found || collision < closest)) {
                    closest = collision;
                    found = 1;
                }
            } else {
                ++lbl_8030A508.count;
            }
        }
    }
    return found;
}

// CLevel::DamageInRadius: around an actor or one of its hot points
int DamageActorsWithinRadiusOfActor__6CLevelFPC6CActorRCfRCfRCfRCiiiiiPC6CActor(Level* level, CActor* attacker, const float& radius, const float& nearDamage, const float& farDamage, const int& kinds,
                int damageOthers, int damageAttacker, int hotPoint, int damageKind, const CActor* except) {
    float squaredRadius = radius * radius;
    int damaged = 0;
    Vector3 center;
    if (hotPoint != -1) {
        Matrix4 matrix;
        GetHotPoint__6CActorCFiR7matrix4(attacker, hotPoint, matrix);
        center = matrix.Translation();
    } else {
        center = attacker->position;
    }
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor->active && except != actor && actor->IsAlive() && (actor != attacker ? damageOthers : damageAttacker) &&
            (kinds == 0 || actor->IsDamagedBy(kinds))) {
            Vector3 toCenter;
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
int DamageActorsWithinRadiusOfParticle__6CLevelFPC9CParticleRCfRCfRCfRCiiiiPC6CActor(Level* level, Particle* particle, const float& radius, const float& nearDamage, const float& farDamage, const int& kinds,
                int, int, int damageKind, const CActor* except) {
    float squaredRadius = radius * radius;
    int damaged = 0;
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor->active && except != actor && actor->IsAlive() && (kinds == 0 || actor->IsDamagedBy(kinds))) {
            Vector3 toCenter;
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
void ActivateRumble__6CLevelFffffRC7vector3(Level* level, float strength, float duration, float radius, float falloff, const Vector3& position) {
    float scaled = strength;
    float squaredRadius = radius * radius;
    for (int i = 0; i < PlayerCount__6CLevelCFv(level); ++i) {
        CActor* player = Player__6CLevelCFi(level, i);
        if (LastJoystickId__6CActorCFv(player) <= 7) {
            int isNear = 0;
            if (squaredRadius == 0.0f) {
                isNear = 1;
            } else {
                Vector3 toPlayer;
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
                    fn_8008646C(LastJoystickId__6CActorCFv(player), 0, _g_Game->clock->scale * _g_Game->clock->seconds * scaled, duration);
            }
        }
    }
}

// CLevel::TriggerHistoryEvents
void TriggerHistoryEvents__6CLevelFPCv(Level* level, const void* event) { SendToAll(level, 7, 0, event); }

// CLevel::TriggerAllHistoryEvents
void TriggerAllHistoryEvents__6CLevelFv(Level* level) {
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

// CLevel::PlayPerformanceGroup
void PlayPerformanceGroup__6CLevelFPCc(Level* level, const char* fileName) {
    PerformanceGroups* performances = level->performances;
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
void SetClockFractionOfDay__6CLevelFf(Level* level, float fraction) {
    while (fraction < 0.0f)
        fraction += 1.0f;
    GeneralClock* clock = level->clock;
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
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(Level* level, const ClockTime* before) {
    Vector<CActor*>& actors = level->timedActors;
    for (unsigned int i = 0; i < actors.Count(); ++i) {
        CActor* actor = actors[i];
        actor->HandleEvent(3, 0, before);
        actor->HandleEvent(4, 0, before);
    }
    return;

    // INFERRED (approved exception, see AGENTS.md): never runs. This is the body of the same function in the PS2 game, which visits all actors
    // instead of the list. Retail still reserves the stack of its iterator. Only its place after a `return` is a guess. A port can drop it.
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        actor->HandleEvent(3, 0, before);
        actor->HandleEvent(4, 0, before);
    }
}

// CLevel::UpdateExpensiveTasks
void UpdateExpensiveTasks__6CLevelFf(Level* level, float) {
    if (!level->expensiveTasks.IsEmpty()) {
        ExpensiveTask& entry = level->expensiveTasks.Front();
        int orphan = 0;
        SimpleTask* task = entry.task;
        if (entry.hasOwner && !entry.owner.target)
            orphan = 1;
        else if (!task->done)
            task->Run();
        if (IsFinished(orphan, task)) {
            ExpensiveTask& first = level->expensiveTasks.Front();
            if (first.ownsTask) {
                delete first.task;
                first.task = 0;
            }
            erase__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FPQ26CLevel9CTaskInfo(&level->expensiveTasks, level->expensiveTasks.Begin());
        }
    }
}

// CLevel::AddMenuCamera: a camera that sees all of the level's screen proxy
Camera* AddMenuCamera__6CLevelFv(Level* level) {
    Camera* camera = __ct__7CCameraFv(__nw__FUi(1232));
    SpawnNow(level, camera, 0);
    if (level->screenProxy) {
        CActor* proxy = level->screenProxy;
        float distance = proxy->scale.x * 10.0f;
        const float margin = 30.0f;
        float angle = x_atan__Ff(proxy->scale.x * 0.5f / distance);
        View view;
        view.SetViewport(0, 0, CGame_ScreenWidth(_g_Game), CGame_ScreenHeight(_g_Game));
        view.SetZLimits(1.0f, distance + margin);
        view.SetXFOV(angle + angle);
        camera->SetView(view);
        Vector3 eye = proxy->UnscaledWorldPosition(Vector3(0.0f, 0.0f, distance));
        SetLookAtPoint__7CCameraFRC7vector3RC7vector3(camera, eye, proxy->UnscaledWorldPosition(Vector3(0.0f, 0.0f, 0.0f)));
    } else {
        LogWarning__5CGameFPCce(_g_Game, "No screen proxy in menu level: %s", level->fileName.data);
    }
    camera->farDistance = 10000.0f;
    return camera;
}

Microphone* AddMenuMicrophone__6CLevelFv(Level* level) {
    Microphone* microphone = __ct__11CMicrophoneFPCcPCcPCc(__nw__FUi(624), "[Microphone]", 0, 0);
    clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(&level->microphones);
    AddMicrophone(level->microphones, microphone);
    SpawnNow(level, microphone, 0);
    CActor* proxy = level->screenProxy;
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
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const Level* level, QuickVector<CActor*>& actors, const Box& box, int kinds) {
    switch (kinds) {
    case 8:
        AddPlayers(level, actors, box);
        break;
    case 10:
        AddPlayers(level, actors, box);
        if (!(kinds & 2))
            break;
    case 2:
        actors.Add(level->collision);
        break;
    default:
        ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level->collisionGrid, actors, box, kinds);
        break;
    }
}

// CLevel::HandleEndOfVideoStream
void HandleEndOfVideoStream__6CLevelFv(Level* level) {
    LevelThatLastInstalledHandlerForEndOfVideoStream = 0;
    if (g_pStreamingVideoManager)
        g_pStreamingVideoManager->Notify(0, 0);
    SendToAll(level, 46, 0, 0);
}

// CLevel::SetStandby, also for the levels that belong to it
void fn_80050268(Level* level, int standby) {
    if (!level->isStandby && standby) {
        Game* game = _g_Game;
        if (level->settings.flags & 512) {
            CGame_MoveLevelToStandby(game, level);
        } else {
            level->isStandby = 1;
            int reason = 2048;
            SendToAll(level, 28, 0, &reason);
            Vector<int>& children = level->standbyChildren;
            for (int* it = children.first; it != children.last; ++it) {
                Level* child = FindLevelById__5CGameFi(game, *it);
                if (child)
                    fn_80050268(child, 1);
            }
        }
    }
}

// CLevel::SuppressSounds
void SuppressSounds__6CLevelFi(Level* level, int suppress) {
    if (suppress) {
        SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(level->sounds, 1);
        for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
            if (it.actor->sounds)
                SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(it.actor->sounds, 1);
        }
    } else {
        CSounds_UnSuppressSound(level->sounds);
        for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
            if (it.actor->sounds)
                CSounds_UnSuppressSound(it.actor->sounds);
        }
    }
}

// CLevel::StopSounds
void fn_80050484(Level* level) {
    if (Exists(level->sounds))
        fn_80080DC0(level->sounds);
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        Sounds* sounds = actor->sounds;
        if (sounds) {
            fn_80080DC0(sounds);
            fn_800D6F80(actor);
        }
    }
}
}
