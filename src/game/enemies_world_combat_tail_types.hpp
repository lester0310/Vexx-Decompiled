#ifndef GAME_ENEMIES_WORLD_COMBAT_TAIL_TYPES_HPP
#define GAME_ENEMIES_WORLD_COMBAT_TAIL_TYPES_HPP
#pragma interface
// Types of enemies_world_combat_tail.cpp: the GameCube side of materials, shadows, dynamic meshes, fog and movies.
// Class and method names come from the PS2 build where it has the class ("PS2" stayed in the names of the GameCube
// classes). INFERRED: a name such as unknown12 only tells the byte offset.
#include "game/materials_textures_types.hpp"

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef float PairedFloat __attribute__((mode(PS)));

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
    void Zero() { x = y = z = 0.0f; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    bool IsLonger(float limit) const { return x * x + y * y + z * z > limit * limit; }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3 operator-() const { return vector3(-x, -y, -z); }
    inline bool Normalize();
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }
inline vector3 operator/(const vector3& a, float s) { return a * (1.0f / s); }

struct vector4 {
    float x, y, z, w;
    vector4() {}
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    void Set(const vector3& v, float d) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = d;
    }
    void Zero() { x = y = z = w = 0.0f; }
    vector4& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
        return *this;
    }
};

struct Matrix {
    union {
        float m[4][4];
        PairedFloat ps[8];
    };
    Matrix() {}
    Matrix(PairedFloat p0, PairedFloat p1, PairedFloat p2, PairedFloat p3, PairedFloat p4, PairedFloat p5, PairedFloat p6,
           PairedFloat p7) {
        ps[0] = p0;
        ps[1] = p1;
        ps[2] = p2;
        ps[3] = p3;
        ps[4] = p4;
        ps[5] = p5;
        ps[6] = p6;
        ps[7] = p7;
    }
    void Identity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] =
            m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    void Move(const vector3& v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    void Translate(const vector3& v) {
        m[3][0] += m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z;
        m[3][1] += m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z;
        m[3][2] += m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z;
        m[3][3] += m[0][3] * v.x + m[1][3] * v.y + m[2][3] * v.z;
    }
};
// The product of two matrices without projection, done with paired singles.
inline Matrix operator*(const Matrix& a, const Matrix& b) {
    return Matrix(
        __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
        __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
        __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
        __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
        __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
        __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
        __builtin_ps_madds0(a.ps[4], b.ps[7],
                            __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
        __builtin_ps_madds0(a.ps[5], b.ps[7],
                            __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7]))));
}
// Turns a direction, without the translation.
inline vector3 Rotate(const Matrix& a, const vector3& v) {
    return vector3(a.m[0][0] * v.x + a.m[1][0] * v.y + a.m[2][0] * v.z, a.m[0][1] * v.x + a.m[1][1] * v.y + a.m[2][1] * v.z,
                   a.m[0][2] * v.x + a.m[1][2] * v.y + a.m[2][2] * v.z);
}
typedef float Mtx34[3][4];

// A packed color: red in the highest byte.
struct color {
    unsigned int value;
    color() {}
    color(unsigned int v) : value(v) {}
};
struct GXColor {
    u8 r, g, b, a;
};
struct GXColorS10 {
    short r, g, b, a;
};

float x_1oversqrt(float) __asm__("x_1oversqrt__Ff");
float x_sqrt(float) __asm__("x_sqrt__Ff");
float x_asin(float) __asm__("x_asin__Ff");
double x_GetTime() __asm__("x_GetTime__Fv");
char* x_strrchr(const char*, int) __asm__("x_strrchr__FPCci");
extern "C" int x_printf__FPCce(const char*, ...);
#define x_printf x_printf__FPCce

