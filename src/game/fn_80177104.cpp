

#include "game/player.hpp"

extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);

static inline void VCall260(CPlayerObject* player, int arg) {
    player->SetMode(arg);
}

static inline void VCall320(void* target, CPlayerObject* player, CActor* arg2) {
    char* vtable = *(char**)((char*)target + 0x260);
    short offset = *(short*)(vtable + 0x320);
    typedef void (*Func)(void*, void*, void*);
    Func func = *(Func*)(vtable + 0x324);
    func((char*)target + offset, player, arg2);
}

}

int CPlayerObject::HandleCollisionFromActor(CActor& arg2, const CCollision& arg3) {
    if ((FollowBehavior__13CJinxedCameraCFv(m_level) & 0x10) != 0) {
        CLevel* cam = m_level;
        void* target = *(void**)((char*)reinterpret_cast<char*>(cam) + 0x3AC);
        VCall320(target, this, &arg2);
    } else {
        int cond = 0;
        int r28 = arg3.m_targetPart;
        int type = 0;
        CActorMode* p144 = m_mode.Get();
        if (p144 != 0) {
            type = p144->m_current;
        }
        if (type == 0x1E) {
            int flag = 1;
            if ((arg2.m_kinds & 0x100) == 0) {
                flag = 0;
            }
            if (flag != 0) {
                if (SurfaceIsWall(arg3.m_contact.m_normal) == 0) {
                    if (r28 == 0) {
                        cond = 1;
                    }
                }
            }
        }
        if (cond != 0) {
            unknown2124 = 1;
            VCall260(this, 1);
        }
    }
    CActor::HandleCollisionFromActor(arg2, arg3);
}
