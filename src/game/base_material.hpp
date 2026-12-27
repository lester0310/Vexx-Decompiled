#ifndef GAME_BASE_MATERIAL_HPP
#define GAME_BASE_MATERIAL_HPP
// CBaseRenderStage and CBaseMaterial: how the triangles of a mesh are drawn. MaterialManager.cpp writes the class tables.
// materials_textures_types.hpp includes this after CBaseTextureStage.
#pragma interface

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
    virtual void DoNothing() = 0;                                             // 4

    int GetTextureIndex(int i) const;
    CBaseTextureStage* TextureStage(int i) const;
    inline void SetTextureIndex(int i, int texture);
    void SetStageCount(int count);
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
    void AddReference();
    void SetTextureIndex(int stage, int i, int texture);
    CBaseRenderStage* Stage(int i) const;
    bool HasBlendMode(int mode) const;
    bool HasFlag(uint mask) const;
};

// Retail has no separate copies of these functions
#pragma interface "base_material_inlines"
inline int CBaseRenderStage::GetTextureIndex(int i) const {
    if (i >= 0 && i < stageCount && stages)
        return stages[i].texture;
    return -1;
}
inline CBaseTextureStage* CBaseRenderStage::TextureStage(int i) const { if (i >= 0 && i < stageCount && stages) return &stages[i]; return 0; }
inline void CBaseRenderStage::SetStageCount(int count) {
    if (count > stageCount) {
        CBaseTextureStage* larger = new CBaseTextureStage[count];
        if (stages)
            copy_P17CBaseTextureStage_P17CBaseTextureStage___5x_stdFP17CBaseTextureStageP17CBaseTextureStageP17CBaseTextureStage(stages, stages + stageCount, larger);
        delete[] stages;
        stages = larger;
    }
    stageCount = count;
}
inline void CBaseMaterial::AddReference() {
    killTime = -1;
    ++references;
}
inline CBaseRenderStage* CBaseMaterial::Stage(int i) const {
    return i < stageCount ? stages[i] : 0;
}
inline bool CBaseMaterial::HasBlendMode(int mode) const { return blendMode == mode; }
inline bool CBaseMaterial::HasFlag(uint mask) const { return (flags & mask) != 0; }
#pragma interface

#endif
