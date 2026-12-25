// CActor: creation, and the loading of its geometry.
#include "game/actor.hpp"

extern "C" {
void SetHistoryItem__12CHistoryItemFUi(int* history, unsigned int item);
void clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(int* list);
extern void (*_STDIO_Synchronize)();
CGeometry* __ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(void*, CActor*, const char*, const char*);
int ActorCanSkipTurningCollisions__FRC6CActor(const CActor*);
}

void CActor::SetDefaultHistory(unsigned int item) {
    if (!m_specialties.Get()) AddSpecialties();
    SetHistoryItem__12CHistoryItemFUi(m_specialties->m_defaultHistory, item);
}

CActor* CActor::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CActor(name, className, geometryFileName);
}

void CActor::HandlePortalCrossed(CPortal*, CActor*) {
    int hasAssociates = m_associates.IsSet();
    if (hasAssociates)
        clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(m_associates->m_regions);
}

void CActor::HandleImpendingPortalCrossing(CPortal*) {
    EndFollowingParticles();
}

CActor* CActor::DrivingMachinePart() const {
    if (m_connections.Get()) return m_connections->m_drivingMachinePart.Get();
    return 0;
}

void CActor::LoadGeometry(const char* fileName, int waits) {
    if (!fileName || !*fileName) return;
    UnloadGeometry();
    const char* streamFiles = m_typeInfo ? m_typeInfo->unknown76 : 0;
    fn_800D18A0(__ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(
        CGeometry::operator new(56), this, fileName, streamFiles));
    if (waits)
        while (!ResourcesAreLoaded()) _STDIO_Synchronize();
}

void CActor::UnloadGeometry() {
    if (m_geometry) {
        RemoveComplexCollisionGeometry();
        fn_800D18A0(0);
    }
}

int CActor::ResourcesAreLoaded() const {
    if (m_geometry) return m_geometry->m_isLoaded;
    return !*GeometryFileName();
}

void CActor::RemoveComplexCollisionGeometry() {
    int hasCollision = m_collision.IsSet();
    if (hasCollision) {
        for (int i = m_collision->m_parts.Size() - 1; i >= 0; --i)
            if (m_collision->m_parts.At(i)->m_info.m_kind == 4) m_collision->RemovePart(i);
        RefreshCollisionGeometry();
        RefreshWorldSphere();
    }
}

void CActor::HandleMeshLoaded(CGeometry* geometry) {
    fn_800D18A0(geometry);
    if (Mesh()) {
        const CBounds* bounds = Bounds();
        if (bounds) Mesh()->SetBounds(&bounds->m_center);
    }
    AddComplexCollisionGeometry();
    if (ActorCanSkipTurningCollisions__FRC6CActor(this)) m_privateSettings |= 4;
    CreateMeshHotPoints();
}

void CActor::HandleAnimationsLoaded(CGeometry* geometry) {
    fn_800D18A0(geometry);
    CreateAnimationTransitions();
    LoadMorphExpressions();
}

void CActor::HandleAllResourcesLoaded(CGeometry* geometry) {
    fn_800D18A0(geometry);
    fn_800D6524();
    RefreshCollisionGeometry();
    RefreshWorldSphere();
    SetGridPlacements();
}

void CActor::ForceRefresh() {
    m_oldParts |= kEveryPart;
}
