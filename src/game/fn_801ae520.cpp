struct Vec3 {
    float x, y, z;
};

struct Quat {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_80281354;
extern void* lbl_802A7BC0;
extern void* lbl_802A7BC4;

void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int setting);
void SetActive__6CActorFi(void* actor, int active);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3& pos);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* angles, const Quat* quat);
void ResetTargets__10CGeneralAiFv(void* actor);

typedef void (*VFn_i)(void*, int);
typedef void (*VFn_i_p_p)(void*, int, void*, void*);

void AdvanceRollUpMode__Q26Bosses6CMummyFf(char* self) {
    Vec3 pos;
    Vec3 angles;
    int pad[2];

    char* target = *(char**)(self + 1416);
    char* vt = *(char**)(target + 608);
    ((VFn_i)*(void**)(vt + 612))(target + *(short*)(vt + 608), 0);

    if (*(int*)(self + 1428) != 0) {
        const float* pk = &lbl_80281354;
        *(int*)(self + 1428) = 0;
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x00200000);
        SetActive__6CActorFi(*(void**)(self + 1416), 1);

        pos = *(Vec3*)(self + 72);
        pos.y += *pk;
        SetPosition__6CActorFRC7vector3(*(void**)(self + 1416), pos);

        char* a1416 = *(char**)(self + 1416);
        *(char*)(a1416 + 50) |= 2;
        if (*(int*)(a1416 + 244) != 0) {
            *(int*)(a1416 + 244) = 0;
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const Quat*)(a1416 + 248));
            { int* d_ = (int*)(a1416 + 264); int a_ = ((int*)&angles)[0]; int b_ = ((int*)&angles)[1]; int c_ = ((int*)&angles)[2]; d_[0] = a_; d_[1] = b_; d_[2] = c_; }
        }

        Vec3* r264 = (Vec3*)(a1416 + 264);
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const Quat*)(self + 248));
        } else {
            { const int* s_ = (const int*)(self + 264); ((int*)&angles)[0] = s_[0]; ((int*)&angles)[1] = s_[1]; ((int*)&angles)[2] = s_[2]; }
        }
        r264->y = angles.y;

        ResetTargets__10CGeneralAiFv(*(void**)(self + 1416));

        char* t = *(char**)(self + 1416);
        char* tvt = *(char**)(t + 608);
        ((VFn_i_p_p)*(void**)(tvt + 108))(t + *(short*)(tvt + 104), 6, t, lbl_802A7BC0);

        char* svt = *(char**)(self + 608);
        ((VFn_i_p_p)*(void**)(svt + 108))(self + *(short*)(svt + 104), 6, self, lbl_802A7BC4);
    }

    if (*(char*)(self + 108) != 0) {
        char* svt2 = *(char**)(self + 608);
        ((VFn_i)*(void**)(svt2 + 612))(self + *(short*)(svt2 + 608), 0);
        SetActive__6CActorFi(self, 0);
        char* t2 = *(char**)(self + 1416);
        char* tvt2 = *(char**)(t2 + 608);
        ((VFn_i)*(void**)(tvt2 + 612))(t2 + *(short*)(tvt2 + 608), 5);
    }
}
}