
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* lbl_802A7BC8;
extern void* lbl_802A7BCC;
extern const float lbl_80281550; // 0.0f

void SetActive__6CActorFi(void* actor, int active);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int flag);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void ResetTargets__10CGeneralAiFv(void* self);

void TransformBackIntoMummy__Q26Bosses10CMummyBallFv(char* self) {
    SetActive__6CActorFi(*(void**)(self + 0x588), 1);
    SetPosition__6CActorFRC7vector3(*(void**)(self + 0x588), (const Vec3*)(self + 0x48));

    typedef void (*VFn1)(void*, int);
    typedef void (*VFn4)(void*, int, void*, void*);
    typedef void (*VFnF)(void*, float);

    {
        char* child = *(char**)(self + 0x588);
        char* vt = *(char**)(child + 0x260);
        ((VFn1)*(void**)(vt + 0x264))(child + *(short*)(vt + 0x260), 20);
    }

    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(*(void**)(self + 0x588), 0x00200000);

    char* child = *(char**)(self + 0x588);
    *(unsigned char*)(child + 0x32) |= 2;
    Vec3 tmp;
    if (*(int*)(child + 0xF4) != 0) {
        *(int*)(child + 0xF4) = 0;
        BuildAngles__15CSchizoRotationFRC10quaternion(&tmp, child + 0xF8);
        { int* d_ = (int*)(child + 0x108); int a_ = ((int*)&tmp)[0]; int b_ = ((int*)&tmp)[1]; int c_ = ((int*)&tmp)[2]; d_[0] = a_; d_[1] = b_; d_[2] = c_; }
    }

    Vec3* childRot = (Vec3*)(child + 0x108);
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&tmp, self + 0xF8);
    } else {
        { const int* s_ = (const int*)(self + 0x108); ((int*)&tmp)[0] = s_[0]; ((int*)&tmp)[1] = s_[1]; ((int*)&tmp)[2] = s_[2]; }
    }
    childRot->y = tmp.y;

    {
        char* c = *(char**)(self + 0x588);
        char* vt = *(char**)(c + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(c + *(short*)(vt + 0x68), 6, c, lbl_802A7BC8);
    }
    {
        char* vt = *(char**)(self + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 6, self, lbl_802A7BCC);
    }
    {
        char* vt = *(char**)(self + 0x260);
        ((VFn1)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 0);
    }
    {
        char* vt = *(char**)(self + 0x260);
        ((VFnF)*(void**)(vt + 0x3AC))(self + *(short*)(vt + 0x3A8), lbl_80281550);
    }

    ResetTargets__10CGeneralAiFv(self);
}
}
