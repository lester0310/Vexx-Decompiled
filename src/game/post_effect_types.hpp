#ifndef GAME_POST_EFFECT_TYPES_HPP
#define GAME_POST_EFFECT_TYPES_HPP
// What ShimmerEffect.cpp and SnapshotEffect.cpp share.
// The virtual tables are linked from the retail data section, not emitted here.
#pragma interface

struct vector3 {
    float x, y, z;
};

// One entry of a virtual table; entry 0 is unused.
struct VirtualEntry {
    short adjust;
    short index;
    void (*function)();
};
// Calls entry `slot` of the table on `object`.
#define VIRTUAL_CALL(Type, object, table, slot) \
    reinterpret_cast<Type>((table)[slot].function)(reinterpret_cast<char*>(object) + (table)[slot].adjust

typedef void* (*GetCall)(void*);
struct x_bitmap;
struct x_material;
typedef x_material* (*AddMaterialCall)(void*, x_bitmap*, int, int);
typedef void (*DrawCall)(void*, x_bitmap*);

class CLevel;
struct view;

extern "C" {
void Reset__8x_bitmapFv(x_bitmap*);
int VRAM_GetRenderTargetBitmapFormat__Fv();
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(x_bitmap*, int format, int width, int height);
void VRAM_RegisterRenderTarget__FR8x_bitmapi(x_bitmap*, int);
void VRAM_UnRegisterRenderTarget(x_bitmap*) __asm__("UNREF__FRCQ25x_std84vector_");
x_bitmap* ENG_GetRenderTarget__Fv();
void ENG_ClearRenderTarget__Fii(int, int);
void ENG_BeginRenderMode__Fv();
void ENG_SetRenderTarget__FP8x_bitmap(x_bitmap*);
void GetZLimits__C4viewRfT1(const view*, float& nearest, float& farthest);
void SetZLimits__4viewff(view*, float nearest, float farthest);
void SetMemory__15CParticleSystemFP21CParticleSystemMemory(void*, void*);
void KillAll__15CParticleSystemFv(void*);
void DeleteMaterial(void*, x_material*) __asm__("CMaterialManager__DeleteMaterial");
}

struct x_bitmap {
    int words[8];
    x_bitmap() { Reset__8x_bitmapFv(this); }
    ~x_bitmap();
};


// CPostProcessing::CEffect
struct Effect {
    int unknown0[2];
    unsigned int state;             // 8
    int unknown12[5];
    Effect(const char* name);
    virtual ~Effect();              // table at 32
    virtual void Update();
    virtual void Begin();
    virtual void End();
    virtual int IsReady();
};

// Makes and frees the bitmap an effect draws to when it was not given one.
inline void makeBitmap(x_bitmap*& bitmap, int& ownsBitmap) {
    ownsBitmap = 1;
    bitmap = new x_bitmap;
    SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(bitmap, VRAM_GetRenderTargetBitmapFormat__Fv(), 256, 256);
    VRAM_RegisterRenderTarget__FR8x_bitmapi(bitmap, 0);
}
inline void freeBitmap(x_bitmap*& bitmap, int& ownsBitmap) {
    if (bitmap && ownsBitmap) {
        VRAM_UnRegisterRenderTarget(bitmap);
        delete bitmap;
        bitmap = 0;
        ownsBitmap = 0;
    }
}
#endif
