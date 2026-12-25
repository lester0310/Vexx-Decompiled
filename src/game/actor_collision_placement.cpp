// CActor: its places in the grids of the level, animation speed, materials and small virtual functions.
#include "game/actor.hpp"

struct fcolor3 {
    int words[3];
};
struct MaterialChange {
    int m_material;
    float m_value;
    MaterialChange();
};
// The part of the method table of CMesh that this file needs
struct MeshMethod {
    short m_adjustment, m_index;
    int (*m_function)(void*, const char*);
};
struct MeshWithMethods : CMesh {
    char* m_methods;  // 88
    MeshMethod* MaterialIndex() const { return reinterpret_cast<MeshMethod*>(m_methods + 96); }
};

extern const float lbl_80267CAC, lbl_80267CB0, lbl_80267CB8;
inline MaterialChange::MaterialChange() : m_material(0), m_value(lbl_80267CB0) {}

extern "C" {
void RemoveActor__17CActorUpdateGridsFR6CActorRPCv(void*, CActor*, const void*&);
void RemoveActor__17CActorRenderGridsFR6CActorRPCv(void*, CActor*, const void*&);
void RemoveActor__20CActorCollisionGridsFR6CActorRPCv(void*, CActor*, const void*&);
void AddActor__17CActorRenderGridsFR6CActorRPCv(void*, CActor*, const void*&);
void AddActor__20CActorCollisionGridsFR6CActorRPCv(void*, CActor*, const void*&);
MaterialChange* Find__16CMaterialChangesFi(void*, int);
void Add__14CActorDrawInfoFRC15CMaterialChange(CActorDrawInfo*, const MaterialChange&);
extern fcolor3 lbl_80309F78;
extern int lbl_80309F84;
void fn_8023F274(fcolor3*, int);
}

static inline int IsRendered(const CActor* actor) {
    int result = 0;
    if (actor->HasSetting(CActor::kIsRendered) && actor->m_isActive) result = 1;
    return result;
}
static inline CMesh* MeshOf(const CActor* actor) {
    if (actor->m_geometry) return actor->m_geometry->Mesh();
    return 0;
}

void CActor::RemoveUpdateGridPlacement() {
    if (m_updatePlace) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
}

void CActor::RemoveRenderGridPlacement() {
    if (m_renderPlace) RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}

void CActor::SetCollisionGridPlacement() {
    if (m_level && m_collision.IsSet())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
    else if (m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
}

void CActor::fn_800D6450(int renderOrder) {
    m_renderOrder = renderOrder;
    SetRenderGridPlacement();
}

void CActor::SetRenderGridPlacement() {
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}

void CActor::fn_800D6524() {
    if (m_collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(m_level->m_collisionGrids, this, m_collisionPlace);
    if (m_renderPlace) RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    if (m_updatePlace) RemoveActor__17CActorUpdateGridsFR6CActorRPCv(m_level->m_updateGrids, this, m_updatePlace);
}

void CActor::SetAnimationMultiplier(float multiplier) {
    if (m_geometry) m_geometry->SetAnimationMultiplier(multiplier);
}

float CActor::AnimationMultiplier() const {
    if (m_geometry) return m_geometry->AnimationMultiplier();
    return lbl_80267CAC;
}

int CActor::MaterialIndex(const char* name) const {
    MeshWithMethods* mesh = static_cast<MeshWithMethods*>(m_geometry ? m_geometry->m_mesh : 0);
    if (!mesh) return -1;
    return mesh->MaterialIndex()->m_function(reinterpret_cast<char*>(mesh) + mesh->MaterialIndex()->m_adjustment, name);
}

void CActor::SetMaterialVisibility(int material, float visibility) {
    if (material < 0) return;
    int isNew = 1;
    if (m_drawInfo.IsSet() && m_drawInfo->m_materialChanges) {
        MaterialChange* change = Find__16CMaterialChangesFi(m_drawInfo->m_materialChanges, material);
        if (change) {
            change->m_value = visibility;
            isNew = 0;
        }
    }
    if (isNew) {
        if (!m_drawInfo.Get()) AddDrawInfo();
        MaterialChange change;
        change.m_material = material;
        change.m_value = visibility;
        Add__14CActorDrawInfoFRC15CMaterialChange(m_drawInfo.Get(), change);
    }
}

void CActor::SetMaterialPlayAndHoldAtFrame(int material, int frame) {
    if (MeshOf(this)) MeshOf(this)->SetMaterialPlayAndHoldAtFrame(material, frame);
}

float CActor::Strength() const { return lbl_80267CB8; }
void CActor::SetStrength(float) {}

fcolor3 CActor::Color() const {
    if (!lbl_80309F84) {
        fn_8023F274(&lbl_80309F78, 0);
        lbl_80309F84 = 1;
    }
    return lbl_80309F78;
}
void CActor::SetColor(const fcolor3&) {}

const CBounds* CActor::Bounds() const {
    const CBounds* result = 0;
    if (m_typeInfo) result = &m_typeInfo->m_bounds;
    return result;
}
