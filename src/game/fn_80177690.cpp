struct PlayerSub {
    int mode;
};

struct Player {
    char pad[0x58];
    void* level;
    char pad2[0x144 - 0x5C];
    PlayerSub* sub;

    inline bool IsNull() const {
        return sub == 0;
    }

    inline int GetMode() const {
        return IsNull() ? 0 : sub->mode;
    }
};

extern const void* m_dynamic_cast_info__13CJinxedCamera;

extern "C" {
void* Camera__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
int CanGoToFirstPerson__13CJinxedCameraFv(void*);

int CanGoToFirstPersonMode__13CPlayerObjectFv(Player* self) {
    int ret = 0;
    void* cam = Camera__6CLevelCFi(self->level, 0);
    void* target;
    if (cam != 0) {
        char* vtable = *(char**)((char*)cam + 0x260);
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)cam + offset);
        const void* targetType = &m_dynamic_cast_info__13CJinxedCamera;
        int isType = (targetType == ti) ||
            (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0);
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
        if (self->GetMode() == 1 ||
            self->GetMode() == 0x3F ||
            self->GetMode() == 0x34 ||
            self->GetMode() == 0x35) {
            if ((FollowBehavior__13CJinxedCameraCFv(self->level) & 0x10) == 0) {
                if (CanGoToFirstPerson__13CJinxedCameraFv(cam) != 0) {
                    if ((FollowBehavior__13CJinxedCameraCFv(self->level) & 0x2) == 0) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
}