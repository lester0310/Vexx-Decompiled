extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80279E4C[]; // "Could not find entrance point '%s'"
extern const char lbl_80279E70[]; // "There was more than one entrance point '%s'"
extern const char lbl_80279E3C[]; // "CarryingObject"
extern const char lbl_80273BF4[]; // "$\\Data\\History\\Game.hst"
extern const char lbl_802770E8[]; // ""
extern const void* lbl_80279B6C;
extern const float lbl_80279E9C; // 0.0f
extern const float lbl_80279EA0; // 0.5f
extern const float lbl_80279EA4; // 0.0174533f
extern const float lbl_80279EA8; // 12.0f
extern const float lbl_80279EAC; // 40.0f
extern const float lbl_80279EB0; // 1.0f
extern const float lbl_80279EB4; // -1.0f
extern const double lbl_80279EB8; // 4.5036e+15 (magic double)
extern const float lbl_802A7A40; // 2.85f
extern void* lbl_8031E3A0;
extern void* lbl_8031E410;
extern void* g_PlayerParameters;

void fn_8011B008(void*, int, int);
void BuildAngles__15CSchizoRotationFRC10quaternion(void* angles, const void* quat);
void SetRotations__6CActorFfff(void* actor, float x, float y, float z);
void SetCollides__6CActorFi(void* actor, int collides);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int setting);
void* FindHistoryItem__10CHistoriesCFPCcUs(void* hist, const char* name, unsigned short id);
int FollowBehavior__13CJinxedCameraCFv(void* cam);
int FindIndex__10CHotPointsCFPCc(void* hp, const char* name);
void fn_802518F0(void*, const void*, int);
void clear__Q25x_std6stringFv(void* str);
void FirstActorByName__10CActorTreeCFPCc(void* outActor, void* tree, const char* name);
void LogWarning__5CGameFPCce(void* game, const char* fmt, ...);
void SetPosition__6CActorFRC7vector3(void* actor, const void* pos);
void SetRotations__6CActorFRC7radian3(void* actor, const void* rot);
void* fn_80197AB0(void* player);
void __as__Q25x_std6stringFPCc(void* str, const char* s);
void Setup__6CActorFv(void* actor);
void fn_8020EA20(void*, void*, int, void*, int);
void UseGroundInfo__6CActorFi(void* actor, int use);
void InitializeInventory__13CPlayerObject(void* player);
void fn_801683AC(void* player, void* context);
int fn_8015936C(void*);
void* __nw__FUi(unsigned int size);
void fn_8015A148(void*, int);
void fn_8015938C(void*, void*);
void fn_801A0C3C(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void safe_spawn_text_message(void* actor, const char* text, void* color, int a3, int a4, int a5, float f1, const void* pColor);
void fn_80168304(void* player);
int HealthInHistory__13CPlayerObject(void* player);
const int* fn_80225DFC(const int* a, const int* b);
void fn_800CB864(void* player, int, int, float);
void SetHealthInHistory__13CPlayerObjecti(void* player, int health);

struct Vec3 {
    float x, y, z;
};

void Setup__13CPlayerObjectFv(char* self) {
    char* jinxed = *(char**)_g_JinxedGame;
    fn_8011B008(self + 2248, 0, 0);

    *(void**)(self + 14384) = self;

    Vec3 rotAngles;
    if (*(void**)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rotAngles, self + 248);
    } else {
        rotAngles = *(Vec3*)(self + 264);
    }

    SetRotations__6CActorFfff(self, lbl_80279E9C, rotAngles.y, lbl_80279E9C);
    char* level = *(char**)(self + 88);
    SetCollides__6CActorFi(self, 1);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x10000);
    *(int*)(self + 68) |= 0xa000;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);

    *(float*)(self + 2180) = *(float*)(self + 76) + lbl_80279EA0;

    void* histories = *(void**)(jinxed + 176);
    *(void**)(self + 1456) = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 1);
    *(void**)(self + 1460) = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 2);
    *(void**)(self + 1464) = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 130);
    *(void**)(self + 2804) = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 66);

    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) == 0) {
        char* p508 = *(char**)(self + 508);
        *(int*)(self + 3380) = FindIndex__10CHotPointsCFPCc(*(void**)(p508 + 68), lbl_80279E3C);
    }

    if (*(void**)(self + 648) == 0) {
        fn_802518F0(self + 1328, lbl_80279B6C, 11);
    }

    void* p2080 = self + 2080;
    const char* entranceName = *(const char**)(*(char**)(self + 88) + 168);
    clear__Q25x_std6stringFv(p2080);

    if (entranceName != 0 && entranceName[0] != '\0') {
        void* found = 0;
        FirstActorByName__10CActorTreeCFPCc(&found, *(void**)(*(char**)(self + 88) + 172), entranceName);
        char* pt = (char*)found;
        if (pt == 0) {
            LogWarning__5CGameFPCce(jinxed, lbl_80279E4C, entranceName);
        } else {
            SetPosition__6CActorFRC7vector3(self, pt + 72);
            Vec3 entranceRot;
            if (*(void**)(pt + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&entranceRot, pt + 248);
            } else {
                entranceRot = *(Vec3*)(pt + 264);
            }
            SetRotations__6CActorFRC7radian3(self, &entranceRot);

            if (*(void**)((char*)found + 456) != 0) {
                found = *(void**)((char*)found + 456);
                LogWarning__5CGameFPCce(jinxed, lbl_80279E70, entranceName);
            }

            char* cam = (char*)fn_80197AB0(self);
            char* vtbl = *(char**)(cam + 608);
            typedef void (*VFn832)(void*, void*, int);
            VFn832 fn832 = *(VFn832*)(vtbl + 836);
            fn832(cam + *(short*)(vtbl + 832), self, 1);

            __as__Q25x_std6stringFPCc(p2080, entranceName);
        }
    }

    Setup__6CActorFv(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 4096);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x40000);

    char* p2840 = self + 2840;
    *(void**)(p2840 + 4) = self;
    *(float*)(p2840 + 8) = *(float*)(self + 1256) * lbl_80279EA4;
    *(float*)(p2840 + 12) = *(float*)(self + 1252) * *(float*)(self + 1252);

    int param32[2];
    param32[0] = *(int*)&lbl_8031E3A0;
    param32[1] = *((int*)&lbl_8031E3A0 + 1);
    fn_8020EA20(self + 3832, self, 1, param32, 0);

    *(int*)(self + 14404) = 0;
    *(int*)(self + 14412) = 0;
    *(int*)(self + 14408) = 1;
    *(int*)(self + 3944 + 84) = 0;

    int* p410 = (int*)&lbl_8031E410;
    *(int*)(self + 14304) = p410[0];
    *(int*)(self + 14304 + 8) = p410[2];
    *(int*)(self + 14304 + 4) = p410[1];

    *(int*)(self + 14316) = p410[0];
    *(int*)(self + 14316 + 8) = p410[2];
    *(int*)(self + 14316 + 4) = p410[1];

    int* dst = (int*)&g_PlayerParameters;
    int* src = (int*)(self + 656);
    for (int i = 0; i < 28; ++i) {
        dst[i * 6 + 0] = src[i * 6 + 0];
        dst[i * 6 + 1] = src[i * 6 + 1];
        dst[i * 6 + 2] = src[i * 6 + 2];
        dst[i * 6 + 3] = src[i * 6 + 3];
        dst[i * 6 + 4] = src[i * 6 + 4];
        dst[i * 6 + 5] = src[i * 6 + 5];
    }

    UseGroundInfo__6CActorFi(self, 1);
    InitializeInventory__13CPlayerObject(self);

    float f0;
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) != 0) {
        f0 = lbl_80279EA8;
    } else {
        f0 = lbl_80279EAC;
    }

    char* p276 = *(char**)(self + 276);
    *(float*)(p276 + 16) = f0;
    *(float*)(p276 + 12) = lbl_802A7A40;
    *(float*)(p276 + 20) = lbl_80279EB0;
    *(float*)(p276 + 24) = lbl_80279E9C;

    fn_801683AC(self, level);

    *(int*)(self + 3616) = 0;

    void* r30 = *(void**)(jinxed + 468);
    if (fn_8015936C(r30) == 0) {
        void* nw = __nw__FUi(680);
        fn_8015A148(nw, 0);
        fn_8015938C(r30, nw);
    }

    if ((*(int*)(*(char**)(self + 88) + 72) & 1) != 0) {
        char* spawned = (char*)__nw__FUi(696);
        fn_801A0C3C(spawned);
        link__t8safe_ptr1Z6CActorP6CActor(self + 2884, spawned);
        SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);

        char colorBytes[4];
        colorBytes[3] = 0;
        colorBytes[2] = 0;
        colorBytes[1] = 0;
        colorBytes[0] = 0;
        safe_spawn_text_message(spawned, lbl_802770E8, colorBytes, 0, 0, 0, lbl_80279EB4, 0);
    }

    char* vtbl = *(char**)(self + 608);
    typedef void (*VFn608)(void*, int);
    VFn608 fn608 = *(VFn608*)(vtbl + 612);
    fn608(self + *(short*)(vtbl + 608), 1);

    fn_80168304(self);

    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) != 0) {
        char* cam = (char*)fn_80197AB0(self);
        char* camVtbl = *(char**)(cam + 608);
        typedef void (*VFn840)(void*, void*, int, int, int);
        VFn840 fn840 = *(VFn840*)(camVtbl + 844);
        fn840(cam + *(short*)(camVtbl + 840), self, 1, 0, 1);
    } else {
        int h = HealthInHistory__13CPlayerObject(self);
        int one = 1;
        int healthVal = *fn_80225DFC(&h, &one);
        fn_800CB864(self, 1, 1, (float)healthVal);
        SetHealthInHistory__13CPlayerObjecti(self, healthVal);
    }

    *(int*)(jinxed + 276) = 0;
}
}
