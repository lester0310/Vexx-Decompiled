// Vexx (GJXP51) - Span Area 1: fn_801b0108
extern "C" {
void Setup__9CCreatureFv();
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
    void*, const char*, const char*, const void*, const void*);
void SetActive__6CActorFi(void*, int);
void ResetTargets__10CGeneralAiFv(void*);
extern const float lbl_802815DC;
extern const char lbl_80281310[];
extern const char lbl_80273FD0[];
}

extern "C" void Setup__Q26Bosses6CMummyFv(char* self) {
    Setup__9CCreatureFv();

    *(unsigned char*)(self + 0x3B0) = 1;
    *(float*)(self + 0x4A8) = lbl_802815DC;

    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 32);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);

    *(void**)(self + 0x588) = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
        self, lbl_80281310, lbl_80273FD0, 0, 0);

    *(void**)((char*)(*(void**)(self + 0x588)) + 0x588) = self;

    {
        char* spawned = *(char**)(self + 0x588);
        char* vtbl = *(char**)(spawned + 0x260);
        short off = *(short*)(vtbl + 0x260);
        void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 0x264);
        fn(spawned + off, 0);
    }

    SetActive__6CActorFi(*(void**)(self + 0x588), 0);

    *(unsigned char*)(self + 0x3AF) = 0;
    *(int*)(self + 0x224) = *(int*)(self + 0x224) | 0x60;

    ResetTargets__10CGeneralAiFv(self);
}
