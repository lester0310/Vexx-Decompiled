// 0x8018409C: Drop carried object gently in place

#include "game/player.hpp"

struct ActorIterator
{
    const void *node;
};

extern "C" {
extern const float lbl_8027C1B0;

ActorIterator safe_begin(void *list);
ActorIterator safe_end(void *list);
void *safe_actor(const ActorIterator *it);
int safe_contains(void *region, const void *point);

}

int CPlayerObject::PointIsWithinSameFluidRegionAsPlayer(const vector3& arg) const {
    int found = 0;
    CActorAssociates* listBase = m_associates.Get();
    char *list = 0;
    if (listBase != 0)
        list = (char *)listBase + 0x3C;

    if (list != 0) {
        ActorIterator it = safe_begin(list);
        while (!found) {
            ActorIterator end = safe_end(list);
            bool more = it.node != end.node;
            if (!more)
                break;            void *actor = safe_actor(&it);
            if (actor != 0) {
                void *info = *(void **)((char *)actor + 0x118);
                float v;
                if (info != 0)
                    v = *(float *)((char *)info + 0x18);
                else
                    v = lbl_8027C1B0;
                if (v > lbl_8027C1B0 && safe_contains(actor, &arg) != 0)
                    found = 1;
            }
            it.node = *(const void **)it.node;
        }
    }
    return found;
}
