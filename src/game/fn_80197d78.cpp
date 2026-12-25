#include "game/player.hpp"

extern "C" {
int fn_801983CC(CPlayerObject*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

}

void CPlayerObject::HandleCreatureAttacked(CPlayerAttack::PlayerAttackType mode, CCreature* actor, int flag) {
    switch (mode) {
    case 1: {
        unknown1380 = mode;
        if (fn_801983CC(this) == 0) {
            ActorRef* sp = &m_target;
            void* target;
            if (flag == 0 || (*(int*)(reinterpret_cast<char*>(actor) + 0x268) & 0x100) == 0) {
                target = 0;
            } else {
                int b = 1;
                if ((*(unsigned int*)(reinterpret_cast<char*>(actor) + 0x34) & 0x40) == 0)
                    b = 0;
                if (b != 0)
                    target = 0;
                else
                    target = actor;
            }
            link__t8safe_ptr1Z6CActorP6CActor(sp, target);
        }
        break;
    }
    case 2:
        *(int*)(unknown1384) = 1;
        break;
    case 3:
        *(int*)(reinterpret_cast<char*>(this) + 0x56c) = 1;
        break;
    }
}
