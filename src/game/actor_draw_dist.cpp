// CActor: the distance up to which the actor is drawn with full strength.
#include "game/actor.hpp"

extern "C" {
void AddActor__17CActorRenderGridsFR6CActorRPCv(void*, CActor*, const void*&);
void RemoveActor__17CActorRenderGridsFR6CActorRPCv(void*, CActor*, const void*&);
}

static inline int IsRendered(const CActor* actor) {
    int result = 0;
    if (actor->HasSetting(CActor::kIsRendered) && actor->m_isActive) result = 1;
    return result;
}

void CActor::fn_800D6C58(float distance) {
    m_normalDrawDistance = distance;
    if (m_level && IsRendered(this) && !m_parent && !m_administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
    else if (m_renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(m_level->m_renderGrids, this, m_renderPlace);
}
