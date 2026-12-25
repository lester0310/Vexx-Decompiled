struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A194; // 0.0f
extern const float lbl_8027A198; // 0.2f

void AddPhysics__6CActorFv(void* self);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void* sub, int arg);

void LedgePullupAdvance__13CPlayerObjectFR6CActorf(char* self) {
    Vec3 v;
    float zero = lbl_8027A194;
    Vec3* p = &v;
    v.x = zero;
    p->y = zero;
    p->z = zero;

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    *(Vec3*)(*(char**)(self + 0x114) + 0x1C) = v;

    char* mode = *(char**)(self + 0x144);
    float modeTime;
    float tmp;
    if (mode != 0) { tmp = *(float*)(mode + 0x10); modeTime = tmp; } else { modeTime = zero; }
    typedef void (*VFn)(void*, int);
    tmp = modeTime;
    if (tmp > lbl_8027A198 && *(int*)(self + 0xBC0) != 0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 30);

        ForwardInWorld__6CActorCFv(&v, self);
        v.x = -v.x * *(float*)(self + 0x434);
        v.y = *(float*)(self + 0x438);
        v.z = -v.z * *(float*)(self + 0x43C);

        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        *(Vec3*)(*(char**)(self + 0x114) + 0x1C) = v;
    } else if (*(int*)(self + 0xA34) != 0) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self + 0x530, 7) != 0) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 24);
        } else {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        }
    }
}
}
