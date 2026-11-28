// Vexx (GJXP51) - Span Area 1: fn_8018988c
// Address: 0x8018988C - 0x80189BE4 (size 0x358)

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_8027A120[];
extern void* m_dynamic_cast_info__13CJinxedCamera;

float x_ModAngle2__Ff(float);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void x_sincos__FfRfRf(float, float&, float&);
void CDebugI_PrintToScreen_802269B0(const char*, ...);
void fn_801777D0(void*);
void* fn_80182754(void*);
void* Camera__6CLevelCFi(void*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
void fn_801AB574(void*);

void fn_8018988C(void* self, float dt) {
    volatile float pad[6];
    (void)pad;

    if (*(int*)((char*)self + 3456) == 0) {
        if (*(float*)((char*)self + 1444) == 0.0f) {
            *(float*)((char*)self + 1436) = 0.0f;
        } else {
            *(float*)((char*)self + 1436) = *(float*)((char*)self + 1244) * 0.017453292f * -*(float*)((char*)self + 1444) * dt;
        }
        *(float*)((char*)self + 3416) = x_ModAngle2__Ff(*(float*)((char*)self + 3416) + *(float*)((char*)self + 1436));

        if (*(float*)((char*)self + 1448) == 0.0f) {
            *(float*)((char*)self + 1440) = 0.0f;
        } else {
            *(float*)((char*)self + 1440) = *(float*)((char*)self + 1236) * 0.017453292f * *(float*)((char*)self + 1448) * dt;
        }
        *(float*)((char*)self + 3420) += *(float*)((char*)self + 1440);
    }

    if (*(float*)((char*)self + 3420) > 1.4835298f) {
        *(float*)((char*)self + 3420) = 1.4835298f;
    } else if (*(float*)((char*)self + 3420) < -1.39626f) {
        *(float*)((char*)self + 3420) = -1.39626f;
    }

    radian3 rot;
    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (char*)self + 248);
    } else {
        const int* s = (const int*)((char*)self + 264);
        ((int*)&rot)[0] = s[0];
        ((int*)&rot)[1] = s[1];
        ((int*)&rot)[2] = s[2];
    }

    rot.y += *(float*)((char*)self + 1436);
    SetRotations__6CActorFRC7radian3(self, &rot);

    vector3 v;
    v.x = 0.0f;
    v.z = -1.0f;
    v.y = 0.0f;
    *(float*)((char*)self + 1436) = 0.0f;

    float s_p, c_p;
    x_sincos__FfRfRf(*(float*)((char*)self + 3420), s_p, c_p);

    float f12 = v.z;
    float f10 = v.y;
    float f11 = s_p * f10;
    f12 = c_p * f12 + f11;
    f10 = c_p * f10 - s_p * v.z;
    v.z = f12;
    v.y = f10;

    float s_y, c_y;
    x_sincos__FfRfRf(rot.y, s_y, c_y);

    vector3 trans;
    trans.x = c_y * v.x + s_y * v.z + *(float*)((char*)self + 72);
    trans.y = v.y + *(float*)((char*)self + 76);
    trans.z = c_y * v.z - s_y * v.x + *(float*)((char*)self + 80);

    if (*(void**)_g_JinxedGame != 0 && *(int*)((char*)*(void**)_g_JinxedGame + 304) != 0) {
        
        int col = 0xFF00FFFF;
        CDebugI_PrintToScreen_802269B0(lbl_8027A120, 10.0f, 300.0f, *(float*)((char*)self + 3416), col);

    }

    fn_801777D0(self);
    void* a1 = fn_80182754(self);
    *(int*)((char*)a1 + 1476) |= 8;
    void* a2 = fn_80182754(self);
    *(int*)((char*)a2 + 1476) |= 16;

    if (*(int*)((char*)self + 3456) != 0) {
        *(int*)((char*)self + 3036) = 0;
        void* ptr_safe = (char*)self + 2148;
        if (*(void**)((char*)ptr_safe + 8) == 0) {
            void* cam = Camera__6CLevelCFi(*(void**)((char*)self + 88), 0);
            void* cast_cam = 0;
            if (cam != 0) {
                char* vtbl = *(char**)((char*)cam + 608);
                char* adj = (char*)cam + *(short*)(vtbl + 8);
                void* info = (*(void*(**)(void*))(vtbl + 12))(adj);
                if (info == &m_dynamic_cast_info__13CJinxedCamera || 
                    (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&m_dynamic_cast_info__13CJinxedCamera, *(void**)info) != 0)) {
                    cast_cam = cam;
                }
            }
            link__t8safe_ptr1Z6CActorP6CActor(ptr_safe, cast_cam);
        }
        void* cam_actor = __opP6CActor__Ct8safe_ptr1Z6CActor(ptr_safe);
        fn_801AB574(cam_actor);
    }
}
}
