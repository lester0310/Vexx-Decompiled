#ifndef GAME_MATERIAL_MANAGER_HPP
#define GAME_MATERIAL_MANAGER_HPP
// CMaterialManager: all materials, textures and shaders of the game. MaterialManager.cpp writes the class table.
// materials_textures_types.hpp includes this after the classes that it holds.
#pragma interface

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

    void KillMaterial(int material);
    void KillTexture(int texture);
    static void KillShader(int shader, CShaders& list);
};

// Retail has no separate copies of these functions
#pragma interface "material_manager_inlines"
inline void CMaterialManager::KillMaterial(int material) {
    delete materials[material];
    materials[material] = 0;
    while (materialCount > 0 && !materials[materialCount - 1])
        --materialCount;
}
inline void CMaterialManager::KillTexture(int texture) {
    delete textures[texture];
    textures[texture] = 0;
    while (textureCount > 0 && !textures[textureCount - 1])
        --textureCount;
}
inline void CMaterialManager::KillShader(int shader, CShaders& list) {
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
#pragma interface

#endif
