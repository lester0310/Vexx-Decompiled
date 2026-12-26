#include "game/player.hpp"

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__14CBlendedCamera;
}

static inline CJinxedCamera* FindCamera(CPlayerObject* player) {
    ActorRef* camera = &player->m_camera;
    if (camera->m_target == 0) {
        CActor* actor = player->m_level->Camera(0);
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
    return static_cast<CJinxedCamera*>(player->m_camera.Get());
}

CJinxedCamera* CPlayerObject::GetBlendedCamera() {
    CJinxedCamera* camera = FindCamera(this);
    if (camera != 0) {
        const CActor::dynamic_cast_info_type* info = camera->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__14CBlendedCamera;
        int isType = (type == info) ||
            (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
        if (isType != 0) {
            return camera;
        }
    }
    return 0;
}