inline bool vector3::Normalize() {
    float scale;
    float length = x * x + y * y + z * z;
    if (length >= 1e-7f) {
        scale = x_1oversqrt(length);
        x *= scale;
        y *= scale;
        z *= scale;
        return true;
    }
    float a = x * 1000000.0f;
    float b = y * 1000000.0f;
    float c = z * 1000000.0f;
    length = a * a + b * b + c * c;
    if (length >= 1e-7f) {
        scale = x_1oversqrt(length);
        x = a * scale;
        y = b * scale;
        z = c * scale;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------- Dolphin SDK
struct GXTexObj {
    int words[8];
};
struct GXLightObj {
    int words[16];
};
void GXSetZMode(u8 enable, int func, u8 update) __asm__("GXSetZMode");
void GXSetZCompLoc(u8) __asm__("GXSetZCompLoc");
void GXSetBlendMode(int type, int source, int destination, int operation) __asm__("GXSetBlendMode");
void GXSetAlphaCompare(int, u8, int, int, u8) __asm__("GXSetAlphaCompare");
void GXSetColorUpdate(u8) __asm__("GXSetColorUpdate");
void GXSetAlphaUpdate(u8) __asm__("GXSetAlphaUpdate");
void GXSetPixelFmt(int, int) __asm__("GXSetPixelFmt");
void GXSetCullMode(int) __asm__("GXSetCullMode");
void GXSetNumTexGens(u8) __asm__("GXSetNumTexGens");
void GXSetNumChans(u8) __asm__("GXSetNumChans");
void GXSetNumTevStages(u8) __asm__("GXSetNumTevStages");
void GXSetNumIndStages(u8) __asm__("GXSetDispCopyGamma");
void GXSetTevOrder(int stage, int coord, int map, int channel) __asm__("GXSetTevOrder");
void GXSetTevOp(int stage, int mode) __asm__("GXSetTevOp");
void GXSetTevSwapMode(int stage, int ras, int tex) __asm__("GXSetTevSwapMode");
void GXSetTevSwapModeTable(int table, int, int, int, int) __asm__("GXSetTevSwapModeTable");
void GXSetTevColor(int, GXColor) __asm__("GXSetTevColor");
void GXSetTevColorS10(int, GXColorS10) __asm__("GXSetTevColorS10");
struct TevKColor;
void GXSetTevKColor(int, TevKColor) __asm__("GXSetTevKColor");
void GXSetTevKColorSel(int, int) __asm__("GXSetTevKColorSel");
void GXSetTevKAlphaSel(int, int) __asm__("GXSetTevKAlphaSel");
void GXSetTevColorIn(int, int, int, int, int) __asm__("GXSetTevColorIn");
void GXSetTevAlphaIn(int, int, int, int, int) __asm__("GXSetTevAlphaIn");
void GXSetTevColorOp(int, int, int, int, u8, int) __asm__("GXSetTevColorOp");
void GXSetTevAlphaOp(int, int, int, int, u8, int) __asm__("GXSetTevAlphaOp");
void GXSetTexCoordGen2(int, int, int, uint, u8, uint) __asm__("GXSetTexCoordGen2");
void GXSetChanCtrl(int, u8, int, int, uint, int, int) __asm__("GXSetChanCtrl");
void GXSetChanAmbColor(int, GXColor) __asm__("GXSetChanAmbColor");
void GXSetChanMatColor(int, GXColor) __asm__("GXSetChanMatColor");
void GXInvalidateTexAll() __asm__("GXInvalidateTexAll");
void GXClearVtxDesc() __asm__("GXClearVtxDesc");
void GXSetVtxDesc(int, int) __asm__("GXSetVtxDesc");
void GXSetVtxAttrFmt(int, int, int, int, u8) __asm__("GXSetVtxAttrFmt");
void GXSetArray(int, const void*, u8) __asm__("GXSetArray");
void GXCallDisplayList(const void*, uint) __asm__("GXCallDisplayList");
void GXBegin(int, int, u16) __asm__("GXBegin");
void GXDrawDone() __asm__("GXFlush");
void GXPixModeSync() __asm__("GXPixModeSync");
void GXSetTexCopySrc(u16, u16, u16, u16) __asm__("GXSetTexCopySrc");
void GXSetTexCopyDst(u16, u16, int, u8) __asm__("GXSetTexCopyDst");
void GXCopyTex(void*, u8) __asm__("GXCopyTex");
void GXSetViewport(float, float, float, float, float, float) __asm__("GXSetViewport");
void GXSetScissor(uint, uint, uint, uint) __asm__("GXSetScissor");
void GXSetProjection(const float (*)[4], int) __asm__("GXSetProjection");
void GXLoadPosMtxImm(const void*, uint) __asm__("GXLoadPosMtxImm");
void GXLoadNrmMtxImm(const void*, uint) __asm__("GXLoadNrmMtxImm");
void GXSetCurrentMtx(uint) __asm__("GXSetCurrentMtx");
void GXLoadTexMtxImm(const void*, uint, int) __asm__("GXLoadTexMtxImm");
void GXInitTexObj(GXTexObj*, const void*, u16, u16, int, int, int, u8) __asm__("GXInitTexObj");
void GXInitTexObjLOD(GXTexObj*, int, int, float, float, float, u8, u8, int) __asm__("GXInitTexObjLOD");
void GXLoadTexObj(const GXTexObj*, int) __asm__("GXLoadTexObj");
uint GXGetTexBufferSize(u16, u16, uint, u8, u8) __asm__("GXGetTexBufferSize");
void GXInitLightColor(GXLightObj*, GXColor) __asm__("GXInitLightColor");
void GXInitLightPos(GXLightObj*, float, float, float) __asm__("GXInitLightPos");
void GXInitLightDir(GXLightObj*, float, float, float) __asm__("GXInitLightDir");
void GXInitLightAttnA(GXLightObj*, float, float, float) __asm__("GXInitLightAttnA");
void GXInitLightAttnK(GXLightObj*, float, float, float) __asm__("GXInitLightAttnK");
void GXInitLightSpot(GXLightObj*, float, int) __asm__("GXInitLightSpot");
void GXInitLightDistAttn(GXLightObj*, float, float, int) __asm__("GXInitLightDistAttn");
void GXLoadLightObjImm(const GXLightObj*, int) __asm__("GXLoadLightObjImm");
void C_MTXOrtho(float (*)[4], float, float, float, float, float, float) __asm__("C_MTXOrtho");
void C_MTXLightPerspective(Mtx34, float, float, float, float, float, float) __asm__("C_MTXLightPerspective");
void PSMTXIdentity(void*) __asm__("PSMTXIdentity");
void PSMTXConcat(const void*, const void*, void*) __asm__("PSMTXConcat");
void PSMTXInverse(const void*, void*) __asm__("PSMTXInvXpose");
void PSMTXMultVec(const Matrix*, const vector3*, vector3*) __asm__("PSMTXMultVec");
void PSMTXMultVecSR(const Matrix*, const vector3*, vector3*) __asm__("PSMTXMultVecSR");
int OSDisableInterrupts() __asm__("OSDisableInterrupts");
int OSEnableInterrupts() __asm__("OSEnableInterrupts");
int OSRestoreInterrupts(int) __asm__("OSRestoreInterrupts");
void DCInvalidateRange(void*, uint) __asm__("DCInvalidateRange");
void DCFlushRange(void*, uint) __asm__("DCFlushRange");
void LCEnable() __asm__("LCEnable");
void LCDisable() __asm__("LCDisable");
uint VIGetRetraceCount() __asm__("VIGetRetraceCount");
void VIWaitForRetrace() __asm__("VIWaitForRetrace");
void AIInit(void*) __asm__("AIInit");
typedef void (*AIDCallback)();
AIDCallback AIRegisterDMACallback(AIDCallback) __asm__("AIRegisterDMACallback");
void AIInitDMA(void*, uint) __asm__("AIInitDMA");
void AIStartDMA() __asm__("AIStartDMA");
uint AIGetDMAStartAddr() __asm__("AIGetDMAStartAddr");
int AIGetDSPSampleRate() __asm__("AIGetDSPSampleRate");
struct DVDFileInfo {
    int words[15];
};
typedef void (*DVDCallback)(int result, DVDFileInfo* file);
int DVDOpen(const char*, DVDFileInfo*) __asm__("DVDOpen");
int DVDClose(DVDFileInfo*) __asm__("DVDClose");
int DVDReadAsyncPrio(DVDFileInfo*, void*, int, int, DVDCallback, int) __asm__("DVDReadAsyncPrio");
int DVDCancel(DVDFileInfo*) __asm__("DVDCancel");
void* memset_(void*, int, uint) __asm__("memset");
extern "C" void* memcpy(void*, ...);       // memcpy
int strcmp_(const char*, const char*) __asm__("strcmp");
int THPInit() __asm__("THPInit");
int THPVideoDecode(void*, void*, void*, void*, void*) __asm__("THPVideoDecode");
uint THPAudioDecode(short*, u8*, int) __asm__("THPAudioDecode");
struct THPFrameHeader {
    uint nextSize, previousSize;
    uint sizes[1];              // one for each component
};
struct TevKColor {
    GXColor value;
    TevKColor(const GXColor& color) : value(color) {}
};
struct GXRenderModeObj {
    int mode;
    u16 fbWidth;                // 4
    u16 efbHeight;              // 6
};

// ---------------------------------------------------------------- Engine
extern "C" {
void* __nwa__FUi(uint);
void ignore_arena_count__FRCUi(const uint&);
extern int (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_Seek)(int file, int offset, int origin);
extern int (*_STDIO_Read)(int file, void* to, int size);       // _STDIO_Read
extern int (*_STDIO_Close)(int file);
extern void (*_STDIO_Synchronize)();                                  // called before each movie frame
void ENG_SetConstantColor__Fif(int, float);
void ENG_SendConstantColors__Fi(int);
void VRAM_SetLODBias__Ff(float);
void ENG_SetFogEnable__Fi(int);
void ENG_SetFogMode__Fi(int);
void ENG_SetFogColor__F5color(color);
void ENG_SetFogStart__Ff(float);
void ENG_SetFogEnd__Ff(float);
void ENG_GetViewport__FRiRiRiRi(int*, int*, int*, int*);
void ENG_EndRenderMode__Fv();
void ENG_Set2DClipArea__Fiiii(int, int, int, int);
void ENG_GetProjection__FR7matrix4(float (*)[4]);
void ENG_ClearRenderTarget__Fii(int, int);
int GetLightsNearPoint__13CLightManagerFUiRC7Vector3P7Vector4P7Vector4P7Vector4(int scene, int kind, const vector3& center, vector4* positions, vector4* colors, vector4*);   // the nearest lights
void GC_DRAW_Clear(int);
void ENG_SetGlobalAlpha(float);
int GXRedirectWriteGatherPipe(void*);
void GXRestoreWriteGatherPipe();
}
void VIDEO_GC_EnableTextureCopyFiltering(int) __asm__("VIDEO_GC_EnableTextureCopyFiltering");
GXRenderModeObj* VIDEO_GetRenderMode() __asm__("VIDEO_GetRenderMode");
void ENG_GetResolution(int&, int&) __asm__("ENG_GetResolution__FRiRi");

class view {
public:
    enum system { world, unknown1 };
    char unknown0[440];
    void GetViewport(int&, int&, int&, int&) const __asm__("GetViewport__C4viewRiN31");
    void SetViewport(int, int, int, int) __asm__("SetViewport__4viewiiii");
    void GetYFOV(float&) const __asm__("GetYFOV__C4viewRf");
    void GetXFOV(float&) const __asm__("GetXFOV__C4viewRf");
    void SetXFOV(float) __asm__("SetXFOV__4viewf");
    void GetZLimits(float&, float&) const __asm__("GetZLimits__C4viewRfT1");
    void SetZLimits(float, float) __asm__("SetZLimits__4viewff");
    void SetPixelSize(float) __asm__("SetPixelSize__4viewf");
    void GetPosition(vector3&) const __asm__("GetPosition__C4viewR7vector3");
    void SetPosition(system, const vector3&) __asm__("SetPosition__4viewQ24view6systemRC7vector3");
    void HorizLookAt(system, const vector3&) __asm__("HorizLookAt__4viewFQ24view6systemRC7vector3");
    void GetViewEdges(system, vector3&, vector3&, vector3&, vector3&) const __asm__("GetViewEdges__4viewFQ24view6systemR7vector3R7vector3R7vector3R7vector3");
    void GetW2VMatrix(Matrix&) __asm__("GetW2VMatrix__4viewFR7matrix4");
    void ConvertPoint(system, vector3&, system, const vector3&) __asm__("ConvertPoint__4viewQ24view6systemR7vector3T1RC7vector3");
};
view* ENG_GetActiveView() __asm__("ENG_GetActiveView__Fv");

// Switches and values that override the ones of the level.
struct DrawSettings {
    int unknown0[6];
    int unknown24;
    char unknown28[4];
    int unknown32;
    char unknown36[12];
    int useFog;                 // 48: draw with the fog below
    int copyFog;                // 52: store the fog of the level below
    float fogStart;             // 56
    float fogEnd;               // 60
    float fogDensity;           // 64
    vector3 fogColor;           // 68
    int clearColor;             // 80
    float globalAlpha;          // 84
    int unknown88;
    float unknown92;
    float unknown96;
    float unknown100;
    float unknown104;
    float lightScale1;          // 108
    float lightScale3;          // 112
    float lightScale2;          // 116
};
extern "C" DrawSettings lbl_8030AA38;
struct GameState {
    char unknown0[140];
    float time;                             // 140
    char unknown144[40];
    uint renderFlags;                       // 184
    float alpha;                            // 188
};
#define g_Game ((GameState*)_g_Game)
extern "C" int s_DeferredRenderCalls;                // number of calls of DeferredRender
extern "C" int lbl_802A7E64;                // use the scales of DrawSettings for the ambient light

struct GameOptions {
    int unknown0[7];
    int drawTransparent;                    // 28: do not draw them in every second millisecond
    int useShadows;                         // 32
    int unknown36[10];
};
extern "C" GameOptions Rendering__13DebugSettings;

// ---------------------------------------------------------------- Materials
struct LightTarget;
class CPS2LightManager {
public:
    int unknown0;
    int unknown4;
    int unknown8;
    char unknown12[24];
    vector3 ambient;                        // 36
    int unknown48;
    char unknown52[116];
    // 168: table of virtual functions
    virtual ~CPS2LightManager();
    virtual void unused2();
    virtual void SetLights(int, int);                       // 3
    virtual void SetMeshType(int type, int);                // 4
};
class CGameLightManager : public CPS2LightManager {
public:
    int unknown172;
    CGameLightManager() __asm__("__ct__21CAmbientVolumeManagerFv");
};
class CPS2ShadowManager;
struct LightSet {
    int count;
    GXLightObj lights[4];                   // 4
    int mask;                               // 260
};

// One mesh that waits for the sorted pass. CDeferredClient has the same layout.
struct WaitingMesh {
    WaitingMesh* next;
    int flags;                              // 4
    int chunk;                              // 8
    int fog;                                // 12
    int pass;                               // 16
    short unknown20;
    short order;                            // 22
    const int* mesh;                        // 24: starts with the kind of mesh
    float time;                             // 28
    const CAnimTimer* timer;                // 32
    float alpha;                            // 36
    int lightArguments[2];                  // 40
    int lightType;                          // 48
    int unknown52;
    void (*callback)(int, int);             // 56
    int callbackArguments[2];               // 60
    int unknown68;
    short matrix;                           // 72
    signed char unknown74;
    signed char lightCount;                 // 75
    LightSet* lights;                       // 76
    int unknown80;
    enum { SHOW_THROUGH = 4, SHADOWED = 8, FORCE_DEPTH = 32 };
};

struct LightActor {
    char unknown0[72];
    vector3 position;                       // 72
    void GetPosition(vector3& to) const { to = position; }
};
struct LightLevel {
    char unknown0[364];
    LightActor* player;                     // 364
    char unknown368[96];
    int lights;                             // 464
};
#include "game/gc_material_manager.hpp"
#define g_Materials ((CPS2MaterialManager*)_g_pMaterialManager)

// ---------------------------------------------------------------- Shadows
struct ShadowBounds {
    char unknown0[16];
    float height;                           // 16
};
struct ShadowActor {
    char unknown0[72];
    vector3 position;                       // 72
};
extern "C" const ShadowBounds* Bounds__6CActorCFv(const ShadowActor*);

// The bitmap that the shadow is drawn into.
class ShadowBitmap : public x_bitmap {
public:
    ShadowBitmap() { Reset(); }
    void Reset() __asm__("Reset__8x_bitmapFv");
    void SetupBitmap(int format, int width, int height, int physicalWidth, int physicalHeight, int owned, int size, void* data,
                     int, int, int, int, int) __asm__("sym_x_bitmap_SetupBitmap");
    u16& Flags() { return *(u16*)&unknown26[0]; }
    void* Pixels() const {
        if (hasHeader)
            return (char*)header + header->unknown0;
        return header;
    }
};

// The camera whose shadows are drawn. INFERRED: only the members that SetTarget reads are known.
class CActor;
class ShadowTargetBase {
public:
    char unknown0[50];
    u8 changed;                             // 50
    char unknown51[73];
    void* actor;                            // 124: reference to an actor
    char unknown128[480];
    // 608: table of virtual functions
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
    virtual void Follow(CActor* actor);     // 97
    CActor* GetActor() const;
};
struct ShadowTarget : public ShadowTargetBase {
    int unknown612;
    view from;                              // 616
};
CActor* RefreshReference(void*) __asm__("Refresh__6CActorCFv");
inline CActor* ShadowTargetBase::GetActor() const { return actor ? RefreshReference(actor) : 0; }

class CShadowManager {
public:
    int disabled;                           // 0
    int unknown4;
    void* actor;                            // 8
    int unknown12;
    view light;                             // 16
    ShadowBitmap* bitmap;                   // 456
    int unknown460;
    Matrix worldToLight;                    // 464
    vector3 position;                       // 528
    vector3 target;                         // 540
    char unknown552[488];
    int active;                             // 1040
    char unknown1044[8];
    int width;                              // 1052
    int height;                             // 1056
    int unknown1060;
    float radius;                           // 1064
    float unknown1068;
    float unknown1072;
    char unknown1076[16];
    // 1092: table of virtual functions

    CShadowManager();
    virtual ~CShadowManager();                                                      // 1
    virtual void Begin() = 0;                                                       // 2
    virtual void End() = 0;                                                         // 3
    virtual void unused4();                                                         // 4
    virtual void SetTarget(int, struct ShadowTarget*) = 0;                          // 5
    virtual int WasVisible(void* mesh, const ShadowActor* target) = 0;              // 6
    virtual void CreateBitmap() = 0;                                                // 7
    virtual void DestroyBitmap() = 0;                                               // 8
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11();
    virtual void unused12();
    bool HasTarget() const { return !disabled && actor; }
    void Finish() __asm__("ResetRenderToTexture__14CShadowManagerFv");
    int IsDrawing() const __asm__("IsCollectingShadows__14CShadowManagerFv");
};
#include "game/gc_shadow_manager.hpp"

// ---------------------------------------------------------------- Fog
class CFogManager {
public:
    float start;
    float end;                              // 4
    float density;                          // 8
    float scale;                            // 12
    int unknown16, unknown20, unknown24;
    color fogColor;                         // 28
    int unknown32;
    int unknown36, unknown40;
    int enabled;                            // 44
    int unknown48[5];
    // 68: table of virtual functions

    CFogManager();
    virtual ~CFogManager();                                                         // 1
    virtual void Activate() = 0;                                                      // 2
    virtual void Deactivate() = 0;                                                     // 3
    virtual void SetSphere(int i, float x, float y, float z, float w) = 0;
    virtual void SetPlane(int i, float x, float y, float z, float w) = 0;          // 5
    virtual void SetSphere(int i, const vector4& value) = 0;
    virtual void SetPlane(int i, const vector4& value) = 0;                        // 7
    virtual void SetRange(float start, float end, float density);                   // 8
    virtual void SetColor(color c);                                                 // 9
    virtual void unused10();
    bool IsEnabled() const { return enabled != 0; }
    bool IsActive() const { return unknown32 != 0; }
};
#include "game/ps2_fog_manager.hpp"
extern CFogManager* _g_pFogManager;

// ---------------------------------------------------------------- Sorted transparent faces
struct AlphaTriangle {
    int unknown0;
    vector3 positions[3];                   // 4
    GXColor colors[3];                      // 40
    float textures[3][2];                   // 52
    float textures2[3][2];                  // 76
    vector3 normals[3];                     // 100
    vector3 center;                         // 136
};
struct AlphaEntry {
    AlphaTriangle* triangle;
    int matrix;                             // 4: -1 after it is drawn
    int material;                           // 8
    float alpha;                            // 12
};
struct AlphaSort {
    int depth;
    int entry;                              // 4
};
extern "C" void DRAW_SetL2W__FPC7matrix4PC7matrix4(const Matrix*, int);
class CAlphaManager {
public:
    int count;
    int matrixCount;                        // 4
    int blinking;                           // 8
    int highest;                            // 12
    AlphaEntry entries[2048];               // 16
    Matrix matrices[256];                   // 32784
    AlphaSort* order;                       // 49168
    AlphaSort** sorted;                     // 49172: from the back to the front
    AlphaSort** buckets;                    // 49176
    int depth;                              // 49180
    int level;                              // 49184
    int savedCount[2];                      // 49188
    int savedMatrixCount[2];                // 49196
    // 49204: table of virtual functions
    CAlphaManager() __asm__("__ct__13CAlphaManagerFv");
    virtual void SystemDraw(const matrix4& world);  // 1
    virtual ~CAlphaManager();                       // 2
    int Remaining() const { return count - savedCount[level]; }
};
#include "game/ps2_alpha_manager.hpp"

// ---------------------------------------------------------------- Movies
class CStreamingVideoManager {
public:
    int unknown0;
    int presentMode;                        // 4
    void (*endCallback)(void*);             // 8
    void* callbackData;                     // 12
    int isPlaying;                          // 16
    int isPaused;                           // 20
    float volume;                           // 24
    char filename[264];                     // 28
    int track;                              // 292
    int unknown296;
    // 300: table of virtual functions

    CStreamingVideoManager();
    virtual ~CStreamingVideoManager();                                              // 1
    virtual void unused2(int);
    virtual void SetPresentMode(int mode) __asm__("sym_CStreamingVideoManager_SetPresentMode");     // 3
    virtual void PreRender();                                                       // 4
    virtual void PostRender();                                                      // 5
    virtual void PreGameRender() = 0;                                               // 6
    virtual int PlatformPlay() = 0;                                                 // 7
    virtual int PlatformStop() = 0;                                                 // 8
    virtual int PlatformUpdate() = 0;                                               // 9
    virtual int PlatformPause() = 0;                                                // 10
    virtual int PlatformResume() = 0;                                               // 11
};
#include "game/ps2_streaming_video.hpp"

// The THP movie player (after the sample player of the Dolphin SDK).
struct THPHeader {
    char magic[4];
    uint version;                           // 4
    uint bufferSize;                        // 8
    uint audioMaxSamples;                   // 12
    float frameRate;                        // 16
    uint numFrames;                         // 20
    uint firstFrameSize;                    // 24
    uint movieDataSize;                     // 28
    uint componentInfoOffset;               // 32
    uint offsetDataOffset;                  // 36
    uint movieDataOffset;                   // 40
    uint finalFrameOffset;                  // 44
};
struct THPFrameComponents {
    uint count;
    u8 type[16];                            // 4: 0 video, 1 audio
};
struct THPVideoInfo {
    uint width, height, type;
};
struct THPAudioInfo {
    uint channels, frequency, samples, tracks;
};
struct THPReadBuffer {
    u8* data;
    int frameNumber;                        // 4
    volatile int isValid;                            // 8
};
struct THPAudioBuffer {
    short* buffer;
    short* position;                        // 4
    uint validSamples;                      // 8
};
struct THPPlayer {
    DVDFileInfo file;
    THPHeader header;                       // 60
    THPFrameComponents components;          // 108
    THPVideoInfo video;                     // 128
    THPAudioInfo audio;                     // 140
    void* workBuffer;                       // 156
    int open;                               // 160
    u8 preFetchState;                       // 164
    u8 audioState;                          // 165
    u8 isLoop;                              // 166
    u8 audioExists;                         // 167
    int currentOffset;                      // 168
    int dvdError;                           // 172
    int isReading;                          // 176
    int decodeIndex;                        // 180
    int readIndex;                          // 184
    int readSize;                           // 188
    int readFrames;                         // 192
    float volume;                           // 196
    float targetVolume;                     // 200
    float deltaVolume;                      // 204
    int rampCount;                          // 208
    THPReadBuffer readBuffers[10];          // 212
    u8* textureY;                           // 332
    u8* textureU;                           // 336
    u8* textureV;                           // 340
    int textureFrame;                       // 344
    THPAudioBuffer audioBuffers[3];         // 348
    int audioDecodeIndex;                   // 384
    int audioOutputIndex;                   // 388
};
extern "C" {
extern THPPlayer lbl_8031ED80;
extern u8 s_THPReadBuffer[64];                 // the last bytes that were read
extern short s_THPSoundBuffers[2][320];          // sound buffers
extern int s_THPSoundBufferIndex;                    // the sound buffer in use
extern short* lbl_8031F464;
extern short* lbl_8031F468;
extern u16 lbl_802A7FD8[128];               // volume curve
extern int s_MPEGInitialized;                    // the player is initialized
extern int s_MovieLoaded;                    // a movie is loaded
extern int s_MovieX, s_MovieY;      // position
extern uint s_MovieBufferSize;                   // size of the work memory
extern char* s_pMovieBuffer;                  // work memory
extern int s_DrawResult;                    // the frame that was drawn last
extern int s_StartMovieSound;                    // start the sound after the next frame
extern int s_FrameRetrace;                    // retrace count of the last frame
extern int lbl_802A7FC4;                    // sound track
extern int s_MovieVolume;                    // volume
extern int s_SetVolumePending;                    // the volume has to be set again
extern int s_MovieWidth, s_MovieHeight;      // size
extern int s_THPInitialized;                    // THPPlayer is initialized
extern AIDCallback s_pOldAIDCallback;            // the sound callback before
extern int lbl_802A80E0;                    // sound system
extern int lbl_802A80E4;                    // file
}
#define g_Player lbl_8031ED80

int THPPlayerInit(int audioSystem);
int THPPlayerOpen(const char* name);
int THPPlayerClose();
int THPPlayerMemorySize();
int THPPlayerSetBuffer(u8* memory);
void THPPlayerReadNext();
void THPPlayerReadDone(int result, DVDFileInfo* file);
int THPPlayerPreload(int loop);
int THPPlayerStop();
int THPPlayerDecode(int track);
void THPPlayerMix(short* to, short* from, uint samples);
void THPPlayerSoundCallback();
int THPPlayerSetVolume(int volume, int time);
void THPPlayerQuit();
void THPPlayerStartSound();
void THPPlayerStopSound();
int THPPlayerDecodeVideo(void* data);
int THPPlayerDraw(GXRenderModeObj* mode, int x, int y, int width, int height);
int THPPlayerGetVideoInfo(THPVideoInfo* info);
int THPPlayerGetAudioInfo(THPAudioInfo* info);
float THPPlayerGetFrameRate();
int THPPlayerGetFrameCount();
void THPDrawEnd();
void THPDrawBegin(const GXRenderModeObj* mode);
void THPDrawFrame(void* y, void* u, void* v, short left, short top, short textureWidth, short textureHeight, short width,
                  short height);

void MPEG_Init();
int MPEG_Load(const char* name);
int MPEG_Frame();
void MPEG_Remove();
void MPEG_Unload();
extern "C" void MPEG_SetAudioTrack__Fi(int track);     // SetTrack
void MPEG_GetSize(int* width, int* height);
void MPEG_SetPosition(int x, int y);
void MPEG_SetVolume(int volume);
void MPEG_SetOrigin(int x, int y);

// ---------------------------------------------------------------- Dynamic meshes
void readU32(Iff&, uint*, int) __asm__("readU32__3IffFPUii");
void readU16(Iff&, u16*, int) __asm__("readU16__3IffFPUsi");
int readS32(Iff&, void*, int) __asm__("readMisc__3IffFPvi");
extern "C" {
void ReportSeriousError__5CGameFPCce(void*, const char*, ...);
}
// What the deferred renderer draws of a dynamic mesh. dynamic_mesh.hpp has its fields.
struct DynamicMeshClient {
    void Render(int chunk) const;
};
extern "C" {
void DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(CPS2MaterialManager*, const void* renderer, int material);     // DeferredBegin
void DeferredEnd__16CMaterialManagerFv(CPS2MaterialManager*);                                         // DeferredEnd
void BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(CPS2MaterialManager*, LightSet* lights, const Matrix* world, int type);
void ActivateLights__19CPS2MaterialManagerFiPvii(CPS2MaterialManager*, int unused, LightSet* lights, int, int type);
void GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(CPS2MaterialManager*, const Matrix* world, Matrix* result);
void RenderDeferredMaterial__19CPS2MaterialManagerFiii(CPS2MaterialManager*, int material, int transparent, int pass);
void RenderDeferredBucket__FPv(const void* mesh);
void RenderWaterSurface__FPv(const void* mesh);
extern uint lbl_80288E08;                 // the number of the position matrix: the first of kPositionMatrices
extern int s_TexMatrixNumbers[10];                    // GX_TEXMTX0 to GX_TEXMTX9; the last is for the shadow
void SetShadowTextureMatrix__17CPS2ShadowManagerFPC7matrix4(CPS2ShadowManager*, const Matrix* world);
void SetupShadowLight__17CPS2ShadowManagerFv(CPS2ShadowManager*);
}
#endif
