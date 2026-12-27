#ifndef GAME_GC_MATERIAL_MANAGER_HPP
#define GAME_GC_MATERIAL_MANAGER_HPP
// CPS2MaterialManager and its textures, stages and materials: the GameCube forms of the shared material classes ("PS2" stayed in the names). Class
// and function names are from the PS2 build; INFERRED: the names of the fields.
// A header of its own, without #pragma interface: so the compiler makes the four method tables in GC_MaterialManager.cpp. For the same reason the
// classes have no inline members and no constructor that sets a member: the compiler would write them out there. GC_MaterialManager.cpp has them as
// free functions. Included by enemies_world_combat_tail_types.hpp, which has the types that it needs.

class CPS2Texture : public CBaseTexture {
public:
    CPS2Texture();  // not defined: Construct in GC_MaterialManager.cpp
    virtual ~CPS2Texture();                                                                // 1
    virtual void Activate(int stage, float time, const CAnimTimer* timer, int isBlended);  // 3

    int distortion;  // 44: the texture of the water distortion
};
class CPS2RenderStage : public CBaseRenderStage {
public:
    virtual ~CPS2RenderStage();                                                              // 1
    virtual void DoNothing();                                                                  // 4
    virtual void Activate(float time, const CAnimTimer* timer, int blendMode, float alpha);  // 5

    int distortion;  // 20
};
class CPS2Material : public CBaseMaterial {
public:
    CPS2Material();  // not defined: Construct in GC_MaterialManager.cpp
    virtual ~CPS2Material();                                                                        // 1
    virtual void Activate(int stage, float time, const CAnimTimer* timer);                          // 2
    virtual void Load(Iff& iff, int index, int textureCount, const int* textures, mesh_type type);  // 4
    virtual CBaseRenderStage* CreateRenderStage();                                                  // 6
    void SetAlphaTest(u8 alpha);
};
class CPS2MaterialManager : public CMaterialManager {
public:
    CPS2MaterialManager();
    virtual ~CPS2MaterialManager();                                                                         // 1
    virtual int NewMaterialFromBitmap(x_bitmap* bitmap, x_bitmap* second, MaterialFromBitmapType type);     // 4
    virtual void ActivateMaterial(int material, int stage, float time, const CAnimTimer* timer);            // 10
    virtual void DeferredRender(int opaque, int transparent);                                               // 13
    virtual int Light(const matrix4* world, mesh_type type, vector4* positions, vector4* colors);           // 14
    virtual int CreateNewMaterial();                                                                        // 17
    virtual CBaseTexture* CreateNewTexture(CMeshResource* resource);                                        // 18
    virtual uint64 GetStaticDistortionWaterSUID();                                                          // 19
    void SetMaterialAlpha(int material, float value);
    void SetupLights(const Matrix* world, int type);

    float alpha;              // 12624
    int alphaChanged;         // 12628
    int shadowed;             // 12632
    int unknown12636;
    LightSet* currentLights;  // 12640
    int deferred;             // 12644
    int vertexFormat;         // 12648
    int unknown12652;
};

#endif
