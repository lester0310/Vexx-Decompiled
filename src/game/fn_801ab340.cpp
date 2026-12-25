extern const char lbl_80280EF0[];
extern const char lbl_80280F0C[];

extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);
void Setup__18CThirdPersonCameraFv(void*);
void* fn_80215558(unsigned int);
void* __ct__25CFreeFollowCameraBehaviorFPCcPCcPCc(void*, const char*, int, int);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void* fn_801ACA04(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void* __nw__FUi(unsigned int);
void* __ct__23CMiniGameCameraBehaviorFPCcPCcPCc(void*, const char*, int, int);
void* fn_801ACA28(void*);

static inline void VCall208(void* obj) {
    char* vtable = *(char**)((char*)obj + 0x260);
    short offset = *(short*)(vtable + 0x208);
    typedef void (*Func)(void*);
    Func func = *(Func*)(vtable + 0x20C);
    func((char*)obj + offset);
}

void Setup__13CJinxedCameraFv(void* self) {
    char* p = (char*)self;
    int flag = 1;
    if ((*(int*)(p + 0x44) & 0x200) == 0) {
        flag = 0;
    }
    if (flag != 0) {
        return;
    }

    Setup__18CThirdPersonCameraFv(self);

    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(p + 0x58)) & 0x10) == 0) {
        char* sp = p + 0x7A4;
        void* mem = fn_80215558(0x720);
        void* actor = __ct__25CFreeFollowCameraBehaviorFPCcPCcPCc(mem, lbl_80280EF0, 0, 0);
        link__t8safe_ptr1Z6CActorP6CActor(sp, actor);
        void* level = *(void**)(p + 0x58);
        void* spawned = __opP6CActor__Ct8safe_ptr1Z6CActor(sp);
        SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
        void* obj = fn_801ACA04(self);
        VCall208(obj);
        AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x20);
    } else {
        char* sp = p + 0x7B0;
        void* mem = __nw__FUi(0x318);
        void* actor = __ct__23CMiniGameCameraBehaviorFPCcPCcPCc(mem, lbl_80280F0C, 0, 0);
        link__t8safe_ptr1Z6CActorP6CActor(sp, actor);
        void* level = *(void**)(p + 0x58);
        void* spawned = __opP6CActor__Ct8safe_ptr1Z6CActor(sp);
        SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
        void* obj = fn_801ACA28(self);
        VCall208(obj);
    }
}
}
