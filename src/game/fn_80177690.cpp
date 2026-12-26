

#include "game/player.hpp"

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
int FollowBehavior__13CJinxedCameraCFv(void*);
int CanGoToFirstPerson__13CJinxedCameraFv(void*);

static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}

static inline int GetMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_current;
}

}

int CPlayerObject::CanGoToFirstPersonMode() {
    int ret = 0;
    CActor* cam = m_level->Camera(0);
    CActor* target;
    if (cam != 0) {
        const CActor::dynamic_cast_info_type* info = cam->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* targetType = &m_dynamic_cast_info__13CJinxedCamera;
        int isType = (targetType == info) ||
            (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(targetType, info->m_parent) != 0);
        if (isType == 0) {
            target = 0;
        } else {
            target = cam;
        }
    } else {
        target = 0;
    }
    cam = target;
    if (cam != 0) {
        ret = 0;
        if (GetMode(this) == 1 ||
            GetMode(this) == 0x3F ||
            GetMode(this) == 0x34 ||
            GetMode(this) == 0x35) {
            if ((FollowBehavior__13CJinxedCameraCFv(m_level) & 0x10) == 0) {
                if (CanGoToFirstPerson__13CJinxedCameraFv(cam) != 0) {
                    if ((FollowBehavior__13CJinxedCameraCFv(m_level) & 0x2) == 0) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
}
