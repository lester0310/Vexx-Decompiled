#include "game/player.hpp"

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
}

CJinxedCamera* CPlayerObject::GetJinxedCamera() {
    ActorRef* camera = &m_camera;
    if (camera->m_target == 0) {
        CActor* actor = m_level->Camera(0);
        CActor* target;
        if (actor != 0) {
            const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
            const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__13CJinxedCamera;
            int isType = (type == info) ||
                (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
            if (isType == 0) {
                target = 0;
            } else {
                target = actor;
            }
        } else {
            target = 0;
        }
        camera->Link(target);
    }
    return static_cast<CJinxedCamera*>(m_camera.Get());
}
