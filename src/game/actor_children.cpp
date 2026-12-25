// CActor: parents and children.
#include "game/actor.hpp"

// A mesh of kind 2. INFERRED: the name.
struct CSkeletonMesh : CMesh {
    void* m_methods;      // 88
    char* m_resource;     // 92: the skeleton is at 80
};

extern "C" {
void pushChild(CActorSiblings*, CActor*);
CActorSiblings::iterator eraseChild(CActorSiblings*, CActor*, int, ...);
}

void CActor::AttachChild(CActor* child) {
    pushChild(&m_children, child);
    child->m_parent = this;
}

void CActor::AttachAdministrativeChild(CActor* child) {
    pushChild(&m_children, child);
    child->m_administrativeParent = this;
}

void CActor::DetachChild(CActor* child) {
    eraseChild(&m_children, child, 0);
    child->m_administrativeParent = child->m_parent = 0;
}

void CActor::AddChild(CActor* child) {
    if (m_level) m_level->SpawnActor(child, this);
    else {
        pushChild(&m_children, child);
        child->m_parent = this;
    }
}

void CActor::fn_800D29F4(CActor* child) {
    if (m_level) m_level->RemoveActor(child);
    else {
        eraseChild(&m_children, child, 0);
        child->m_administrativeParent = child->m_parent = 0;
    }
}

CActor* CActor::fn_800D2A54(unsigned int index) {
    CActorSiblings::iterator it = m_children.begin();
    while (index && it != m_children.end()) {
        it.m_actor = static_cast<CActorSiblingLinks*>(it.m_actor)->m_next;
        --index;
    }
    return it.m_actor;
}

void CActor::HandleHey(CActor&, CActor*, const char*, float) {}

CMesh* CActor::Mesh() {
    if (m_geometry) return m_geometry->m_mesh;
    return 0;
}

const CMesh* CActor::Mesh() const {
    return m_geometry ? m_geometry->m_mesh : 0;
}

const void* CActor::Skeleton() const {
    CGeometry* geometry = m_geometry;
    const void* result = 0;
    CMesh* mesh = geometry ? geometry->m_mesh : 0;
    if (mesh && mesh->m_kind == 2) {
        CMesh* current = m_geometry ? m_geometry->m_mesh : 0;
        result = static_cast<CSkeletonMesh*>(current)->m_resource + 80;
    }
    return result;
}

CActor* CActor::RootOwner() const {
    const CActor* actor = this;
    while (actor->m_parent) actor = actor->m_parent;
    return const_cast<CActor*>(actor);
}
